//===-- APARAAsmPrinter.cpp - writes sequential APARA .mcode ---------------===//
//
// llc -march=apara -apara-mcode=prog.mcode -apara-data-map=data.map prog.ll
//
// Writes, directly (no text post-processing):
//  * the startup block the existing compiler emits (GBASE r28 = 0x400, SP r27 =
//    0x7FF8, FP = SP, $call main, $halt);
//  * every instruction in its own `||` ... `;` bundle -- the sequential form that
//    the existing bundler (compiler/bundler.py) repacks into 8-wide bundles;
//  * data.map: every global laid out NATURALLY (LLVM DataLayout offsets and
//    alignment) from byte 0x400, words big-endian (md/DATA_TYPES.md section 3).
//
//===----------------------------------------------------------------------===//
#include "APARA.h"
#include "APARAImage.h"
#include "APARAFacts.h"
#include "llvm/CodeGen/MachineFrameInfo.h"
#include "APARAInstrInfo.h"
#include "APARASubtarget.h"
#include "APARATargetMachine.h"
#include "TargetInfo/APARATargetInfo.h"
#include "llvm/CodeGen/AsmPrinter.h"
#include "llvm/CodeGen/MachineFunction.h"
#include "llvm/CodeGen/MachineInstr.h"
#include "llvm/IR/Constants.h"
#include "llvm/IR/DataLayout.h"
#include "llvm/ADT/StringExtras.h"
#include "llvm/IR/Function.h"
#include "llvm/IR/GlobalVariable.h"
#include "llvm/IR/Module.h"
#include "llvm/MC/MCStreamer.h"
#include "llvm/MC/TargetRegistry.h"
#include "llvm/Analysis/ConstantFolding.h"

// APARA-C macro layer (branch apara-c-macros-20261205): text template per macro instruction (APARAMacroInstrs.td)
namespace llvm { namespace APARA {
struct APARAMacro { unsigned Opcode; const char *Tmpl; };
#define GET_APARAMacroTable_DECL
#define GET_APARAMacroTable_IMPL
#include "APARAGenSearchableTables.inc"
} }
#include "llvm/Analysis/ValueTracking.h"
#include "llvm/IR/Dominators.h"
#include "llvm/IR/Instructions.h"
#include "llvm/CodeGen/MachineMemOperand.h"
#include "llvm/Support/CommandLine.h"
#include "llvm/Support/ErrorHandling.h"
#include "llvm/Support/FileSystem.h"
#include "llvm/Support/Format.h"
#include "llvm/Support/raw_ostream.h"
#include "llvm/IR/DebugInfoMetadata.h"
#include <functional>
#include <map>
#include <vector>
#include <set>
#include <optional>

using namespace llvm;

static cl::opt<std::string> McodeOut("apara-mcode", cl::desc("APARA: write sequential .mcode to this file"),
                                     cl::init(""));
static cl::opt<std::string> DataMapOut("apara-data-map", cl::desc("APARA: write data.map to this file"),
                                       cl::init(""));
static cl::opt<std::string> LayoutJsonOut(
    "apara-layout-json", cl::desc("APARA: write production's layout.json (every scalar leaf of every global: "
                                  "[byte address, width, kind]) for the semantic gate / apara-flow Stage 3"),
    cl::init(""));
// B2-B4 (2026-11-18): with -apara-packetize, -apara-image makes llc write the FINAL image (layout widening, branch
// islands, code labels: APARAImage.cpp); -apara-mcode-pretail writes the bundles before that tail, for the check
// against the Python tail (llvm_frontend/t1/backend_tail.py --keep-bundles)
static cl::opt<bool> ImageOut("apara-image", cl::desc("APARA: llc writes the final image (needs -apara-packetize)"),
                              cl::init(false));
static cl::opt<std::string> PretailOut("apara-mcode-pretail", cl::desc("APARA: also write the bundles before the tail"),
                                       cl::init(""));
// B9 (2026-11-18): compiler/stack_analysis.py (A1 M7) -- the deepest call chain from main must fit the 64-entry
// hardware return-address stack and the data stack (stack top down to the end of the globals); a chain that
// PROVABLY does not is refused with production's message. Recursion of run-time depth is not refused (DEPTH UNKNOWN).
static cl::opt<bool> NoStackCheck("apara-no-stack-check", cl::Hidden, cl::init(false),
                                  cl::desc("APARA: measurement only -- skip the static stack / RAS check"));
static cl::opt<std::string> LayoutOut("apara-layout", cl::desc("APARA: write `name byte-address size` per global"),
                                      cl::init(""));

namespace {
constexpr uint64_t GlobalsBase = 0x400, StackTop = 0x7FF8;

class APARAAsmPrinter : public AsmPrinter {
  std::unique_ptr<raw_fd_ostream> M;              // the .mcode file
  std::string Buf;                                // -apara-image: the whole module, finished at the end
  std::unique_ptr<raw_string_ostream> BufOS;
  std::map<const GlobalValue *, uint64_t> Addr;   // global -> byte address
  std::map<uint64_t, uint8_t> Bytes;              // initial memory image
  // initialized data holding a FUNCTION address (dispatch tables): code addresses exist only after bundling, so
  // apara_start stores them before `$call main` with the code-label placeholder the back end resolves
  std::vector<std::pair<uint64_t, std::string>> FnInits;
  uint64_t GlobalsEnd = GlobalsBase;
  // B9: per function the frame bytes and the functions it calls; functions whose address is taken
  std::map<std::string, uint64_t> Frame;
  std::map<std::string, std::set<std::string>> Calls;
  std::set<std::string> IndirectCallers, AddrTaken;
  void stackCheck(const Module &Mod);

public:
  APARAAsmPrinter(TargetMachine &TM, std::unique_ptr<MCStreamer> S) : AsmPrinter(TM, std::move(S)) {}
  StringRef getPassName() const override { return "APARA .mcode printer"; }
  bool doInitialization(Module &Mod) override;
  bool runOnMachineFunction(MachineFunction &MF) override;
  bool doFinalization(Module &Mod) override;
  void emitGlobalVariable(const GlobalVariable *) override {}   // data goes to data.map

private:
  raw_ostream &out() {
    if (BufOS)
      return *BufOS;
    return M ? *M : errs();
  }
  void bundle(const std::string &Text) { out() << "||\n    " << Text << "\n;\n"; }
  std::string reg(const MachineOperand &MO) const {
    return "$r" + std::to_string(MF->getSubtarget().getRegisterInfo()->getEncodingValue(MO.getReg()));
  }
  std::string label(const MachineBasicBlock *MBB) const {
    return MBB->getParent()->getName().str() + "_bb" + std::to_string(MBB->getNumber());
  }
  std::string text(const MachineInstr &MI);
  void store(const Constant *C, uint64_t At, const DataLayout &DL);
};
} // namespace

// ---- data: natural layout from 0x400 -----------------------------------------------------
bool APARAAsmPrinter::doInitialization(Module &Mod) {
  bool R = AsmPrinter::doInitialization(Mod);
  if (!McodeOut.empty()) {
    std::error_code EC;
    M = std::make_unique<raw_fd_ostream>(McodeOut, EC, sys::fs::OF_None);
    if (EC)
      report_fatal_error(Twine("APARA: cannot write ") + McodeOut + ": " + EC.message());
  }
  if (ImageOut && APARAPacketize)
    BufOS = std::make_unique<raw_string_ostream>(Buf);
  const DataLayout &DL = Mod.getDataLayout();
  for (const GlobalVariable &G : Mod.globals()) {
    if (G.getName().starts_with("llvm."))
      continue;
    uint64_t A = alignTo(GlobalsEnd, std::max<uint64_t>(DL.getPreferredAlign(&G).value(), 8));
    Addr[&G] = A;
    GlobalsEnd = A + DL.getTypeAllocSize(G.getValueType());
  }
  for (const GlobalVariable &G : Mod.globals())
    if (Addr.count(&G) && G.hasInitializer())
      store(G.getInitializer(), Addr[&G], DL);

  out() << "// -- APARA startup (LLVM target apara, llvm_frontend_complier T1) --\n"
        << "// Fixed: $r0=ZERO $r28=GBASE=0x400  Reserved: $r26=FP $r27=SP\n"
        << "apara_start:\n";
  if (APARAPacketize) {
    // B1: the startup already packed, as compiler/bundler.py packs this sequence (list scheduling by height; a
    // `$set` of the next table entry may not join the store that reads $r1/$r2 -- MemPhase -- and `$call` writes $r1)
    auto Group = [&](std::vector<std::string> I) {
      out() << "||\n";
      for (auto &T : I)
        out() << "    " << T << "\n";
      out() << ";\n";
    };
    std::string SP = "$set $r27 0 " + std::to_string(StackTop), GB = "$set $r28 0 " + std::to_string(GlobalsBase);
    if (FnInits.empty()) {
      Group({SP, GB});
      Group({"+ $r26 ($i64) $r0 $r27", "$call main"});
    } else {
      for (size_t K = 0; K < FnInits.size(); ++K) {
        std::vector<std::string> S = {"$set $r1 0 " + FnInits[K].second, "$set $r2 0 " + std::to_string(FnInits[K].first)};
        if (K == 0) {
          S.push_back(SP);
          S.push_back(GB);
        }
        Group(S);
        if (K == 0)
          Group({"$st ($i64) [$r2 + 0] $r1", "+ $r26 ($i64) $r0 $r27"});
        else
          Group({"$st ($i64) [$r2 + 0] $r1"});
      }
      Group({"$call main"});
    }
    Group({"$halt"});
    return R;
  }
  bundle("$set $r28 0 " + std::to_string(GlobalsBase));
  for (auto &FI : FnInits) {
    bundle("$set $r1 0 " + FI.second);
    bundle("$set $r2 0 " + std::to_string(FI.first));
    bundle("$st ($i64) [$r2 + 0] $r1");
  }
  bundle("$set $r27 0 " + std::to_string(StackTop));
  bundle("+ $r26 ($i64) $r0 $r27");
  bundle("$call main");
  bundle("$halt");
  return R;
}

void APARAAsmPrinter::store(const Constant *C, uint64_t At, const DataLayout &DL) {
  if (isa<ConstantAggregateZero>(C) || isa<ConstantPointerNull>(C) || isa<UndefValue>(C))
    return;
  if (auto *CI = dyn_cast<ConstantInt>(C)) {
    uint64_t N = DL.getTypeStoreSize(CI->getType()), V = CI->getZExtValue();
    for (uint64_t I = 0; I < N; ++I)                          // big-endian: byte 0 = most significant
      Bytes[At + I] = (V >> (8 * (N - 1 - I))) & 0xff;
    return;
  }
  if (auto *CDS = dyn_cast<ConstantDataSequential>(C)) {
    uint64_t ES = DL.getTypeAllocSize(CDS->getElementType());
    for (unsigned I = 0; I < CDS->getNumElements(); ++I)
      store(CDS->getElementAsConstant(I), At + I * ES, DL);
    return;
  }
  if (auto *CA = dyn_cast<ConstantArray>(C)) {
    uint64_t ES = DL.getTypeAllocSize(CA->getType()->getElementType());
    for (unsigned I = 0; I < CA->getNumOperands(); ++I)
      store(CA->getOperand(I), At + I * ES, DL);
    return;
  }
  if (auto *CS = dyn_cast<ConstantStruct>(C)) {
    const StructLayout *SL = DL.getStructLayout(CS->getType());
    for (unsigned I = 0; I < CS->getNumOperands(); ++I)
      store(CS->getOperand(I), At + SL->getElementOffset(I), DL);
    return;
  }
  GlobalValue *GV = nullptr;
  APInt Off(64, 0);
  if (IsConstantOffsetFromGlobal(const_cast<Constant *>(C), GV, Off, DL) && isa<Function>(GV) && Off == 0 &&
      !GV->isDeclaration()) {
    if (At % 8 || !isUInt<16>(At))
      report_fatal_error("APARA: function address in data at an unaligned or far address", /*gen_crash_diag=*/false);
    FnInits.push_back({At, GV->getName().str()});
    return;
  }
  if (IsConstantOffsetFromGlobal(const_cast<Constant *>(C), GV, Off, DL) && Addr.count(GV)) {
    uint64_t V = Addr[GV] + Off.getSExtValue();                 // a pointer: 8 bytes
    for (unsigned I = 0; I < 8; ++I)
      Bytes[At + I] = (V >> (8 * (7 - I))) & 0xff;
    return;
  }
  report_fatal_error("APARA T1: unsupported global initializer", /*gen_crash_diag=*/false);
}

bool APARAAsmPrinter::doFinalization(Module &Mod) {
  if (!DataMapOut.empty()) {
    std::error_code EC;
    raw_fd_ostream D(DataMapOut, EC, sys::fs::OF_None);
    if (EC)
      report_fatal_error(Twine("APARA: cannot write ") + DataMapOut);
    for (uint64_t W = GlobalsBase / 8; W < alignTo(GlobalsEnd, 8) / 8; ++W) {
      uint64_t V = 0;
      for (unsigned I = 0; I < 8; ++I) {
        auto It = Bytes.find(W * 8 + I);
        V = (V << 8) | (It == Bytes.end() ? 0 : It->second);
      }
      D << format("0x%llx: 0x%016llx\n", (unsigned long long)W, (unsigned long long)V);
    }
  }
  if (!LayoutOut.empty()) {
    std::error_code EC;
    raw_fd_ostream L(LayoutOut, EC, sys::fs::OF_None);
    for (auto &KV : Addr)
      L << KV.first->getName() << " " << KV.second << " "
        << Mod.getDataLayout().getTypeAllocSize(cast<GlobalVariable>(KV.first)->getValueType()) << "\n";
  }
  if (!LayoutJsonOut.empty()) {
    // compiler.write_layout_file's format, natural C layout: a leaf of width w at byte address a occupies bytes
    // a .. a+w-1 of the big-endian image (the semantic gate places it by a // 8 and a & 7)
    std::error_code EC;
    raw_fd_ostream L(LayoutJsonOut, EC, sys::fs::OF_None);
    const DataLayout &DL = Mod.getDataLayout();
    std::function<void(Type *, uint64_t, std::string &, bool &)> Walk = [&](Type *T, uint64_t A, std::string &Out,
                                                                          bool &Union) {
      if (auto *AT = dyn_cast<ArrayType>(T)) {
        uint64_t ES = DL.getTypeAllocSize(AT->getElementType());
        for (uint64_t I = 0; I < AT->getNumElements(); ++I)
          Walk(AT->getElementType(), A + I * ES, Out, Union);
      } else if (auto *ST = dyn_cast<StructType>(T)) {
        if (ST->hasName() && ST->getName().starts_with("union."))
          Union = true;
        const StructLayout *SL = DL.getStructLayout(ST);
        for (unsigned I = 0; I < ST->getNumElements(); ++I)
          Walk(ST->getElementType(I), A + SL->getElementOffset(I), Out, Union);
      } else if (auto *VT = dyn_cast<FixedVectorType>(T)) {
        uint64_t ES = DL.getTypeAllocSize(VT->getElementType());
        for (unsigned I = 0; I < VT->getNumElements(); ++I)
          Walk(VT->getElementType(), A + I * ES, Out, Union);
      } else {
        const char *K = T->isPointerTy() ? "ptr" : T->isFloatTy() ? "f32" : T->isDoubleTy() ? "f64"
                      : T->isIntegerTy() ? "int" : "opaque";
        uint64_t W = DL.getTypeStoreSize(T);
        Out += (Out.empty() ? "" : ", ") + std::string("[") + std::to_string(A) + ", " +
               (std::string(K) == "opaque" ? std::string("null") : std::to_string(W)) + ", \"" + K + "\"]";
      }
    };
    // Object names as the source / production name them. clang names a static local `<function>.<variable>`; LLVM's
    // GlobalOpt may split a small one into `<function>.<variable>.<k>` pieces. Production (and apara-flow Stage 1)
    // call it `__static_<function>_<variable>`: map the name, and merge split pieces back in piece order (every leaf
    // keeps its real address). Other names (file-scope objects, clang's `__const.f.x` pools) are unchanged.
    struct Obj { uint64_t Addr = ~0ULL, Size = 0; bool Union = false; std::map<unsigned, std::string> Pieces; };
    std::map<std::string, Obj> Objs;
    std::vector<std::string> Order;
    for (auto &KV : Addr) {
      auto *G = cast<GlobalVariable>(KV.first);
      std::string Name = G->getName().str(), Key = Name;
      unsigned Piece = 0;
      SmallVector<StringRef, 4> Parts;
      StringRef(Name).split(Parts, '.');
      auto Ident = [](StringRef X) {
        return !X.empty() && (isAlpha(X[0]) || X[0] == '_') && llvm::all_of(X, [](char C) { return isAlnum(C) || C == '_'; });
      };
      unsigned K = 0;
      if (Parts.size() == 2 && Ident(Parts[0]) && Ident(Parts[1]) && !Parts[0].starts_with("__"))
        Key = "__static_" + Parts[0].str() + "_" + Parts[1].str();
      else if (Parts.size() == 3 && Ident(Parts[0]) && Ident(Parts[1]) && !Parts[0].starts_with("__") &&
               !Parts[2].getAsInteger(10, K)) {
        Key = "__static_" + Parts[0].str() + "_" + Parts[1].str();
        Piece = K;
      }
      std::string Leaves;
      bool Union = false;
      Walk(G->getValueType(), KV.second, Leaves, Union);
      if (!Objs.count(Key))
        Order.push_back(Key);
      Obj &O = Objs[Key];
      O.Addr = std::min<uint64_t>(O.Addr, KV.second);
      O.Size += DL.getTypeAllocSize(G->getValueType());
      O.Union |= Union;
      O.Pieces[Piece] = Leaves;
    }
    L << "{";
    bool First = true;
    for (const std::string &Key : Order) {
      Obj &O = Objs[Key];
      std::string Leaves;
      for (auto &P : O.Pieces)
        if (!P.second.empty())
          Leaves += (Leaves.empty() ? "" : ", ") + P.second;
      L << (First ? "" : ",\n ") << "\"" << Key << "\": {\"addr\": " << O.Addr << ", \"stride\": 1, \"n_slots\": "
        << O.Size << ", \"packed\": false, \"union\": " << (O.Union ? "true" : "false") << ", \"leaves\": [" << Leaves
        << "]}";
      First = false;
    }
    L << "}\n";
  }
  if (!NoStackCheck)
    stackCheck(Mod);
  if (BufOS) {                                     // B2-B4: the tail in llc (APARAImage.cpp)
    BufOS->flush();
    if (!PretailOut.empty()) {
      std::error_code EC;
      raw_fd_ostream P(PretailOut, EC, sys::fs::OF_None);
      if (EC)
        report_fatal_error(Twine("APARA: cannot write ") + PretailOut);
      P << Buf;
    }
    std::string Err;
    int Words = 0;
    bool InRange = true;
    std::string Final = APARAImage::finish(Buf, Err, Words, InRange);
    if (!Err.empty())
      report_fatal_error(Twine("APARA: ") + Err);
    if (M)
      *M << Final;
    // C1.3: llc validates its own image (the Python tail no longer runs on the normal path): IMEM fit and branch
    // reach; on failure the driver steps the optimisation level down, as it did after backend_tail.py
    errs() << "llc image " << Words << " words\n";
    if (Words > APARAFacts::ImemWords)
      errs() << "APARA image error: image does not fit IMEM: " << Words << " > " << APARAFacts::ImemWords << "\n";
    if (!InRange)
      errs() << "APARA image error: branch out of range after islands\n";
    // R1 IMEM guard: clang reads this flag and recompiles at a higher guard level when the image does not fit
    Mod.addModuleFlag(Module::Warning, "apara.image.fit", (Words <= APARAFacts::ImemWords && InRange) ? 1 : 0);
  }
  if (M)
    M->flush();
  return AsmPrinter::doFinalization(Mod);
}

// ---- code ---------------------------------------------------------------------------------
static const char *aluOp(unsigned Opc, const char *&Ty) {
  Ty = "$i64";
  switch (Opc) {
  case APARA::ADDrr: case APARA::ADDri: return "+";
  case APARA::SUBrr: return "-";
  case APARA::MULrr: case APARA::MULri: return "*";
  case APARA::NANDrr: case APARA::NANDri: return "~&";
  case APARA::NORrr: case APARA::NORri: return "~|";
  case APARA::XNORrr: return "~^";
  case APARA::SDIVrr: return "/";
  case APARA::UDIVrr: Ty = "$u64"; return "/";
  case APARA::ANDrr: case APARA::ANDri: return "&";
  case APARA::ORrr: case APARA::ORri: return "|";
  case APARA::XORrr: case APARA::XORri: return "^";
  case APARA::SHLrr: case APARA::SHLri: return "<<";
  case APARA::SRArr: case APARA::SRAri: return ">>";
  case APARA::SRLrr: case APARA::SRLri: Ty = "$u64"; return ">>";
  default: return nullptr;
  }
}

static const char *memTy(unsigned Opc) {
  switch (Opc) {
  case APARA::LD_I8: case APARA::ST_8: case APARA::LDR_I8: case APARA::STR_8: return "$i8";
  case APARA::LD_U8: case APARA::LDR_U8: return "$u8";
  case APARA::LD_I16: case APARA::ST_16: case APARA::LDR_I16: case APARA::STR_16: return "$i16";
  case APARA::LD_U16: case APARA::LDR_U16: return "$u16";
  case APARA::LD_I32: case APARA::ST_32: case APARA::LDR_I32: case APARA::STR_32: return "$i32";
  case APARA::LD_U32: case APARA::LDR_U32: return "$u32";
  case APARA::LD_I64: case APARA::ST_64: case APARA::LDR_I64: case APARA::STR_64: return "$i64";
  default: return nullptr;
  }
}

static const char *castFrom(unsigned Opc) {
  switch (Opc) {
  case APARA::CAST_I8: return "$i8";
  case APARA::CAST_I16: return "$i16";
  case APARA::CAST_I32: return "$i32";
  case APARA::CAST_U8: return "$u8";
  case APARA::CAST_U16: return "$u16";
  case APARA::CAST_U32: return "$u32";
  default: return nullptr;
  }
}

std::string APARAAsmPrinter::text(const MachineInstr &MI) {
  unsigned Opc = MI.getOpcode();
  auto Imm = [&](unsigned I) { return std::to_string(MI.getOperand(I).getImm()); };
  if (const APARA::APARAMacro *X = APARA::getAPARAMacro(Opc)) {
    // {N} register (a pair / quad prints as its first register), {iN} immediate, {mN} [reg + imm], {MN} [reg + reg], {pN} [reg + reg ++n]
    const TargetRegisterInfo *TRI = MF->getSubtarget().getRegisterInfo();
    auto R = [&](unsigned I) {
      Register Rg = MI.getOperand(I).getReg();
      if (MCRegister S = TRI->getSubReg(Rg, APARA::sub0)) Rg = S;
      return "$r" + std::to_string(TRI->getEncodingValue(Rg));
    };
    std::string Out; StringRef T(X->Tmpl);
    while (!T.empty()) {
      size_t B = T.find('{');
      if (B == StringRef::npos) { Out += T.str(); break; }
      Out += T.substr(0, B).str();
      size_t E = T.find('}', B);
      StringRef F = T.substr(B + 1, E - B - 1);
      char K = isDigit(F[0]) ? 'r' : F[0];
      unsigned N = 0; (K == 'r' ? F : F.drop_front()).getAsInteger(10, N);
      if (K == 'r') Out += R(N);
      else if (K == 'i') Out += Imm(N);
      else if (K == 'm') Out += "[" + R(N) + " + " + Imm(N + 1) + "]";
      else if (K == 'M') Out += "[" + R(N) + " + " + R(N + 1) + "]";
      else if (K == 'p') { int64_t St = MI.getOperand(N + 2).getImm();
        Out += "[" + R(N) + " + " + R(N + 1) + (St < 0 ? " --" + std::to_string(-St) : " ++" + std::to_string(St)) + "]"; }
      T = T.drop_front(E + 1);
    }
    return Out;
  }
  if (Opc == APARA::CASTW_S8 || Opc == APARA::CASTW_U8 || Opc == APARA::CASTW_S16 || Opc == APARA::CASTW_U16 ||
      Opc == APARA::CASTN_16 || Opc == APARA::CASTN_32) {      // vector $cast: a pair prints as its first register
    const TargetRegisterInfo *TRI = MF->getSubtarget().getRegisterInfo();
    auto First = [&](const MachineOperand &O) {
      return "$r" + std::to_string(TRI->getEncodingValue(TRI->getSubReg(O.getReg(), APARA::sub0)));
    };
    switch (Opc) {
    case APARA::CASTW_S8: return "$cast ($vi16) " + First(MI.getOperand(0)) + " ($vi8) " + reg(MI.getOperand(1));
    case APARA::CASTW_U8: return "$cast ($vu16) " + First(MI.getOperand(0)) + " ($vu8) " + reg(MI.getOperand(1));
    case APARA::CASTW_S16: return "$cast ($vi32) " + First(MI.getOperand(0)) + " ($vi16) " + reg(MI.getOperand(1));
    case APARA::CASTW_U16: return "$cast ($vu32) " + First(MI.getOperand(0)) + " ($vu16) " + reg(MI.getOperand(1));
    case APARA::CASTN_16: return "$cast ($vi8) " + reg(MI.getOperand(0)) + " ($vi16) " + First(MI.getOperand(1));
    default: return "$cast ($vi16) " + reg(MI.getOperand(0)) + " ($vi32) " + First(MI.getOperand(1));
    }
  }
  if (Opc == APARA::PACK32) {   // the input tuple prints as its first register (sub0 = MS lane)
    const TargetRegisterInfo *TRI = MF->getSubtarget().getRegisterInfo();
    std::string Q = "$r" + std::to_string(TRI->getEncodingValue(TRI->getSubReg(MI.getOperand(1).getReg(), APARA::sub0)));
    return "$pack 64 " + reg(MI.getOperand(0)) + " 32 " + Q;
  }
  if (Opc == APARA::LD128 || Opc == APARA::ST128) {   // a pair prints as its first register (sub0 = rd)
    const TargetRegisterInfo *TRI = MF->getSubtarget().getRegisterInfo();
    std::string Q = "$r" + std::to_string(TRI->getEncodingValue(TRI->getSubReg(MI.getOperand(0).getReg(), APARA::sub0)));
    std::string A = "[" + reg(MI.getOperand(1)) + " + " + Imm(2) + "]";
    return Opc == APARA::LD128 ? "$ld ($u128) " + Q + " " + A : "$st ($u128) " + A + " " + Q;
  }
  if (Opc == APARA::LD256 || Opc == APARA::ST256) {   // a quad prints as its first register (sub0 = rd)
    const TargetRegisterInfo *TRI = MF->getSubtarget().getRegisterInfo();
    std::string Q = "$r" + std::to_string(TRI->getEncodingValue(TRI->getSubReg(MI.getOperand(0).getReg(), APARA::sub0)));
    std::string A = "[" + reg(MI.getOperand(1)) + " + " + Imm(2) + "]";
    return Opc == APARA::LD256 ? "$ld ($u256) " + Q + " " + A : "$st ($u256) " + A + " " + Q;
  }
  const char *Ty;
  if (const char *Op = aluOp(Opc, Ty)) {
    std::string Src2 = MI.getOperand(2).isReg() ? reg(MI.getOperand(2)) : Imm(2);
    return std::string(Op) + " " + reg(MI.getOperand(0)) + " (" + Ty + ") " + reg(MI.getOperand(1)) + " " + Src2;
  }
  if (const char *T = memTy(Opc)) {
    bool RR = MI.getOperand(2).isReg();          // [rs1 + rs2] form
    std::string A = reg(MI.getOperand(1)) + " + " + (RR ? reg(MI.getOperand(2)) : Imm(2));
    if (MI.mayLoad())
      return std::string("$ld (") + T + ") " + reg(MI.getOperand(0)) + " [" + A + "]";
    return std::string("$st (") + T + ") [" + A + "] " + reg(MI.getOperand(0));
    if (MI.mayLoad())
      return std::string("$ld (") + T + ") " + reg(MI.getOperand(0)) + " [" + reg(MI.getOperand(1)) + " + " +
             Imm(2) + "]";
    return std::string("$st (") + T + ") [" + reg(MI.getOperand(1)) + " + " + Imm(2) + "] " +
           reg(MI.getOperand(0));
  }
  if (const char *F = castFrom(Opc))
    return std::string("$cast ($i64) ") + reg(MI.getOperand(0)) + " (" + F + ") " + reg(MI.getOperand(1));
  switch (Opc) {
  case APARA::SETi:
    return "$set " + reg(MI.getOperand(0)) + " " + Imm(1) + " " + Imm(2);
  case APARA::LADDR: {
    const MachineOperand &G = MI.getOperand(1);
    if (isa<Function>(G.getGlobal())) {
      // a function's address as a value: production's code-label placeholder, replaced by the label's absolute
      // word address after bundling (compiler/bundler.py resolve_code_labels)
      if (G.getOffset() != 0)
        report_fatal_error(Twine("APARA: offset from a function address: ") + G.getGlobal()->getName());
      return "$set " + reg(MI.getOperand(0)) + " 0 " + G.getGlobal()->getName().str();
    }
    auto It = Addr.find(G.getGlobal());
    if (It == Addr.end())
      report_fatal_error(Twine("APARA: address of a global with no storage: ") + G.getGlobal()->getName());
    uint64_t A = It->second + G.getOffset();
    if (!isUInt<16>(A))
      aparaRefuse(MF->getFunction(), "APARA: global address beyond 64 KB");
    return "$set " + reg(MI.getOperand(0)) + " 0 " + std::to_string(A);
  }
  case APARA::VABS8: case APARA::VABS16: case APARA::VABS32:             // Q4
    return std::string("$abs ") + reg(MI.getOperand(0)) + " (" +
           (Opc == APARA::VABS8 ? "$vi8" : Opc == APARA::VABS16 ? "$vi16" : "$vi32") + ") " + reg(MI.getOperand(1));
  case APARA::VADD8R: case APARA::VADD16R: case APARA::VADD32R:
  case APARA::VSUB8R: case APARA::VSUB16R: case APARA::VSUB32R:
  case APARA::VMUL8R: case APARA::VMUL16R: case APARA::VMUL32R: {        // Q3: $replicate
    const char *O = (Opc == APARA::VADD8R || Opc == APARA::VADD16R || Opc == APARA::VADD32R) ? "+"
                  : (Opc == APARA::VSUB8R || Opc == APARA::VSUB16R || Opc == APARA::VSUB32R) ? "-" : "*";
    const char *T = (Opc == APARA::VADD8R || Opc == APARA::VSUB8R || Opc == APARA::VMUL8R) ? "$vi8"
                  : (Opc == APARA::VADD16R || Opc == APARA::VSUB16R || Opc == APARA::VMUL16R) ? "$vi16" : "$vi32";
    return std::string("$v ") + O + " " + reg(MI.getOperand(0)) + " (" + T + ") " + reg(MI.getOperand(1)) + " " +
           reg(MI.getOperand(2)) + " $replicate";
  }
  case APARA::VADD8: case APARA::VADD16: case APARA::VADD32:
  case APARA::VSUB8: case APARA::VSUB16: case APARA::VSUB32:
  case APARA::VMUL8: case APARA::VMUL16: case APARA::VMUL32: {
    const char *O = (Opc == APARA::VADD8 || Opc == APARA::VADD16 || Opc == APARA::VADD32) ? "+"
                  : (Opc == APARA::VSUB8 || Opc == APARA::VSUB16 || Opc == APARA::VSUB32) ? "-" : "*";
    const char *T = (Opc == APARA::VADD8 || Opc == APARA::VSUB8 || Opc == APARA::VMUL8) ? "$vi8"
                  : (Opc == APARA::VADD16 || Opc == APARA::VSUB16 || Opc == APARA::VMUL16) ? "$vi16" : "$vi32";
    return std::string("$v ") + O + " " + reg(MI.getOperand(0)) + " (" + T + ") " + reg(MI.getOperand(1)) + " " +
           reg(MI.getOperand(2));
  }
  case APARA::CMOV:
    return "$cmov ? ($i64) " + reg(MI.getOperand(2)) + " " + APARACC::name(MI.getOperand(3).getImm()) + " " +
           reg(MI.getOperand(0)) + " " + reg(MI.getOperand(4));
  case APARA::BCC:
    return std::string("? (") + APARACC::typeName(MI.getOperand(1).getImm()) + ") " + reg(MI.getOperand(0)) + " " +
           APARACC::name(MI.getOperand(1).getImm()) + " $goto " +
           label(MI.getOperand(2).getMBB());
  case APARA::BCCDEC:                               // Q6: test the old value, then decrement
    return "? ($i64) " + reg(MI.getOperand(1)) + " " + APARACC::name(MI.getOperand(2).getImm()) + " --1 $goto " +
           label(MI.getOperand(3).getMBB());
  case APARA::BR:
    return "? ($i64) $r0 == $goto " + label(MI.getOperand(0).getMBB());
  case APARA::CALL: {
    const MachineOperand &T = MI.getOperand(0);
    std::string N = T.isGlobal() ? T.getGlobal()->getName().str() : std::string(T.getSymbolName());
    // no C library and no linker (md/APARA_REJECTIONS.md R1): a callee without a body in this program would be an
    // unresolved label in the image -- refuse it here with its name
    if (!T.isGlobal() || T.getGlobal()->isDeclaration())
      aparaRefuse(MF->getFunction(), Twine("APARA: call to `") + N + "`, which has no definition in this program (APARA "
                  "has no C library: every called function must be defined in the program)");
    return "$call " + N;
  }
  case APARA::DOT_VI8: case APARA::DOT_VU8: case APARA::DOT_VI16: case APARA::DOT_VU16:
  case APARA::DOT_VI8_ACC: case APARA::DOT_VU8_ACC: case APARA::DOT_VI16_ACC: case APARA::DOT_VU16_ACC: {
    bool Acc = Opc == APARA::DOT_VI8_ACC || Opc == APARA::DOT_VU8_ACC || Opc == APARA::DOT_VI16_ACC ||
               Opc == APARA::DOT_VU16_ACC;
    const char *T = (Opc == APARA::DOT_VI8 || Opc == APARA::DOT_VI8_ACC) ? "$vi8"
                  : (Opc == APARA::DOT_VU8 || Opc == APARA::DOT_VU8_ACC) ? "$vu8"
                  : (Opc == APARA::DOT_VI16 || Opc == APARA::DOT_VI16_ACC) ? "$vi16" : "$vu16";
    unsigned A = Acc ? 2 : 1;                            // ACC: operands rd, acc (tied), rs1, rs2
    return std::string("$dot ") + (Acc ? "$accumulate " : "") + reg(MI.getOperand(0)) + " (" + T + ") " +
           reg(MI.getOperand(A)) + " " + reg(MI.getOperand(A + 1));
  }
  case APARA::SLICEri:
    return "$slice " + reg(MI.getOperand(0)) + " " + Imm(2) + " " + Imm(3) + " " + reg(MI.getOperand(1));
  case APARA::CALLr:
    return "$call " + reg(MI.getOperand(0));
  case APARA::ICALLPC:
    return "$set " + reg(MI.getOperand(0)) + " 0 __icall_" + std::to_string(MI.getOperand(1).getImm());
  case APARA::RET:
    return "$return";
  default:
    report_fatal_error(Twine("APARA: no .mcode form for ") + MF->getSubtarget().getInstrInfo()->getName(Opc));
  }
}

// Profile component (2026-11-22): -apara-line-map=FILE appends, per emitted block, `label <TAB> function <TAB>
// subprogram:lineoffset.basediscriminator.duplicationfactor ...` from the instructions' debug locations (-gline-tables-only
// -fdebug-info-for-profiling; line info does not change the code). The innermost (inlined) subprogram is used, so
// the profile is flat (one record per source function). ipb/llvm/apara_profile.py joins it with the simulator's
// executed-bundle counts into LLVM's text sample profile (-fprofile-sample-use).
static cl::opt<std::string> APARALineMap("apara-line-map", cl::init(""),
    cl::desc("APARA profile: write block label -> source lines (needs line-table debug info)"));
// 2026-12-06 (estimator study, apara-macros/docs/NEXT_SESSION.md): with -apara-line-map-inline every location also
// carries its inline chain, innermost first: callee:off.base.dup@caller:off.base@outer:off.base ... (the call-site
// lines), so ipb/llvm/apara_profile.py can write NESTED sample profiles (inlined code counted under the caller's
// call site, as llvm-profgen does). Default off: the flat format above is unchanged.
static cl::opt<bool> APARALineMapInline("apara-line-map-inline", cl::init(false),
    cl::desc("APARA profile: append the inline chain (call sites) to every -apara-line-map location"));

// Trace component (owner 2026-11-25: "every instruction shaping through the compiler"): -apara-inst-lines=FILE
// appends one record per emitted instruction: function, block, bundle number in the block (-1: not bundled),
// position in the bundle, source line:column (0 = none) of its debug location, inlined-at chain, instruction text.
static cl::opt<std::string> APARAInstLines("apara-inst-lines", cl::init(""),
    cl::desc("APARA trace: write every emitted instruction with its block, bundle, slot and source line"));

bool APARAAsmPrinter::runOnMachineFunction(MachineFunction &Fn) {
  if (!APARALineMap.empty()) {
    std::error_code EC;
    raw_fd_ostream LM(APARALineMap, EC, sys::fs::OF_Append | sys::fs::OF_Text);
    if (!EC)
      for (const MachineBasicBlock &MBB : Fn) {
        std::set<std::string> Locs;
        for (const MachineInstr &MI : MBB.instrs()) {
          const DILocation *DL = MI.getDebugLoc().get();
          if (!DL || DL->getLine() == 0)
            continue;
          const DISubprogram *SP = DL->getScope()->getSubprogram();
          if (!SP)
            continue;
          StringRef Nm = SP->getLinkageName().empty() ? SP->getName() : SP->getLinkageName();
          int Off = int(DL->getLine()) - int(SP->getLine());
          if (Off < 0)
            continue;
          // Milestone 1 (2026-11-23): also the duplication factor LoopUnroll / the vectoriser stamp on duplicated
          // code (llvm-profgen multiplies counts by it before taking the MAX per line): sub:off.base.dup
          std::string Loc = (Nm + ":" + Twine(Off) + "." + Twine(DL->getBaseDiscriminator()) + "." +
                             Twine(DL->getDuplicationFactor())).str();
          if (APARALineMapInline)
            for (const DILocation *IA = DL->getInlinedAt(); IA; IA = IA->getInlinedAt()) {
              const DISubprogram *CS = IA->getScope()->getSubprogram();
              if (!CS)
                break;
              StringRef CN = CS->getLinkageName().empty() ? CS->getName() : CS->getLinkageName();
              Loc += ("@" + CN + ":" + Twine(int(IA->getLine()) - int(CS->getLine())) + "." +
                      Twine(IA->getBaseDiscriminator())).str();
            }
          Locs.insert(Loc);
        }
        LM << (&MBB == &Fn.front() ? Fn.getName().str() : label(&MBB)) << "\t" << Fn.getName();
        for (auto &L : Locs)
          LM << "\t" << L;
        LM << "\n";
      }
  }
  SetupMachineFunction(Fn);
  {                                                // B9 facts
    std::string N = Fn.getName().str();
    Frame[N] = Fn.getFrameInfo().getStackSize();
    auto &C = Calls[N];
    for (const MachineBasicBlock &MBB : Fn)
      for (const MachineInstr &MI : MBB.instrs()) {
        if (MI.getOpcode() == APARA::CALL && MI.getOperand(0).isGlobal())
          C.insert(MI.getOperand(0).getGlobal()->getName().str());
        else if (MI.getOpcode() == APARA::CALLr)
          IndirectCallers.insert(N);
        if (MI.getOpcode() == APARA::LADDR && MI.getOperand(1).isGlobal() && isa<Function>(MI.getOperand(1).getGlobal()))
          AddrTaken.insert(MI.getOperand(1).getGlobal()->getName().str());
      }
  }
  std::unique_ptr<raw_fd_ostream> IL;
  if (!APARAInstLines.empty()) {
    std::error_code EC;
    IL = std::make_unique<raw_fd_ostream>(APARAInstLines, EC, sys::fs::OF_Append | sys::fs::OF_Text);
    if (EC)
      IL.reset();
  }
  auto Rec = [&](const MachineInstr &MI, const std::string &Blk, int Bnd, int Pos, const std::string &T) {
    if (!IL)
      return;
    const DILocation *DL = MI.getDebugLoc().get();
    *IL << Fn.getName() << "\t" << Blk << "\t" << Bnd << "\t" << Pos << "\t";
    if (DL) {
      *IL << DL->getLine() << ":" << DL->getColumn();
      for (const DILocation *IA = DL->getInlinedAt(); IA; IA = IA->getInlinedAt())
        *IL << "@" << IA->getLine();
    } else
      *IL << "0:0";
    *IL << "\t" << T << "\n";
  };
  out() << Fn.getName() << ":\n";
  for (const MachineBasicBlock &MBB : Fn) {
    std::string Blk = &MBB == &Fn.front() ? Fn.getName().str() : label(&MBB);
    int BndNo = 0;
    if (&MBB != &Fn.front())
      out() << label(&MBB) << ":\n";
    auto One = [&](const MachineInstr &MI) {
      std::string T = text(MI);
      // `;ob=<dmem start>`: the global object a load / store stays inside, from LLVM's memory operand -- the
      // marker compiler/bundler.py uses to treat accesses to different globals as independent (X2 format).
      if ((MI.mayLoad() || MI.mayStore()) && MI.hasOneMemOperand())
        if (const Value *V = (*MI.memoperands_begin())->getValue())
          if (auto *G = dyn_cast<GlobalVariable>(getUnderlyingObject(V)))
            if (Addr.count(G))
              T += "  ;ob=" + std::to_string(Addr[G]);
      return T;
    };
    auto Skip = [](const MachineInstr &MI) {
      return MI.isDebugInstr() || MI.isKill() || MI.isImplicitDef() || MI.isCFIInstruction();
    };
    for (const MachineInstr &MI : MBB) {
      if (MI.isBundle()) {
        // B1 (-apara-packetize): one LLVM bundle = one APARA bundle, instructions in program order
        out() << "||\n";
        int Pos = 0;
        for (auto I = std::next(MI.getIterator()); I != MBB.instr_end() && I->isInsideBundle(); ++I)
          if (!Skip(*I)) {
            std::string T = One(*I);
            out() << "    " << T << "\n";
            Rec(*I, Blk, BndNo, Pos++, T);
          }
        out() << ";\n";
        ++BndNo;
        continue;
      }
      if (Skip(MI))
        continue;
      {
        std::string T = One(MI);
        Rec(MI, Blk, BndNo++, 0, T);                   // emitted as a bundle of its own
        bundle(T);
      }
    }
  }
  return false;
}


// B9 option (b) (owner 2026-11-20): the depth of a self-recursive function when the compiler can PROVE it. Pattern
// (general, read from the IR): one parameter P changes by a constant step C at every self call (`P + C` passed in
// P's position), every self call is reached only through a branch on `icmp pred P, K` (K constant) whose other
// side does not recurse, and every call from another function passes a constant for P. The depth is then the
// number of activations from each start until the guard stops the recursion (simulated, capped). Anything else
// (mutual recursion, a non-constant start, a guard on something else) stays DEPTH UNKNOWN and is accepted as before.
static std::optional<unsigned> provenSelfDepth(const Function &F) {
  if (F.isDeclaration())
    return std::nullopt;
  SmallVector<const CallInst *, 4> Self;
  for (const BasicBlock &B : F)
    for (const Instruction &I : B)
      if (auto *CI = dyn_cast<CallInst>(&I))
        if (CI->getCalledFunction() == &F)
          Self.push_back(CI);
  if (Self.empty())
    return std::nullopt;
  DominatorTree DT(const_cast<Function &>(F));
  for (unsigned P = 0; P < F.arg_size(); ++P) {
    const Argument *A = F.getArg(P);
    if (!A->getType()->isIntegerTy())
      continue;
    unsigned W = A->getType()->getIntegerBitWidth();
    // the step at every self call
    std::optional<APInt> Step;
    bool Ok = true;
    for (const CallInst *CI : Self) {
      const Value *V = CI->getArgOperand(P);
      const auto *BO = dyn_cast<BinaryOperator>(V);
      const ConstantInt *K = BO ? dyn_cast<ConstantInt>(BO->getOperand(1)) : nullptr;
      if (!BO || BO->getOperand(0) != A || !K || (BO->getOpcode() != Instruction::Add && BO->getOpcode() != Instruction::Sub)) {
        Ok = false;
        break;
      }
      APInt S = BO->getOpcode() == Instruction::Add ? K->getValue() : -K->getValue();
      if (S.isZero() || (Step && *Step != S)) {
        Ok = false;
        break;
      }
      Step = S;
    }
    if (!Ok || !Step)
      continue;
    // the guard: a conditional branch on icmp(P, K) whose one successor dominates every self call
    const ICmpInst *G = nullptr;
    bool ContinueOnTrue = false;
    for (const BasicBlock &B : F) {
      auto *Br = dyn_cast<BranchInst>(B.getTerminator());
      if (!Br || !Br->isConditional())
        continue;
      auto *C = dyn_cast<ICmpInst>(Br->getCondition());
      if (!C || C->getOperand(0) != A || !isa<ConstantInt>(C->getOperand(1)))
        continue;
      for (unsigned S = 0; S < 2 && !G; ++S) {
        BasicBlockEdge E(&B, Br->getSuccessor(S));
        bool All = true;
        for (const CallInst *CI : Self)
          All &= DT.dominates(E, CI->getParent());
        if (All) {
          G = C;
          ContinueOnTrue = S == 0;
        }
      }
      if (G)
        break;
    }
    if (!G)
      continue;
    const APInt &K = cast<ConstantInt>(G->getOperand(1))->getValue();
    // the starts: every call from another function passes a constant for P
    unsigned Depth = 0;
    bool AllConst = !F.hasAddressTaken();
    for (const User *U : F.users()) {
      auto *CI = dyn_cast<CallInst>(U);
      if (!CI || CI->getCalledFunction() != &F) {
        AllConst = false;
        break;
      }
      if (CI->getFunction() == &F)
        continue;
      auto *Start = dyn_cast<ConstantInt>(CI->getArgOperand(P));
      if (!Start) {
        AllConst = false;
        break;
      }
      APInt V = Start->getValue().zextOrTrunc(W);
      unsigned D = 1;
      while (ICmpInst::compare(V, K, G->getPredicate()) == ContinueOnTrue && D < 100000) {
        V += Step->zextOrTrunc(W);
        ++D;
      }
      if (D >= 100000) {
        AllConst = false;
        break;
      }
      Depth = std::max(Depth, D);
    }
    if (AllConst && Depth)
      return Depth;
  }
  return std::nullopt;
}

// B9: stack_analysis.analyze on LLVM's facts (frames = MachineFrameInfo stack size; edges = $call f, and every
// address-taken function for a register-indirect $call; the LLVM path emits no tail jumps)
void APARAAsmPrinter::stackCheck(const Module &Mod) {
  for (auto &FI : FnInits)
    AddrTaken.insert(FI.second);
  for (auto &N : IndirectCallers)
    for (auto &T : AddrTaken)
      if (Frame.count(T))
        Calls[N].insert(T);
  // functions on a call cycle (Tarjan SCCs of size > 1, or a self call) grow per activation
  std::map<std::string, int> Index, Low;
  std::vector<std::string> Stack;
  std::set<std::string> On, Growing;
  std::map<std::string, unsigned> Bounded;      // self-recursive with a proven depth (activations)
  int Next = 0;
  std::function<void(const std::string &)> Strong = [&](const std::string &V) {
    Index[V] = Low[V] = Next++;
    Stack.push_back(V);
    On.insert(V);
    for (auto &W : Calls[V]) {
      if (!Frame.count(W))
        continue;
      if (!Index.count(W)) {
        Strong(W);
        Low[V] = std::min(Low[V], Low[W]);
      } else if (On.count(W))
        Low[V] = std::min(Low[V], Index[W]);
    }
    if (Low[V] == Index[V]) {
      std::vector<std::string> Comp;
      std::string W;
      do {
        W = Stack.back();
        Stack.pop_back();
        On.erase(W);
        Comp.push_back(W);
      } while (W != V);
      bool Cyc = Comp.size() > 1 || Calls[V].count(V);
      if (Cyc) {
        const Function *Fn = Comp.size() == 1 ? Mod.getFunction(V) : nullptr;
        std::optional<unsigned> D = Fn ? provenSelfDepth(*Fn) : std::nullopt;
        if (D)
          Bounded[V] = *D;                          // option (b): a proven depth
        else
          Growing.insert(Comp.begin(), Comp.end());
      }
    }
  };
  for (auto &F : Frame)
    if (!Index.count(F.first))
      Strong(F.first);
  // The stack grows down from StackTop toward the globals. Global data ending above StackTop shares memory with
  // the stack (2026-11-21: dijkstra.c, 24,000-byte queue array, globals end at 35,904 > 32,760: the queue
  // overwrote main's saved frame pointer and a spilled constant). The budget below is unsigned: without this check
  // StackTop - GlobalsEnd wrapped to a huge value and the program passed (stack_analysis.py computed it in Python,
  // negative -> refused). Refused whatever the call graph (also when the recursion depth is unknown).
  if (GlobalsEnd >= StackTop) {
    aparaRefuse(Mod, Twine("APARA: the global data ends at byte ") + Twine(GlobalsEnd) + ", at or above the stack top (" +
                         Twine(StackTop) + "): the stack would overwrite global data; the program cannot run "
                         "correctly.");
    return;
  }
  if (!Frame.count("main"))
    return;
  std::map<std::string, std::optional<std::pair<uint64_t, unsigned>>> Memo;
  std::function<std::optional<std::pair<uint64_t, unsigned>>(const std::string &)> Worst =
      [&](const std::string &F) -> std::optional<std::pair<uint64_t, unsigned>> {
    if (Growing.count(F))
      return std::nullopt;
    auto It = Memo.find(F);
    if (It != Memo.end())
      return It->second;
    unsigned D = Bounded.count(F) ? Bounded[F] : 1;  // activations of F on the chain
    uint64_t S = Frame[F] * D;
    unsigned R = D - 1;                               // the self calls below the first activation
    for (auto &G : Calls[F]) {
      if (!Frame.count(G) || G == F)
        continue;
      auto W = Worst(G);
      if (!W)
        return Memo[F] = std::nullopt;
      S = std::max(S, Frame[F] * D + W->first);
      R = std::max(R, D - 1 + 1 + W->second);
    }
    return Memo[F] = std::make_pair(S, R);
  };
  auto W = Worst("main");
  if (!W)
    return;                                         // DEPTH UNKNOWN: recursion of run-time depth, not refused
  uint64_t Budget = StackTop - GlobalsEnd;
  unsigned Ras = 1 + W->second;                     // startup's $call main
  if (Ras <= 64 && W->first <= Budget)
    return;
  aparaRefuse(Mod, Twine("the deepest call chain needs ") + Twine(W->first) + " B of stack (budget " +
                     Twine(Budget) + " B) and " + Twine(Ras) + " return-address entries (hardware RAS: 64); the "
                     "program cannot run correctly.");
}

extern "C" LLVM_EXTERNAL_VISIBILITY void LLVMInitializeAPARAAsmPrinter() {
  RegisterAsmPrinter<APARAAsmPrinter> X(getTheAPARATarget());
}
