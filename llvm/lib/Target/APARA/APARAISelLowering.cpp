//===-- APARAISelLowering.cpp - APARA DAG lowering --------------------------===//
//
// T1. Legal type: i64 only (32 x 64-bit registers, isa.txt l.1-4); i1/i8/i16/i32
// are promoted by LLVM's type legalizer. Everything the ISA lacks is expanded by
// LLVM's own legalizer from the actions declared here -- no hand-written converter.
//
//===----------------------------------------------------------------------===//
#include "APARAISelLowering.h"
#include "llvm/IR/IntrinsicsAPARA.h"
#include "APARA.h"   // APARATeachT2
#include "llvm/IR/Instructions.h"
#include "APARASubtarget.h"
#include "llvm/CodeGen/CallingConvLower.h"
#include "llvm/CodeGen/MachineFrameInfo.h"
#include "llvm/CodeGen/MachineFunction.h"
#include "llvm/CodeGen/MachineInstrBuilder.h"
#include "llvm/CodeGen/MachineRegisterInfo.h"
#include "llvm/CodeGen/SelectionDAG.h"
#include "llvm/Support/KnownBits.h"
#include "llvm/ADT/DenseMap.h"
#include "APARAFacts.h"
#include "llvm/Support/CommandLine.h"
#include "llvm/IR/Function.h"
#include "llvm/Support/CommandLine.h"
#include "llvm/IR/IntrinsicInst.h"
#include "llvm/Support/ErrorHandling.h"

using namespace llvm;

// -apara-pack (2026-12-05): a non-constant <4 x i16> / <2 x i32> BUILD_VECTOR becomes one `$pack` of a register quad /
// pair (ISA_TO_LLVM.md A9) instead of LLVM's default expansion through the stack frame (a narrow store per lane +
// a word reload). Found by the dm002 $pack-window what-if (11123 ticks, vectors built through the stack).
namespace llvm {
cl::opt<bool> APARAPack("apara-pack", cl::init(false), cl::Hidden,
                        cl::desc("APARA: build non-constant v4i16 / v2i32 vectors with $pack"));
}
static cl::opt<bool> APARASlice("apara-slice", cl::init(false), cl::Hidden,
                                cl::desc("APARA: read a constant lane of a packed word with $slice (W2, opt-in)"));

#include "APARAGenCallingConv.inc"

//===----------------------------------------------------------------------===//
// teach T3 (-apara-teach-t3): per-site native divide by a constant.
// Facts (APARAFacts.h): the divider takes one divide per bundle with no stall (A4 / A16) and returns its result in the
// next bundle (A5), so a native `/` has chain depth DivNativeDepth = 1, while the multiply-by-reciprocal expansion has
// DivExpandedDepth (about 4) and 2..9 instructions. Rule: keep the native divide when
//   (1) the expansion would lie on the critical dependence chain of the block (slack 0 when divides are priced
//       as expansions): then the shorter chain shortens the block / loop body, and
//   (2) the divider is free: the block's divides fit its native lower bound, max(critical path, instructions / 8)
//       bundles, with one divide per bundle -- else the divider lane is the new bottleneck (a likely cause of the
//       blanket -apara-div-cheap "14 slower": NOT VERIFIED, see DESIGN_T3.md).
// The model sees ONE SelectionDAG = one basic block. A loop-carried chain through a divide, or a loop whose body is
// several blocks, is invisible here (those sites keep the expansion = today's behaviour): the loop-level answer is a
// later hub kind (function attribute / metadata), not part of this step.
//===----------------------------------------------------------------------===//
namespace {
bool isConstDivisorOp(const SDNode *N, const SelectionDAG &DAG) {
  switch (N->getOpcode()) {
  case ISD::SDIV: case ISD::UDIV: case ISD::SREM: case ISD::UREM:
    return DAG.isConstantIntBuildVectorOrConstantInt(N->getOperand(1)) != nullptr;
  default:
    return false;
  }
}

struct DivChainModel {
  const SelectionDAG &DAG;
  bool NativeDivs;                       // price constant divides as the native `/` (else as the expansion)
  DenseMap<const SDNode *, unsigned> Dp, Ht;
  bool Truncated = false;                // recursion cap hit: the model is not trusted
  static constexpr unsigned MaxLevel = 256;
  DivChainModel(const SelectionDAG &D, bool Native) : DAG(D), NativeDivs(Native) {}

  unsigned weight(const SDNode *N) const {
    switch (N->getOpcode()) {
    case ISD::Constant: case ISD::TargetConstant: case ISD::Register: case ISD::CopyFromReg: case ISD::CopyToReg:
    case ISD::EntryToken: case ISD::TokenFactor: case ISD::UNDEF: case ISD::HANDLENODE:
      return 0;
    default:
      break;
    }
    if (isConstDivisorOp(N, DAG))
      return NativeDivs ? APARAFacts::DivNativeDepth : APARAFacts::DivExpandedDepth;
    return APARAFacts::Latency;
  }
  static bool isDataEdge(EVT VT) { return VT != MVT::Other && VT != MVT::Glue; }

  // longest weighted path from the block entry to N (inclusive)
  unsigned dp(const SDNode *N, unsigned Lvl = 0) {
    if (auto It = Dp.find(N); It != Dp.end())
      return It->second;
    if (Lvl > MaxLevel) {
      Truncated = true;
      return 0;
    }
    unsigned M = 0;
    for (const SDValue &Op : N->op_values())
      if (isDataEdge(Op.getValueType()))
        M = std::max(M, dp(Op.getNode(), Lvl + 1));
    unsigned R = M + weight(N);
    Dp[N] = R;
    return R;
  }
  // longest weighted path from N (exclusive) to a block exit
  unsigned ht(const SDNode *N, unsigned Lvl = 0) {
    if (auto It = Ht.find(N); It != Ht.end())
      return It->second;
    if (Lvl > MaxLevel) {
      Truncated = true;
      return 0;
    }
    unsigned M = 0;
    for (auto UI = N->use_begin(), UE = N->use_end(); UI != UE; ++UI) {
      if (!isDataEdge(UI.getUse().get().getValueType()))
        continue;
      const SDNode *User = *UI;
      M = std::max(M, weight(User) + ht(User, Lvl + 1));
    }
    Ht[N] = M;
    return M;
  }
  unsigned criticalPath() {
    unsigned CP = 0;
    for (const SDNode &Nd : DAG.allnodes())
      if (!Nd.use_empty() || Nd.getOpcode() == ISD::HANDLENODE)
        CP = std::max(CP, dp(&Nd));
    return CP;
  }
};
} // namespace

bool APARATargetLowering::isIntDivCheapForNode(const SDNode *N, const SelectionDAG &DAG) const {
  if (!APARATeachT3)
    return APARADivCheap;                // unchanged: the blanket what-if switch (default off)
  if (!isConstDivisorOp(N, DAG) || N->getValueType(0).isVector())
    return false;                        // vector divides are scalarised: leave them to the generic expansion
  DivChainModel Exp(DAG, /*NativeDivs=*/false), Nat(DAG, /*NativeDivs=*/true);
  unsigned CPExp = Exp.criticalPath();
  bool OnChain = Exp.dp(N) + Exp.ht(N) >= CPExp;
  unsigned Divs = 0, Ops = 0;
  for (const SDNode &Nd : DAG.allnodes()) {
    if (Nd.use_empty() && Nd.getOpcode() != ISD::HANDLENODE)
      continue;                          // dead node left in the DAG by the combiner
    Divs += isConstDivisorOp(&Nd, DAG);
    Ops += Nat.weight(&Nd) != 0;
  }
  unsigned LB = std::max(Nat.criticalPath(), APARAFacts::ceilDiv(Ops, APARAFacts::IssueWidth));
  bool DividerFree = Divs <= LB * APARAFacts::DivLanes;
  if (Exp.Truncated || Nat.Truncated)
    return false;                        // model not trusted: today's behaviour (expand)
  return OnChain && DividerFree;
}

APARATargetLowering::APARATargetLowering(const TargetMachine &TM, const APARASubtarget &STI)
    : TargetLowering(TM), STI(STI) {
  addRegisterClass(MVT::i64, &APARA::GPRRegClass);
  // M3a: packed vectors in the same registers. Everything not listed as Legal below is expanded by LLVM.
  for (MVT VT : {MVT::v8i8, MVT::v4i16, MVT::v2i32}) {
    addRegisterClass(VT, &APARA::VPRRegClass);
    for (unsigned Op = 0; Op < ISD::BUILTIN_OP_END; ++Op)
      setOperationAction(Op, VT, Expand);
    for (unsigned Op : {ISD::ADD, ISD::SUB, ISD::MUL, ISD::AND, ISD::OR, ISD::XOR, ISD::LOAD, ISD::STORE,
                        ISD::BITCAST})
      setOperationAction(Op, VT, Legal);
    setOperationAction(ISD::BUILD_VECTOR, VT, Custom);          // constant vectors -> one packed constant
    setOperationAction(ISD::EXTRACT_VECTOR_ELT, VT, Custom);    // constant lane -> $slice; variable lane: expanded
    setOperationAction(ISD::ABS, VT, Legal);                    // Q4: per-lane `$abs` (verified on the simulator)
    for (MVT Other : MVT::fixedlen_vector_valuetypes()) {
      setTruncStoreAction(VT, Other, Expand);
      setLoadExtAction(ISD::EXTLOAD, VT, Other, Expand);
      setLoadExtAction(ISD::SEXTLOAD, VT, Other, Expand);
      setLoadExtAction(ISD::ZEXTLOAD, VT, Other, Expand);
    }
  }
  // $u256: v4i64 in a register quad. Load / store (custom: split unless proven aligned), constant-index extract
  // (sub-register) and BUILD_VECTOR (REG_SEQUENCE); everything else is expanded by LLVM. v2i64 stays ILLEGAL on
  // purpose: LLVM's vectorizer creates <2 x i64> itself (64-bit induction vectors) in ordinary loops, and a legal
  // v2i64 changed its plans (h00 interleave 8 -> 4); <4 x i64> never comes out of it (register width 64 bits).
  // Explicit 16-byte moves become two aligned word accesses, which APARALoadStoreMerge widens.
  addRegisterClass(MVT::v4i64, &APARA::QPRRegClass);
  for (MVT VT : {MVT::v4i64}) {
    for (unsigned Op = 0; Op < ISD::BUILTIN_OP_END; ++Op)
      setOperationAction(Op, VT, Expand);
    setOperationAction(ISD::LOAD, VT, Custom);
    setOperationAction(ISD::STORE, VT, Custom);
    setOperationAction(ISD::EXTRACT_VECTOR_ELT, VT, Custom);   // constant index: sub-register; else LLVM expands
    setOperationAction(ISD::BUILD_VECTOR, VT, Custom);
    for (MVT Other : MVT::fixedlen_vector_valuetypes()) {
      setTruncStoreAction(VT, Other, Expand);
      setLoadExtAction(ISD::EXTLOAD, VT, Other, Expand);
      setLoadExtAction(ISD::SEXTLOAD, VT, Other, Expand);
      setLoadExtAction(ISD::ZEXTLOAD, VT, Other, Expand);
    }
  }
  computeRegisterProperties(STI.getRegisterInfo());

  setStackPointerRegisterToSaveRestore(APARA::R27);
  setBooleanContents(ZeroOrOneBooleanContent);
  // teach T2: every extra conditional branch ends a bundle (A3), an `and` of two conditions is one slot. Keeps
  // SelectionDAGBuilder (visitBr / FindMergedConditions) from splitting `br (a & b)` into two branches.
  if (APARATeachT2)
    setJumpIsExpensive(true);
  setMinStackArgumentAlignment(Align(8));
  setMinimumJumpTableEntries(INT_MAX);          // no indirect jumps through tables in T1

  // compares: APARA branches test ONE register against zero (isa.txt l.536-551)
  setOperationAction(ISD::BR_CC, MVT::i64, Custom);
  setOperationAction(ISD::BRCOND, MVT::Other, Expand);
  setOperationAction(ISD::SETCC, MVT::i64, Expand);
  setOperationAction(ISD::SELECT, MVT::i64, Expand);
  setOperationAction(ISD::SELECT_CC, MVT::i64, Custom);
  setOperationAction(ISD::BR_JT, MVT::Other, Expand);
  setOperationAction(ISD::BRIND, MVT::Other, Expand);
  setOperationAction(ISD::GlobalAddress, MVT::i64, Custom);
  setOperationAction(ISD::VASTART, MVT::Other, Custom);   // variadic slots: CC_APARA_VarArgSlot
  setOperationAction(ISD::VAARG, MVT::Other, Custom);
  setOperationAction(ISD::VACOPY, MVT::Other, Expand);
  setOperationAction(ISD::VAEND, MVT::Other, Expand);
  setTargetDAGCombine(ISD::ADD);                // GADDR + constant beyond imm10 (isOffsetFoldingLegal)
  setTargetDAGCombine({ISD::SUB, ISD::MUL, ISD::SHL});   // Q3: vector op with a splat operand -> $replicate; vector shl by a constant -> mul (shlAsMul)
  setTargetDAGCombine({ISD::SIGN_EXTEND, ISD::ZERO_EXTEND, ISD::TRUNCATE});   // vector $cast (register pairs)
  setTargetDAGCombine(ISD::VECREDUCE_ADD);      // ML: sum of lane products of 8 / 16-bit lanes -> $dot
  setTargetDAGCombine(ISD::INTRINSIC_WO_CHAIN); // 2026-12-06: widening vcast macros -> CASTW (vcastWidenIntrinsic)
  setTargetDAGCombine({ISD::INTRINSIC_W_CHAIN, ISD::INTRINSIC_VOID});   // 2026-12-06: 128-bit pair macros (pairMacros)

  // operations APARA has no instruction for: LLVM expands them
  for (unsigned Op : {ISD::SREM, ISD::UREM, ISD::SDIVREM, ISD::UDIVREM, ISD::MULHS, ISD::MULHU,
                      ISD::SMUL_LOHI, ISD::UMUL_LOHI, ISD::ROTL, ISD::ROTR, ISD::BSWAP, ISD::CTPOP,
                      ISD::CTLZ, ISD::CTTZ, ISD::SHL_PARTS, ISD::SRA_PARTS, ISD::SRL_PARTS,
                      ISD::STACKSAVE, ISD::STACKRESTORE})
    setOperationAction(Op, MVT::i64, Expand);
  // P1b-2a (2026-12-05) cttz crash fix: LLVM expands an i32 / i64 cttz through a constant-pool lookup table that APARA
  // cannot address (Cannot select ConstantPool). A DAG combine (cttzNoTable) rewrites ONLY those two widths, before type
  // legalization, as ctpop(~x & (x - 1)); i8 / i16 keep LLVM's narrow expansion (marking CTTZ Custom disabled it and
  // made them 17 / 23 -> 47 instructions; first try CTPOP Custom widened every popcount: both reverted,
  // docs/steps/P1b2_corrections.md).
  setTargetDAGCombine({ISD::CTTZ, ISD::CTTZ_ZERO_UNDEF});
  // production refuses a variable-length array that still needs dynamic stack allocation after optimisation
  // (translate.py); same here, with production's wording (a VLA LLVM turned into a fixed array is fine)
  setOperationAction(ISD::DYNAMIC_STACKALLOC, MVT::i64, Custom);
  setOperationAction(ISD::SIGN_EXTEND_INREG, MVT::i1, Expand);

  for (MVT VT : MVT::integer_valuetypes()) {
    setLoadExtAction(ISD::EXTLOAD, VT, MVT::i1, Promote);
    setLoadExtAction(ISD::SEXTLOAD, VT, MVT::i1, Promote);
    setLoadExtAction(ISD::ZEXTLOAD, VT, MVT::i1, Promote);
  }
  setTruncStoreAction(MVT::i64, MVT::i1, Expand);

  // no C library (md/APARA_REJECTIONS.md R1): inline every memcpy / memset
  MaxStoresPerMemcpy = MaxStoresPerMemcpyOptSize = 1024;
  MaxStoresPerMemset = MaxStoresPerMemsetOptSize = 1024;
  MaxStoresPerMemmove = MaxStoresPerMemmoveOptSize = 1024;
}

const char *APARATargetLowering::getTargetNodeName(unsigned Opcode) const {
  switch (Opcode) {
  case APARAISD::BRCC: return "APARAISD::BRCC";
  case APARAISD::SELECT_CC: return "APARAISD::SELECT_CC";
  case APARAISD::GADDR: return "APARAISD::GADDR";
  case APARAISD::DOT_VI8: return "APARAISD::DOT_VI8";
  case APARAISD::DOT_VU8: return "APARAISD::DOT_VU8";
  case APARAISD::DOT_VI16: return "APARAISD::DOT_VI16";
  case APARAISD::DOT_VU16: return "APARAISD::DOT_VU16";
  case APARAISD::DOTACC_VI8: return "APARAISD::DOTACC_VI8";
  case APARAISD::DOTACC_VU8: return "APARAISD::DOTACC_VU8";
  case APARAISD::DOTACC_VI16: return "APARAISD::DOTACC_VI16";
  case APARAISD::DOTACC_VU16: return "APARAISD::DOTACC_VU16";
  case APARAISD::VREP_ADD: return "APARAISD::VREP_ADD";
  case APARAISD::VREP_SUB: return "APARAISD::VREP_SUB";
  case APARAISD::VREP_MUL: return "APARAISD::VREP_MUL";
  case APARAISD::VCASTW_S8: return "APARAISD::VCASTW_S8";
  case APARAISD::VCASTW_XI: return "APARAISD::VCASTW_XI";
  case APARAISD::VCASTW_U8: return "APARAISD::VCASTW_U8";
  case APARAISD::VCASTW_S16: return "APARAISD::VCASTW_S16";
  case APARAISD::VCASTW_U16: return "APARAISD::VCASTW_U16";
  case APARAISD::VCASTN_16: return "APARAISD::VCASTN_16";
  case APARAISD::VCASTN_32: return "APARAISD::VCASTN_32";
  case APARAISD::CALL: return "APARAISD::CALL";
  case APARAISD::RET: return "APARAISD::RET";
  default: return nullptr;
  }
}

// m021 (2026-11-27): APARAISD::SELECT_CC (cmov) yields one of its two value operands, so its sign bits / known
// bits are those both share. Without this, ComputeNumSignBits said 1 for every cmov result and a compare fed by
// one (a smax / smin chain on sext i8 data) took the 4-op overflow-exact form instead of sub + sign test.
static cl::opt<bool> SelCCBits("apara-selcc-bits", cl::init(true), cl::Hidden,  // default ON 2026-11-27: 855 gate 0 changes, 6 faster 0 slower
    cl::desc("sign / known bits of APARA SELECT_CC = those of both value operands"));


static cl::opt<bool> UCmpShorterOnly("apara-ucmp-sext-zext-shorter", cl::init(true), cl::Hidden,
    cl::desc("with -apara-ucmp-sext-zext: only where the cast form cannot lengthen the dependence chain"));
static cl::opt<bool> UCmpSExtZExt("apara-ucmp-sext-zext", cl::init(false), cl::Hidden,
    cl::desc("unsigned compare of two values sign-extended from <= 32 bits: zero-extend both, then subtract"));

unsigned APARATargetLowering::ComputeNumSignBitsForTargetNode(SDValue Op, const APInt &DemandedElts,
                                                              const SelectionDAG &DAG, unsigned Depth) const {
  if (SelCCBits && Op.getOpcode() == APARAISD::SELECT_CC) {
    unsigned A = DAG.ComputeNumSignBits(Op.getOperand(2), Depth + 1);
    if (A == 1)
      return 1;
    return std::min(A, DAG.ComputeNumSignBits(Op.getOperand(3), Depth + 1));
  }
  return 1;
}

void APARATargetLowering::computeKnownBitsForTargetNode(SDValue Op, KnownBits &Known, const APInt &DemandedElts,
                                                        const SelectionDAG &DAG, unsigned Depth) const {
  Known.resetAll();
  if (SelCCBits && Op.getOpcode() == APARAISD::SELECT_CC) {
    KnownBits A = DAG.computeKnownBits(Op.getOperand(2), Depth + 1);
    if (A.isUnknown())
      return;
    Known = A.intersectWith(DAG.computeKnownBits(Op.getOperand(3), Depth + 1));
  }
}

// a <cc> b  ==>  t <cc'> 0. APARA branches only test ONE register against zero (isa.txt l.536-551).
// Exact for every 64-bit operand (T1 compare fix, 2026-11-17):
//  * ==, != : t = a - b (exact modulo 2^64);
//  * >, <= are swapped into <, >= ;
//  * if LLVM's known bits prove a - b cannot overflow (both operands have >= 2 sign bits; unsigned: both sign
//    bits zero), t = a - b and its sign is the answer;
//  * otherwise the sign bit of an exact expression (Hacker's Delight 2-12): signed  d ^ ((a ^ b) & (d ^ a)),
//    unsigned borrow  (~a & b) | ((~a | b) & d), d = a - b.  (The T1 subtract-only form was wrong for an unsigned
//    range check `(z + 20000) >u 40000` that LLVM forms from `z > 20000 || z < -20000`: tripwire l2_7117_004/039/060.)
static std::pair<SDValue, unsigned> compareToZero(SelectionDAG &DAG, const SDLoc &DL, SDValue A, SDValue B,
                                                  ISD::CondCode CC) {
  auto IsZero = [](SDValue V) { auto *C = dyn_cast<ConstantSDNode>(V); return C && C->isZero(); };
  auto Sub = [&](SDValue X, SDValue Y) { return IsZero(Y) ? X : DAG.getNode(ISD::SUB, DL, MVT::i64, X, Y); };
  if (CC == ISD::SETEQ || CC == ISD::SETNE)
    return {Sub(A, B), CC == ISD::SETEQ ? APARACC::EQ : APARACC::NE};
  // IPB step 2 (2026-11-21): a signed compare with 0, -1 or 1 is a test of the register itself -- the branch / cmov
  // has all six conditions against 0 (APARA_ISA_VERIFIED §6: == > < >= <= !=). Exact for integers:
  // x < 1 == x <= 0, x > -1 == x >= 0, x >= 1 == x > 0, x <= -1 == x < 0. Before: a negate or a NOT on the chain.
  if (!ISD::isUnsignedIntSetCC(CC)) {
    if (isa<ConstantSDNode>(A) && !isa<ConstantSDNode>(B)) {
      std::swap(A, B);
      CC = ISD::getSetCCSwappedOperands(CC);
    }
    if (auto *K = dyn_cast<ConstantSDNode>(B)) {
      int64_t C = K->getSExtValue();
      switch (CC) {
      case ISD::SETLT: if (C == 0) return {A, APARACC::LT}; if (C == 1) return {A, APARACC::LE}; break;
      case ISD::SETLE: if (C == 0) return {A, APARACC::LE}; if (C == -1) return {A, APARACC::LT}; break;
      case ISD::SETGT: if (C == 0) return {A, APARACC::GT}; if (C == -1) return {A, APARACC::GE}; break;
      case ISD::SETGE: if (C == 0) return {A, APARACC::GE}; if (C == 1) return {A, APARACC::GT}; break;
      default: break;
      }
    }
  }
  if (CC == ISD::SETGT || CC == ISD::SETUGT || CC == ISD::SETLE || CC == ISD::SETULE) {
    std::swap(A, B);
    CC = ISD::getSetCCSwappedOperands(CC);
  }
  unsigned P = (CC == ISD::SETLT || CC == ISD::SETULT) ? APARACC::LT : APARACC::GE;
  if (CC != ISD::SETLT && CC != ISD::SETGE && CC != ISD::SETULT && CC != ISD::SETUGE)
    report_fatal_error("APARA: unsupported integer condition");
  bool Unsigned = ISD::isUnsignedIntSetCC(CC);
  SDValue D = DAG.getNode(ISD::SUB, DL, MVT::i64, A, B);
  if (!Unsigned) {
    if (DAG.ComputeNumSignBits(A) > 1 && DAG.ComputeNumSignBits(B) > 1)
      return {Sub(A, B), P};
    SDValue X = DAG.getNode(ISD::XOR, DL, MVT::i64, A, B);
    SDValue Y = DAG.getNode(ISD::XOR, DL, MVT::i64, D, A);
    return {DAG.getNode(ISD::XOR, DL, MVT::i64, D, DAG.getNode(ISD::AND, DL, MVT::i64, X, Y)), P};
  }
  if (DAG.SignBitIsZero(A) && DAG.SignBitIsZero(B))
    return {Sub(A, B), P};
  // dg001 (2026-11-27): both operands sign-extended from <= 32 bits (an i32 unsigned compare promoted with sext):
  // sign extension keeps unsigned order (w-bit values below 2^(w-1) stay, the rest map to the top of the range in
  // order), so a <u b == zext_w(a) <u zext_w(b); both are then non-negative and a - b is exact. One cast per side
  // (none on a side already non-negative; loop-invariant ones are hoisted) instead of the 2- / 4-level forms.
  if (UCmpSExtZExt) {
    unsigned SB = std::min(DAG.ComputeNumSignBits(A), DAG.ComputeNumSignBits(B));
    // ua004 (2026-11-27): only where it cannot lengthen the chain. A cast on a value computed in this block is one
    // more level; when one side is already non-negative the old form is 2 levels (and its a - b may fold, ua004:
    // (d - thr) - d = -thr), so the cast form is taken there only if every cast it needs is on a value from outside
    // the block (hoisted / off the chain: dg001's clamped bound). With neither side non-negative the old form is
    // the 4-level borrow and the casts (parallel) + sub always win.
    auto FromOutside = [](SDValue V) {
      while (V.getOpcode() == ISD::AssertSext || V.getOpcode() == ISD::AssertZext || V.getOpcode() == ISD::TRUNCATE ||
             V.getOpcode() == ISD::SIGN_EXTEND_INREG || V.getOpcode() == ISD::SIGN_EXTEND ||
             V.getOpcode() == ISD::ANY_EXTEND)
        V = V.getOperand(0);
      return isa<ConstantSDNode>(V) || V.getOpcode() == ISD::CopyFromReg;
    };
    bool NA = DAG.SignBitIsZero(A), NB = DAG.SignBitIsZero(B);
    bool Shorter = (!NA && !NB) || ((NA || FromOutside(A)) && (NB || FromOutside(B)));
    if (SB >= 33 && (Shorter || !UCmpShorterOnly)) {
      unsigned W = 65 - SB;
      MVT VT = W <= 8 ? MVT::i8 : W <= 16 ? MVT::i16 : MVT::i32;
      SDValue ZA = DAG.SignBitIsZero(A) ? A : DAG.getZeroExtendInReg(A, DL, VT);
      SDValue ZB = DAG.SignBitIsZero(B) ? B : DAG.getZeroExtendInReg(B, DL, VT);
      return {Sub(ZA, ZB), P};
    }
  }
  if (IsZero(B))                                   // a <u 0 is false, a >=u 0 is true: 0 <cc'> 0 says so
    return {DAG.getConstant(0, DL, MVT::i64), P};
  // IPB step 2: 0 <u b is b != 0, 0 >=u b is b == 0 (no operation).
  if (IsZero(A))
    return {B, P == APARACC::LT ? APARACC::NE : APARACC::EQ};
  // One operand known non-negative (sign bit 0, e.g. any constant in [0, 2^63)): 2 levels instead of 4.
  //   b >= 0:  a <u b  <=>  a >= 0 and a - b < 0 (no wrap)       <=>  (~a & (a - b)) < 0
  //   a >= 0:  a <u b  <=>  b < 0 (huge) or a - b < 0 (no wrap)  <=>  (b | (a - b)) < 0
  // (>=u is the same value tested with >= 0: P already says LT or GE.)
  if (DAG.SignBitIsZero(B))
    return {DAG.getNode(ISD::AND, DL, MVT::i64, DAG.getNOT(DL, A, MVT::i64), D), P};
  if (DAG.SignBitIsZero(A))
    return {DAG.getNode(ISD::OR, DL, MVT::i64, B, D), P};
  SDValue NA = DAG.getNOT(DL, A, MVT::i64);
  SDValue Borrow = DAG.getNode(ISD::OR, DL, MVT::i64, DAG.getNode(ISD::AND, DL, MVT::i64, NA, B),
                               DAG.getNode(ISD::AND, DL, MVT::i64, DAG.getNode(ISD::OR, DL, MVT::i64, NA, B), D));
  return {Borrow, P};
}

SDValue APARATargetLowering::lowerBR_CC(SDValue Op, SelectionDAG &DAG) const {
  SDLoc DL(Op);
  ISD::CondCode CC = cast<CondCodeSDNode>(Op.getOperand(1))->get();
  auto [T, P] = compareToZero(DAG, DL, Op.getOperand(2), Op.getOperand(3), CC);
  return DAG.getNode(APARAISD::BRCC, DL, MVT::Other, Op.getOperand(0), T,
                     DAG.getTargetConstant(P, DL, MVT::i64), Op.getOperand(4));
}

SDValue APARATargetLowering::lowerSELECT_CC(SDValue Op, SelectionDAG &DAG) const {
  SDLoc DL(Op);
  ISD::CondCode CC = cast<CondCodeSDNode>(Op.getOperand(4))->get();
  auto [T, P] = compareToZero(DAG, DL, Op.getOperand(0), Op.getOperand(1), CC);
  return DAG.getNode(APARAISD::SELECT_CC, DL, MVT::i64, T, DAG.getTargetConstant(P, DL, MVT::i64),
                     Op.getOperand(2), Op.getOperand(3));
}

SDValue APARATargetLowering::lowerGlobalAddress(SDValue Op, SelectionDAG &DAG) const {
  auto *GA = cast<GlobalAddressSDNode>(Op);
  SDLoc DL(Op);
  SDValue T = DAG.getTargetGlobalAddress(GA->getGlobal(), DL, MVT::i64, GA->getOffset());
  return DAG.getNode(APARAISD::GADDR, DL, MVT::i64, T);
}

// A constant vector = one 64-bit constant: element 0 in the most significant bits (big-endian word, the same
// image a word load of the vector's memory gives). Non-constant vectors: LLVM's default expansion (via memory).
// A stack slot is only 8-byte aligned (the frame is never realigned), whatever an IR alignment says.
static bool onStack(SDValue Ptr) {
  if (Ptr.getOpcode() == ISD::ADD)
    Ptr = Ptr.getOperand(0);
  return isa<FrameIndexSDNode>(Ptr);
}

// v4i64 / v2i64 load: one $ld ($u256 / $u128) when the address is proven 32 / 16-byte aligned and not on the stack,
// else N word loads (+ BUILD_VECTOR). Returning Op unchanged = legal (the LD256 / LD128 patterns).
SDValue APARATargetLowering::lowerWideLoad(SDValue Op, SelectionDAG &DAG) const {
  auto *L = cast<LoadSDNode>(Op);
  EVT VT = L->getMemoryVT();
  unsigned N = VT.getSizeInBits() / 64;
  if (L->getExtensionType() == ISD::NON_EXTLOAD && L->isSimple() && L->getAlign() >= Align(8 * N) &&
      !onStack(L->getBasePtr()) && L->getAddressingMode() == ISD::UNINDEXED)
    return Op;
  SDLoc DL(Op);
  SmallVector<SDValue, 4> Vals, Chains;
  for (unsigned K = 0; K < N; ++K) {
    SDValue P = DAG.getObjectPtrOffset(DL, L->getBasePtr(), TypeSize::getFixed(8 * K));
    SDValue W = DAG.getLoad(MVT::i64, DL, L->getChain(), P, L->getPointerInfo().getWithOffset(8 * K),
                            commonAlignment(L->getAlign(), 8 * K), L->getMemOperand()->getFlags());
    Vals.push_back(W);
    Chains.push_back(W.getValue(1));
  }
  SDValue V = DAG.getBuildVector(VT, DL, Vals);
  return DAG.getMergeValues({V, DAG.getNode(ISD::TokenFactor, DL, MVT::Other, Chains)}, DL);
}

SDValue APARATargetLowering::lowerWideStore(SDValue Op, SelectionDAG &DAG) const {
  auto *S = cast<StoreSDNode>(Op);
  EVT VT = S->getMemoryVT();
  unsigned N = VT.getSizeInBits() / 64;
  if (!S->isTruncatingStore() && S->isSimple() && S->getAlign() >= Align(8 * N) && !onStack(S->getBasePtr()) &&
      S->getAddressingMode() == ISD::UNINDEXED)
    return Op;
  SDLoc DL(Op);
  SmallVector<SDValue, 4> Chains;
  for (unsigned K = 0; K < N; ++K) {
    SDValue E = DAG.getNode(ISD::EXTRACT_VECTOR_ELT, DL, MVT::i64, S->getValue(), DAG.getVectorIdxConstant(K, DL));
    SDValue P = DAG.getObjectPtrOffset(DL, S->getBasePtr(), TypeSize::getFixed(8 * K));
    Chains.push_back(DAG.getStore(S->getChain(), DL, E, P, S->getPointerInfo().getWithOffset(8 * K),
                                  commonAlignment(S->getAlign(), 8 * K), S->getMemOperand()->getFlags()));
  }
  return DAG.getNode(ISD::TokenFactor, DL, MVT::Other, Chains);
}

SDValue APARATargetLowering::lowerBUILD_VECTOR(SDValue Op, SelectionDAG &DAG) const {
  SDLoc DL(Op);
  EVT VT = Op.getValueType();
  if (VT == MVT::v4i64 || VT == MVT::v2i64) {               // quad / pair = REG_SEQUENCE of its words
    static const unsigned Sub[4] = {APARA::sub0, APARA::sub1, APARA::sub2, APARA::sub3};
    SmallVector<SDValue, 9> Ops = {DAG.getTargetConstant(
        VT == MVT::v4i64 ? APARA::QPRRegClassID : APARA::DPRRegClassID, DL, MVT::i32)};
    for (unsigned K = 0; K < VT.getVectorNumElements(); ++K) {
      Ops.push_back(Op.getOperand(K));
      Ops.push_back(DAG.getTargetConstant(Sub[K], DL, MVT::i32));
    }
    return SDValue(DAG.getMachineNode(TargetOpcode::REG_SEQUENCE, DL, VT, Ops), 0);
  }
  if (APARAPack && (VT == MVT::v4i16 || VT == MVT::v2i32) && !ISD::isBuildVectorOfConstantSDNodes(Op.getNode()) &&
      !Op.isUndef()) {
    auto Lane = [&](unsigned K) {
      SDValue E = Op.getOperand(K);
      return E.isUndef() ? DAG.getConstant(0, DL, MVT::i64) : DAG.getAnyExtOrTrunc(E, DL, MVT::i64);
    };
    SDValue H[2];
    for (unsigned K = 0; K < 2; ++K) {
      if (VT == MVT::v2i32) {
        H[K] = Lane(K);
        continue;
      }
      // a 32-bit half = lane 2K in bits 31..16, lane 2K+1 in bits 15..0 ($pack keeps the low 32 bits)
      SDValue Hi = DAG.getNode(ISD::SHL, DL, MVT::i64, Lane(2 * K), DAG.getConstant(16, DL, MVT::i64));
      SDValue Lo = DAG.getNode(ISD::AND, DL, MVT::i64, Lane(2 * K + 1), DAG.getConstant(0xffff, DL, MVT::i64));
      H[K] = DAG.getNode(ISD::OR, DL, MVT::i64, Hi, Lo);
    }
    SDValue Ops[] = {DAG.getTargetConstant(APARA::DPRRegClassID, DL, MVT::i32), H[0],
                     DAG.getTargetConstant(APARA::sub0, DL, MVT::i32), H[1],
                     DAG.getTargetConstant(APARA::sub1, DL, MVT::i32)};
    // the pair as Untyped (v2i64 is deliberately not a legal type, see the constructor)
    SDValue T(DAG.getMachineNode(TargetOpcode::REG_SEQUENCE, DL, MVT::Untyped, Ops), 0);
    return SDValue(DAG.getMachineNode(APARA::PACK32, DL, VT, T), 0);
  }
  unsigned N = VT.getVectorNumElements(), W = VT.getScalarSizeInBits();
  uint64_t Packed = 0;
  for (unsigned I = 0; I < N; ++I) {
    SDValue E = Op.getOperand(I);
    uint64_t V = 0;
    if (auto *C = dyn_cast<ConstantSDNode>(E))
      V = C->getZExtValue() & maskTrailingOnes<uint64_t>(W);
    else if (!E.isUndef())
      return SDValue();
    Packed |= V << (64 - W * (I + 1));
  }
  return DAG.getNode(ISD::BITCAST, DL, VT, DAG.getConstant(Packed, DL, MVT::i64));
}

// (add (GADDR @g+o), C) with C outside imm10 -> (GADDR @g+o+C): one $set instead of $set + constant + add.
// Offsets inside imm10 stay separate (they become the [reg + imm10] field or one `+ imm`).
// Q3 (2026-11-18): `$v op rd (t) v x $replicate` takes x's low lane as every lane (verified on the simulator: lanes
// +5, -5 at vi8, x -2 at vi16). A vector + - * whose operand is a splat of a NON-constant scalar (a constant splat is
// already one packed constant) uses it directly: the splat was built through the stack frame (8 / 4 / 2 narrow stores
// + a word load). - only when the splat is the right operand.
// vector (shl x, splat k), k < lane width -> (mul x, splat 2^k): identical result modulo 2^width; APARA's vector ALU has
// + - * only (ISA_TO_LLVM.md B6), so a shift is otherwise expanded lane by lane. The multiply then takes $replicate.
static SDValue shlAsMul(SDNode *N, SelectionDAG &DAG) {
  if (N->getOpcode() != ISD::SHL || !N->getValueType(0).isVector())
    return SDValue();
  EVT VT = N->getValueType(0);
  unsigned W = VT.getScalarSizeInBits();
  if (W > 32)
    return SDValue();
  APInt K;
  if (!ISD::isConstantSplatVector(N->getOperand(1).getNode(), K) || K.getZExtValue() >= W)
    return SDValue();
  SDLoc DL(N);
  SDValue M = DAG.getConstant(APInt::getOneBitSet(W, K.getZExtValue()), DL, VT);
  return DAG.getNode(ISD::MUL, DL, VT, N->getOperand(0), M);
}

static SDValue replicate(SDNode *N, SelectionDAG &DAG, bool AllowIllegal) {
  EVT VT = N->getValueType(0);
  if (VT != MVT::v8i8 && VT != MVT::v4i16 && VT != MVT::v2i32)
    return SDValue();
  unsigned Opc = N->getOpcode() == ISD::ADD ? APARAISD::VREP_ADD : N->getOpcode() == ISD::SUB ? APARAISD::VREP_SUB
                                                                                                : APARAISD::VREP_MUL;
  for (unsigned I = 0; I < 2; ++I) {
    if (I == 0 && N->getOpcode() == ISD::SUB)
      continue;
    if (ISD::isBuildVectorOfConstantSDNodes(N->getOperand(I).getNode()))
      continue;                                      // a constant splat is one packed constant already
    SDValue S = DAG.getSplatValue(N->getOperand(I));
    if (!S || isa<ConstantSDNode>(S))
      continue;
    // after type legalisation only a splat value of a legal type may be used (an i32 lane value there would need an
    // any_extend of an illegal type: LegalizeDAG assertion, found 2026-11-21 with -apara-split-vectors)
    if (!AllowIllegal && !DAG.getTargetLoweringInfo().isTypeLegal(S.getValueType()))
      continue;
    SDLoc DL(N);
    SDValue X = DAG.getAnyExtOrTrunc(S, DL, MVT::i64);
    return DAG.getNode(Opc, DL, VT, N->getOperand(1 - I), X);
  }
  return SDValue();
}

// vector $cast (2026-11-19, semantics verified on the simulator): widening `$cast ($vi16) rd ($vi8) rs` writes the
// first four lanes, extended, to rd and the last four to rd+1 (zero-extended for $vu); narrowing reads rs, rs+1 (first
// half, second half) and truncates. v8i16 / v4i32 are not legal types (two words), so before type legalisation an
// extend becomes one $cast to a register pair whose halves are the two legal v4i16 / v2i32 values (CONCAT_VECTORS,
// which the type legaliser splits), and a truncate takes the two halves of its source. Before: every lane went
// through the stack frame (a 16-bit store per lane + word reloads).
static SDValue vectorCast(SDNode *N, SelectionDAG &DAG) {
  EVT VT = N->getValueType(0);
  SDValue Src = N->getOperand(0);
  EVT ST = Src.getValueType();
  SDLoc DL(N);
  if (N->getOpcode() == ISD::TRUNCATE) {
    unsigned Opc = (VT == MVT::v8i8 && ST == MVT::v8i16) ? APARAISD::VCASTN_16
                 : (VT == MVT::v4i16 && ST == MVT::v4i32) ? APARAISD::VCASTN_32 : 0;
    if (!Opc)
      return SDValue();
    EVT HT = ST.getHalfNumVectorElementsVT(*DAG.getContext());
    unsigned H = HT.getVectorNumElements();
    SDValue Lo = DAG.getNode(ISD::EXTRACT_SUBVECTOR, DL, HT, Src, DAG.getVectorIdxConstant(0, DL));
    SDValue Hi = DAG.getNode(ISD::EXTRACT_SUBVECTOR, DL, HT, Src, DAG.getVectorIdxConstant(H, DL));
    return DAG.getNode(Opc, DL, VT, Lo, Hi);
  }
  bool S = N->getOpcode() == ISD::SIGN_EXTEND;
  // 8 lanes 8 -> 32 bits (ratio 4): two adjacent-width $cast steps, 8 -> 16 (one word -> a pair), then 16 -> 32 on
  // each half (each word -> a pair): 3 instructions, the route the vectoriser's cost already assumes (vecCastCost).
  // Without this, the type legaliser takes the stack (store, 8 byte loads, 8 word stores, reloads: ~40 bundles per
  // 8 lanes; measured 2026-11-25 on 001, kernel 158 -> 243 ticks with -apara-split-vectors).
  if (ST == MVT::v8i8 && VT == MVT::v8i32) {
    SDValue P = DAG.getNode(S ? APARAISD::VCASTW_S8 : APARAISD::VCASTW_U8, DL, DAG.getVTList(MVT::v4i16, MVT::v4i16), Src);
    unsigned O2 = S ? APARAISD::VCASTW_S16 : APARAISD::VCASTW_U16;
    SDValue A = DAG.getNode(O2, DL, DAG.getVTList(MVT::v2i32, MVT::v2i32), P.getValue(0));
    SDValue B = DAG.getNode(O2, DL, DAG.getVTList(MVT::v2i32, MVT::v2i32), P.getValue(1));
    return DAG.getNode(ISD::CONCAT_VECTORS, DL, VT, A.getValue(0), A.getValue(1), B.getValue(0), B.getValue(1));
  }
  unsigned Opc = (ST == MVT::v8i8 && VT == MVT::v8i16) ? (S ? APARAISD::VCASTW_S8 : APARAISD::VCASTW_U8)
               : (ST == MVT::v4i16 && VT == MVT::v4i32) ? (S ? APARAISD::VCASTW_S16 : APARAISD::VCASTW_U16) : 0;
  if (!Opc)
    return SDValue();
  EVT HT = VT.getHalfNumVectorElementsVT(*DAG.getContext());
  SDValue W = DAG.getNode(Opc, DL, DAG.getVTList(HT, HT), Src);
  return DAG.getNode(ISD::CONCAT_VECTORS, DL, VT, W.getValue(0), W.getValue(1));
}

// ML (2026-11-22, branch ipb-ml-dot): vecreduce_add(mul(ext a, ext b)) with a, b of v8i8 / v4i16 (both sign- or both
// zero-extended, the product type at least twice the lane width so every product is exact) -> $dot (64-bit sum of lane
// products, APARA_ISA_VERIFIED.md row 7; hardware: lanes <= 16 bits). The 64-bit sum truncated to the reduction type
// equals the wrapping vector sum modulo 2^width, so the result is exact. Opt-in -apara-ml-dot.
namespace llvm { extern cl::opt<bool> APARAMLDotTTI; extern cl::opt<bool> APARADotWide; extern cl::opt<bool> APARAVReduce; }   // -apara-ml-dot, -apara-dot-wide
#define MLDot APARAMLDotTTI
static SDValue dotFromReduce(SDNode *N, SelectionDAG &DAG) {
  if (!MLDot || N->getOpcode() != ISD::VECREDUCE_ADD)
    return SDValue();
  SDValue M = N->getOperand(0);
  if (M.getOpcode() != ISD::MUL || !M.hasOneUse())
    return SDValue();
  SDValue A = M.getOperand(0), B = M.getOperand(1);
  if (A.getOpcode() != B.getOpcode() || (A.getOpcode() != ISD::SIGN_EXTEND && A.getOpcode() != ISD::ZERO_EXTEND))
    return SDValue();
  SDValue a = A.getOperand(0), b = B.getOperand(0);
  EVT VT = a.getValueType();
  // G2-v (-apara-dot-wide): 2 / 4 words of 8 / 16-bit lanes -> one $dot per 64-bit part, summed (same exact products)
  if (APARADotWide && VT == b.getValueType() && VT.isSimple() &&
      (VT == MVT::v16i8 || VT == MVT::v32i8 || VT == MVT::v8i16 || VT == MVT::v16i16) &&
      M.getValueType().getScalarSizeInBits() >= 2 * VT.getScalarSizeInBits()) {
    bool S = A.getOpcode() == ISD::SIGN_EXTEND;
    bool I8 = VT.getScalarSizeInBits() == 8;
    EVT PT = I8 ? MVT::v8i8 : MVT::v4i16;
    unsigned L = PT.getVectorNumElements(), K = VT.getVectorNumElements() / L;
    unsigned Opc = I8 ? (S ? APARAISD::DOT_VI8 : APARAISD::DOT_VU8) : (S ? APARAISD::DOT_VI16 : APARAISD::DOT_VU16);
    SDLoc DL(N);
    SDValue Sum;
    for (unsigned j = 0; j < K; ++j) {
      SDValue Idx = DAG.getVectorIdxConstant(j * L, DL);
      SDValue pa = DAG.getNode(ISD::EXTRACT_SUBVECTOR, DL, PT, a, Idx);
      SDValue pb = DAG.getNode(ISD::EXTRACT_SUBVECTOR, DL, PT, b, Idx);
      SDValue D = DAG.getNode(Opc, DL, MVT::i64, DAG.getBitcast(MVT::i64, pa), DAG.getBitcast(MVT::i64, pb));
      Sum = j ? DAG.getNode(ISD::ADD, DL, MVT::i64, Sum, D) : D;
    }
    EVT RT = N->getValueType(0);
    return RT == MVT::i64 ? Sum : DAG.getNode(ISD::TRUNCATE, DL, RT, Sum);
  }
  if (VT != b.getValueType() || (VT != MVT::v8i8 && VT != MVT::v4i16))
    return SDValue();
  if (M.getValueType().getScalarSizeInBits() < 2 * VT.getScalarSizeInBits())
    return SDValue();                                   // products must be exact in the product type
  bool S = A.getOpcode() == ISD::SIGN_EXTEND;
  unsigned Opc = VT == MVT::v8i8 ? (S ? APARAISD::DOT_VI8 : APARAISD::DOT_VU8)
                                 : (S ? APARAISD::DOT_VI16 : APARAISD::DOT_VU16);
  SDLoc DL(N);
  SDValue R = DAG.getNode(Opc, DL, MVT::i64, DAG.getBitcast(MVT::i64, a), DAG.getBitcast(MVT::i64, b));
  EVT RT = N->getValueType(0);
  return RT == MVT::i64 ? R : DAG.getNode(ISD::TRUNCATE, DL, RT, R);
}
// acc + trunc(dot(a, b)) -> trunc(dot_acc(anyext acc, a, b)): only the low bits of acc matter for the wrapping add
static SDValue dotAccumulate(SDNode *N, SelectionDAG &DAG) {
  if (!MLDot || N->getOpcode() != ISD::ADD || N->getValueType(0).isVector())
    return SDValue();
  for (unsigned I = 0; I < 2; ++I) {
    SDValue D = N->getOperand(I), Acc = N->getOperand(1 - I);
    bool Tr = D.getOpcode() == ISD::TRUNCATE;
    SDValue X = Tr ? D.getOperand(0) : D;
    unsigned O = X.getOpcode();
    if (!X.hasOneUse() || (Tr && !D.hasOneUse()))
      continue;
    unsigned Acc0;
    switch (O) {
    case APARAISD::DOT_VI8: Acc0 = APARAISD::DOTACC_VI8; break;
    case APARAISD::DOT_VU8: Acc0 = APARAISD::DOTACC_VU8; break;
    case APARAISD::DOT_VI16: Acc0 = APARAISD::DOTACC_VI16; break;
    case APARAISD::DOT_VU16: Acc0 = APARAISD::DOTACC_VU16; break;
    default: continue;
    }
    SDLoc DL(N);
    EVT RT = N->getValueType(0);
    SDValue A64 = RT == MVT::i64 ? Acc : DAG.getNode(ISD::ANY_EXTEND, DL, MVT::i64, Acc);
    SDValue R = DAG.getNode(Acc0, DL, MVT::i64, A64, X.getOperand(0), X.getOperand(1));
    return RT == MVT::i64 ? R : DAG.getNode(ISD::TRUNCATE, DL, RT, R);
  }
  return SDValue();
}

// ML $dot: a vector multiply of two extends of 64-bit vectors of 8 / 16-bit lanes (both sext or both zext) whose only
// user is reduce.add: the extends are sunk next to it (they are free there -- $dot extends the lanes itself; across
// blocks the wide v8i32 / v4i32 value would be split, kept live and spilled). Same mechanism as AArch64's umull/sdot.
static bool sinkDotExtends(Instruction *I, SmallVectorImpl<Use *> &Ops) {
  if (!MLDot || I->getOpcode() != Instruction::Mul || !I->getType()->isVectorTy() || !I->hasOneUse())
    return false;
  auto *R = dyn_cast<IntrinsicInst>(I->user_back());
  if (!R || R->getIntrinsicID() != Intrinsic::vector_reduce_add)
    return false;
  auto *A = dyn_cast<CastInst>(I->getOperand(0)), *B = dyn_cast<CastInst>(I->getOperand(1));
  if (!A || !B || A->getOpcode() != B->getOpcode() ||
      (A->getOpcode() != Instruction::SExt && A->getOpcode() != Instruction::ZExt))
    return false;
  auto *VT = dyn_cast<FixedVectorType>(A->getSrcTy());
  if (!VT || VT != B->getSrcTy() || VT->getPrimitiveSizeInBits() != 64 ||
      !(VT->getElementType()->isIntegerTy(8) || VT->getElementType()->isIntegerTy(16)))
    return false;
  for (unsigned K = 0; K < 2; ++K)
    if (cast<Instruction>(I->getOperand(K))->getParent() != I->getParent())
      Ops.push_back(&I->getOperandUse(K));
  return !Ops.empty();
}

// P1b-2b (-apara-vreduce): reduce.add of a one-register vector -> $vreduce + (signed lanes; low bits = wrapping sum)
static SDValue vreduceFromReduce(SDNode *N, SelectionDAG &DAG) {
  if (!APARAVReduce || N->getOpcode() != ISD::VECREDUCE_ADD)
    return SDValue();
  SDValue V = N->getOperand(0);
  EVT VT = V.getValueType();
  unsigned IID = VT == MVT::v8i8 ? Intrinsic::apara_vreduce_add_vi8 : VT == MVT::v4i16 ? Intrinsic::apara_vreduce_add_vi16
               : VT == MVT::v2i32 ? Intrinsic::apara_vreduce_add_vi32 : 0;
  if (!IID)
    return SDValue();
  SDLoc DL(N);
  SDValue R = DAG.getNode(ISD::INTRINSIC_WO_CHAIN, DL, MVT::i64, DAG.getTargetConstant(IID, DL, MVT::i64),
                          DAG.getBitcast(MVT::i64, V));
  EVT RT = N->getValueType(0);
  return RT == MVT::i64 ? R : DAG.getNode(ISD::TRUNCATE, DL, RT, R);
}
// P1b-2a: i32 / i64 cttz without LLVM's lookup table: cttz(x) = ctpop(~x & (x - 1)) (CTPOP is expanded as usual)
static SDValue cttzNoTable(SDNode *N, SelectionDAG &DAG) {
  if (N->getOpcode() != ISD::CTTZ && N->getOpcode() != ISD::CTTZ_ZERO_UNDEF)
    return SDValue();
  EVT VT = N->getValueType(0);
  if (VT != MVT::i32 && VT != MVT::i64)
    return SDValue();
  SDLoc DL(N);
  SDValue X = N->getOperand(0);
  SDValue T = DAG.getNode(ISD::AND, DL, VT, DAG.getNOT(DL, X, VT),
                          DAG.getNode(ISD::SUB, DL, VT, X, DAG.getConstant(1, DL, VT)));
  return DAG.getNode(ISD::CTPOP, DL, VT, T);
}
// Bug fix 2026-12-06 (blind test m055): the APARA-C widening macros ap_vcast_{vi,vu}{16,32}_from_{vi,vu}{8,16} return
// a register pair (<2 x i64>, deliberately an ILLEGAL type here), and nothing lowered the intrinsic, so the type
// legaliser died ("Do not know how to split the result of this operator"). The hardware instruction exists (CASTW_*,
// already used by vectorCast for LLVM's own sign/zero-extends): map the intrinsic onto it before type legalisation and
// hand the pair back as a BUILD_VECTOR of its two halves, which the legaliser splits into two words.
// Reference meaning (apara_c.h ap__lconv): integer widening sign-extends a signed source and zero-extends an unsigned
// one; the destination's signedness does not change the bits. Float and 4-bit widenings have no single instruction and
// are left as before.
// Bug fix 2026-12-06 (blind test m055: macro word copies issued ~1 store per bundle although 4 fit): the APARA-C memory
// macros (ap_ld_<t> / ap_st_<t>, ld/st u128 / u256) are IR intrinsics marked "touch only the pointer argument", but
// without this hook SelectionDAG gives their machine instructions NO memory operand, so the scheduler and the bundler
// must assume each may touch ANY memory and keep every macro load / store in program order. Here each one states
// exactly which bytes it touches (the pointer + the access width), so accesses to different objects can share bundles
// while real overlaps stay ordered by alias analysis. ldpi (address = base + moving index) has no known offset: left
// conservative. Switch -apara-macro-memops (default on).
static cl::opt<bool> APARAMacroMemops("apara-macro-memops", cl::init(true),
    cl::desc("APARA: give the APARA-C memory macros exact memory operands (2026-12-06)"));
bool APARATargetLowering::getTgtMemIntrinsic(IntrinsicInfo &Info, const CallInst &I, MachineFunction &MF,
                                             unsigned Intrinsic) const {
  if (!APARAMacroMemops)
    return false;
  StringRef N = Intrinsic::getBaseName((Intrinsic::ID)Intrinsic);
  bool Ld = N.consume_front("llvm.apara.ld."), St = !Ld && N.consume_front("llvm.apara.st.");
  if (!Ld && !St)
    return false;
  EVT VT;
  if (N == "u128") VT = MVT::v2i64;
  else if (N == "u256") VT = MVT::v4i64;
  else {
    unsigned Bits = 0;
    if (N.size() < 2 || N.drop_front(1).getAsInteger(10, Bits) || !(Bits == 8 || Bits == 16 || Bits == 32 || Bits == 64))
      return false;
    VT = MVT::getIntegerVT(Bits);
  }
  Info.opc = Ld ? ISD::INTRINSIC_W_CHAIN : ISD::INTRINSIC_VOID;
  Info.memVT = VT;
  Info.ptrVal = I.getArgOperand(0);
  Info.offset = 0;
  // APARA allows ALIGNED accesses only (ISA): a macro load / store of N bytes is N-byte aligned by its contract.
  // (Align(1) here made LLVM split ld/st u128 / u256 into byte accesses -- caught by the emit check.)
  Info.align = Align(VT.getStoreSize().getFixedValue());
  Info.flags = Ld ? MachineMemOperand::MOLoad : MachineMemOperand::MOStore;
  return true;
}

static cl::opt<bool> APARAVcastWidenFix("apara-vcast-widen-fix", cl::init(true),
    cl::desc("APARA: lower the widening vcast macros (register-pair result) onto CASTW (2026-12-06 crash fix)"));
static SDValue vcastWidenIntrinsic(SDNode *N, SelectionDAG &DAG) {
  if (!APARAVcastWidenFix || N->getOpcode() != ISD::INTRINSIC_WO_CHAIN || N->getValueType(0) != MVT::v2i64)
    return SDValue();
  unsigned Opc = 0;
  switch (N->getConstantOperandVal(0)) {
  // (all 27 widening forms go through the XI table below, so each macro emits exactly its own instruction / type
  //  tags -- the 1:1 macro promise; the CASTW mapping used before gave the right bits but the source's tag)
  default: {
    // every other widening vcast macro (4 -> 8 bits, float formats): its one-instruction XI_vcast_* pattern
    // (APARAMacroInstrs.td) through APARAISD::VCASTW_XI; the table lists all 27 widening forms of the ISA
    unsigned XI = 0;
#define APARA_VCW(FD, FS, B, A) \
    case Intrinsic::apara_vcast_##FD##B##_from_##FS##A: XI = APARA::XI_vcast_##FD##B##_from_##FS##A; break;
#define APARA_VCW3(FD, FS) APARA_VCW(FD, FS, 8, 4) APARA_VCW(FD, FS, 16, 8) APARA_VCW(FD, FS, 32, 16)
    switch (N->getConstantOperandVal(0)) {
      APARA_VCW3(vi, vi) APARA_VCW3(vi, vu) APARA_VCW3(vi, vf) APARA_VCW3(vu, vi) APARA_VCW3(vu, vu) APARA_VCW3(vu, vf)
      APARA_VCW3(vf, vi) APARA_VCW3(vf, vu) APARA_VCW3(vf, vf)
    default: break;
    }
#undef APARA_VCW3
#undef APARA_VCW
    if (!XI)
      return SDValue();
    SDLoc DLx(N);
    SDValue Wx = DAG.getNode(APARAISD::VCASTW_XI, DLx, DAG.getVTList(MVT::i64, MVT::i64),
                             DAG.getTargetConstant(XI, DLx, MVT::i32), N->getOperand(1));
    return DAG.getNode(ISD::BUILD_VECTOR, DLx, MVT::v2i64, Wx.getValue(0), Wx.getValue(1));
  }
  }
  SDLoc DL(N);
  SDValue W = DAG.getNode(Opc, DL, DAG.getVTList(MVT::i64, MVT::i64), N->getOperand(1));
  return DAG.getNode(ISD::BUILD_VECTOR, DL, MVT::v2i64, W.getValue(0), W.getValue(1));
}
// Part 1 close-out 2026-12-06: the 128-bit pair macros (ap_ld_u128, ap_st_u128, ap_pack_128_32) use <2 x i64>, an
// ILLEGAL type here on purpose (a legal v2i64 changed the vectoriser's plans), so the type legaliser died on them
// ("Do not know how to split ..."). Before type legalisation each becomes word operations with the SAME meaning as the
// reference (compiler/include/apara_c.h):
//   ap_ld_u128(p)       = memcpy 16 bytes  -> words at p and p+8 (BUILD_VECTOR, split by the legaliser)
//   ap_st_u128(p, v)    = memcpy 16 bytes  -> words v[0] at p, v[1] at p+8
//   ap_pack_128_32(q)   = {pack_64_32(q0, q1), pack_64_32(q2, q3)}   (q is a legal v4i64 quad: lanes = sub-registers)
// Each word access keeps its part of the macro's memory operand (offset 0 / 8, 8 bytes), so ordering stays exact;
// APARALoadStoreMerge may still join two 16-byte-aligned words into one $ld / $st ($u128).
static SDValue pairMacros(SDNode *N, SelectionDAG &DAG) {
  unsigned Opc = N->getOpcode();
  if (Opc != ISD::INTRINSIC_W_CHAIN && Opc != ISD::INTRINSIC_VOID && Opc != ISD::INTRINSIC_WO_CHAIN)
    return SDValue();
  unsigned IdIdx = Opc == ISD::INTRINSIC_WO_CHAIN ? 0 : 1;
  auto *IdC = dyn_cast<ConstantSDNode>(N->getOperand(IdIdx));
  if (!IdC)
    return SDValue();
  unsigned IID = IdC->getZExtValue();
  SDLoc DL(N);
  if (N->getValueType(0) != MVT::v2i64 && !(Opc == ISD::INTRINSIC_VOID && N->getNumOperands() == 4) &&
      IID != Intrinsic::apara_pack_64_16)
    return SDValue();                              // already rewritten (word-sized form) or not a pair form
  // ONE instruction each (the 1:1 macro promise): the same intrinsic with word-sized results / operands, selected by
  // hand in APARADAGToDAGISel::Select (LD128 / ST128 / XI_pack_128_32 + sub-registers); the memory operand is kept
  if (IID == Intrinsic::apara_ld_u128 && Opc == ISD::INTRINSIC_W_CHAIN) {
    auto *M = cast<MemSDNode>(N);
    SDValue Ops[] = {N->getOperand(0), N->getOperand(1), N->getOperand(2)};
    SDValue R = DAG.getMemIntrinsicNode(ISD::INTRINSIC_W_CHAIN, DL, DAG.getVTList(MVT::i64, MVT::i64, MVT::Other), Ops,
                                        M->getMemoryVT(), M->getMemOperand());
    SDValue V = DAG.getNode(ISD::BUILD_VECTOR, DL, MVT::v2i64, R.getValue(0), R.getValue(1));
    return DAG.getMergeValues({V, R.getValue(2)}, DL);
  }
  if (IID == Intrinsic::apara_st_u128 && Opc == ISD::INTRINSIC_VOID) {
    auto *M = cast<MemSDNode>(N);
    SDValue V = N->getOperand(3);
    SDValue Ops[] = {N->getOperand(0), N->getOperand(1), N->getOperand(2),
                     DAG.getNode(ISD::EXTRACT_VECTOR_ELT, DL, MVT::i64, V, DAG.getVectorIdxConstant(0, DL)),
                     DAG.getNode(ISD::EXTRACT_VECTOR_ELT, DL, MVT::i64, V, DAG.getVectorIdxConstant(1, DL))};
    return DAG.getMemIntrinsicNode(ISD::INTRINSIC_VOID, DL, DAG.getVTList(MVT::Other), Ops, M->getMemoryVT(),
                                   M->getMemOperand());
  }
  // $pack with more than 2 input registers (pack_128_32: 4 -> 2, pack_64_16: 4 -> 1) is in the ISA document, but the
  // APARA assembler refuses it ("Pack: number of input regs > 2"). Owner 2026-12-06: "we move as the engine behaves"
  // -> legal sequences with exactly the reference meaning (compiler/include/apara_c.h):
  //   pack_128_32(q) = {pack_64_32(q0, q1), pack_64_32(q2, q3)}
  //   pack_64_16(q)  = pack_64_32((q0 & 0xffff) << 16 | (q1 & 0xffff), (q2 & 0xffff) << 16 | (q3 & 0xffff))
  if ((IID == Intrinsic::apara_pack_128_32 || IID == Intrinsic::apara_pack_64_16) && Opc == ISD::INTRINSIC_WO_CHAIN) {
    SDValue Q = N->getOperand(1);
    auto Lane = [&](unsigned K) {
      return DAG.getNode(ISD::EXTRACT_VECTOR_ELT, DL, MVT::i64, Q, DAG.getVectorIdxConstant(K, DL));
    };
    SDValue P32 = DAG.getTargetConstant(Intrinsic::apara_pack_64_32, DL, MVT::i64);
    if (IID == Intrinsic::apara_pack_128_32) {
      SDValue H0 = DAG.getNode(ISD::INTRINSIC_WO_CHAIN, DL, MVT::i64, P32, Lane(0), Lane(1));
      SDValue H1 = DAG.getNode(ISD::INTRINSIC_WO_CHAIN, DL, MVT::i64, P32, Lane(2), Lane(3));
      return DAG.getNode(ISD::BUILD_VECTOR, DL, MVT::v2i64, H0, H1);
    }
    SDValue M16 = DAG.getConstant(0xffff, DL, MVT::i64), S16 = DAG.getConstant(16, DL, MVT::i64);
    auto Half = [&](unsigned K) {
      SDValue Hi = DAG.getNode(ISD::SHL, DL, MVT::i64, DAG.getNode(ISD::AND, DL, MVT::i64, Lane(K), M16), S16);
      return DAG.getNode(ISD::OR, DL, MVT::i64, Hi, DAG.getNode(ISD::AND, DL, MVT::i64, Lane(K + 1), M16));
    };
    return DAG.getNode(ISD::INTRINSIC_WO_CHAIN, DL, MVT::i64, P32, Half(0), Half(2));
  }
  return SDValue();
}

// 2026-12-06 (blind test, defect B): ap_addi_<t>(a, imm) with an immediate outside the instruction's 10-bit signed
// field crashed ("Cannot select"). The register form ap_add_<t>(a, imm-in-a-register) means the same (the engine treats
// the register operand exactly like the immediate: same width rule), so out-of-range immediates use it.
static SDValue addiRange(SDNode *N, SelectionDAG &DAG) {
  if (N->getOpcode() != ISD::INTRINSIC_WO_CHAIN)
    return SDValue();
  StringRef Nm = Intrinsic::getBaseName((Intrinsic::ID)N->getConstantOperandVal(0));
  if (!Nm.consume_front("llvm.apara.addi."))
    return SDValue();
  auto *C = dyn_cast<ConstantSDNode>(N->getOperand(2));
  if (!C || isInt<10>(C->getSExtValue()))
    return SDValue();
  Intrinsic::ID Add = Function::lookupIntrinsicID(("llvm.apara.add." + Nm).str());
  if (Add == Intrinsic::not_intrinsic)
    return SDValue();
  SDLoc DL(N);
  return DAG.getNode(ISD::INTRINSIC_WO_CHAIN, DL, MVT::i64, DAG.getTargetConstant(Add, DL, MVT::i64), N->getOperand(1),
                     DAG.getConstant(C->getSExtValue(), DL, MVT::i64));
}

SDValue APARATargetLowering::PerformDAGCombine(SDNode *N, DAGCombinerInfo &DCI) const {
  if (DCI.isBeforeLegalize()) {
    if (SDValue D = pairMacros(N, DCI.DAG))
      return D;
    if (SDValue D = addiRange(N, DCI.DAG))
      return D;
  }
  if (SDValue D = cttzNoTable(N, DCI.DAG))
    return D;
  if (SDValue D = dotFromReduce(N, DCI.DAG))
    return D;
  if (SDValue D = vreduceFromReduce(N, DCI.DAG))
    return D;
  if (SDValue D = dotAccumulate(N, DCI.DAG))
    return D;
  if (SDValue D = vcastWidenIntrinsic(N, DCI.DAG))
    return D;
  if ((N->getOpcode() == ISD::SIGN_EXTEND || N->getOpcode() == ISD::ZERO_EXTEND || N->getOpcode() == ISD::TRUNCATE) &&
      N->getValueType(0).isVector())
    return DCI.isBeforeLegalize() ? vectorCast(N, DCI.DAG) : SDValue();
  if (N->getValueType(0).isVector()) {
    if (DCI.isBeforeLegalize())
      if (SDValue M = shlAsMul(N, DCI.DAG))
        return M;
    if (N->getOpcode() == ISD::ADD || N->getOpcode() == ISD::SUB || N->getOpcode() == ISD::MUL)
      return replicate(N, DCI.DAG, DCI.isBeforeLegalize());
    return SDValue();
  }
  if (N->getOpcode() != ISD::ADD || N->getValueType(0) != MVT::i64)
    return SDValue();
  for (unsigned I = 0; I < 2; ++I) {
    SDValue G = N->getOperand(I);
    auto *C = dyn_cast<ConstantSDNode>(N->getOperand(1 - I));
    if (!C || G.getOpcode() != APARAISD::GADDR || isInt<10>(C->getSExtValue()))
      continue;
    auto *TGA = dyn_cast<GlobalAddressSDNode>(G.getOperand(0));
    if (!TGA)
      continue;
    SDLoc DL(N);
    SDValue T = DCI.DAG.getTargetGlobalAddress(TGA->getGlobal(), DL, MVT::i64,
                                               TGA->getOffset() + C->getSExtValue());
    return DCI.DAG.getNode(APARAISD::GADDR, DL, MVT::i64, T);
  }
  return SDValue();
}

SDValue APARATargetLowering::LowerOperation(SDValue Op, SelectionDAG &DAG) const {
  switch (Op.getOpcode()) {
  case ISD::BR_CC: return lowerBR_CC(Op, DAG);
  case ISD::SELECT_CC: return lowerSELECT_CC(Op, DAG);
  case ISD::GlobalAddress: return lowerGlobalAddress(Op, DAG);
  case ISD::BUILD_VECTOR: return lowerBUILD_VECTOR(Op, DAG);
  case ISD::LOAD: return lowerWideLoad(Op, DAG);
  case ISD::EXTRACT_VECTOR_ELT:
    // quad (v4i64): constant index = a sub-register, always. Packed lanes (v8i8 / v4i16 / v2i32): one $slice only
    // with -apara-slice (W2, opt-in: register reuse serialises lane chains in the bundler -- 9 slower on the 855 set)
    if (!isa<ConstantSDNode>(Op.getOperand(1)))
      return SDValue();
    return (Op.getOperand(0).getValueType() == MVT::v4i64 || APARASlice) ? Op : SDValue();
  case ISD::STORE: return lowerWideStore(Op, DAG);
  case ISD::DYNAMIC_STACKALLOC:
    aparaRefuse(DAG.getMachineFunction().getFunction(),
                "APARA: a variable-length array, or a local variable that needs more than 8-byte alignment (e.g. a struct holding "
                "ap_u256), is not supported: the APARA stack is 8-byte aligned (make it static / global)");
    return DAG.getMergeValues({DAG.getConstant(0, SDLoc(Op), Op.getValueType()), Op.getOperand(0)}, SDLoc(Op));
  case ISD::VASTART: return lowerVASTART(Op, DAG);
  case ISD::VAARG: return lowerVAARG(Op, DAG);
  default: report_fatal_error("APARA: unexpected custom lowering");
  }
}

// ---- calls (codegen.py: r1 result, r2-r5 arguments, stack arguments at FP + 8) ---------
SDValue APARATargetLowering::LowerFormalArguments(SDValue Chain, CallingConv::ID CC, bool IsVarArg,
                                                  const SmallVectorImpl<ISD::InputArg> &Ins, const SDLoc &DL,
                                                  SelectionDAG &DAG, SmallVectorImpl<SDValue> &InVals) const {
  MachineFunction &MF = DAG.getMachineFunction();
  SmallVector<CCValAssign, 8> Locs;
  CCState CCInfo(CC, IsVarArg, MF, Locs, *DAG.getContext());
  CCInfo.AnalyzeFormalArguments(Ins, CC_APARA);     // the fixed arguments: same places as a non-variadic call
  // variadic: the first variadic slot follows the fixed stack arguments (the caller used CC_APARA_VarArgSlot)
  HasVarArgsFI = IsVarArg;
  if (IsVarArg)
    VarArgsFI = MF.getFrameInfo().CreateFixedObject(8, CCInfo.getStackSize() + 8, true);
  for (unsigned I = 0; I < Locs.size(); ++I) {
    CCValAssign &VA = Locs[I];
    SDValue V;
    if (VA.isRegLoc()) {
      Register VReg = MF.getRegInfo().createVirtualRegister(&APARA::GPRRegClass);
      MF.getRegInfo().addLiveIn(VA.getLocReg(), VReg);
      V = DAG.getCopyFromReg(Chain, DL, VReg, MVT::i64);
    } else if (VA.getValVT() == MVT::v4i64) {
      // 2026-12-06: ap_u256 by value (CC_APARA: 32 bytes on the stack, 8-byte slot alignment only) -> lowerWideLoad
      // splits it into four aligned word loads
      int FI = MF.getFrameInfo().CreateFixedObject(32, VA.getLocMemOffset() + 8, true);
      InVals.push_back(DAG.getLoad(MVT::v4i64, DL, Chain, DAG.getFrameIndex(FI, MVT::i64), MachinePointerInfo(), Align(8)));
      continue;
    } else {
      int FI = MF.getFrameInfo().CreateFixedObject(8, VA.getLocMemOffset() + 8, true);
      V = DAG.getLoad(MVT::i64, DL, Chain, DAG.getFrameIndex(FI, MVT::i64), MachinePointerInfo());
    }
    if (VA.getValVT() != MVT::i64) {
      if (VA.getLocInfo() == CCValAssign::SExt)
        V = DAG.getNode(ISD::AssertSext, DL, MVT::i64, V, DAG.getValueType(VA.getValVT()));
      else if (VA.getLocInfo() == CCValAssign::ZExt)
        V = DAG.getNode(ISD::AssertZext, DL, MVT::i64, V, DAG.getValueType(VA.getValVT()));
      V = DAG.getNode(ISD::TRUNCATE, DL, VA.getValVT(), V);
    }
    InVals.push_back(V);
  }
  return Chain;
}

SDValue APARATargetLowering::LowerCall(CallLoweringInfo &CLI, SmallVectorImpl<SDValue> &InVals) const {
  SelectionDAG &DAG = CLI.DAG;
  SDLoc DL = CLI.DL;
  MachineFunction &MF = DAG.getMachineFunction();
  CLI.IsTailCall = false;
  // production's `long long *__va_start();` (programs written `#ifdef __APARA__`): no call, the address of this
  // variadic function's first variadic slot
  // apara.h's `const` instruction functions: __apara_dot_{vi8,vu8,vi16,vu16}(a, b) -> $dot,
  // __apara_dot_acc_*(acc, a, b) -> $dot $accumulate. No call: one node, scheduled / allocated by LLVM like any op.
  if (auto *G = dyn_cast<GlobalAddressSDNode>(CLI.Callee))
    if (G->getGlobal()->isDeclaration() && G->getGlobal()->getName().starts_with("__apara_dot_")) {
      StringRef N = G->getGlobal()->getName().drop_front(strlen("__apara_dot_"));
      bool Acc = N.consume_front("acc_");
      static const std::pair<const char *, unsigned> Ty[] = {
          {"vi8", 0}, {"vu8", 1}, {"vi16", 2}, {"vu16", 3}};
      int K = -1;
      for (auto &T : Ty) if (N == T.first) K = T.second;
      if (K < 0 || CLI.OutVals.size() != (Acc ? 3u : 2u) || CLI.Ins.size() != 1)
        report_fatal_error(Twine("APARA: unknown or misused instruction function ") + G->getGlobal()->getName());
      unsigned Opc = (Acc ? APARAISD::DOTACC_VI8 : APARAISD::DOT_VI8) + K;
      SmallVector<SDValue, 3> Ops;
      for (SDValue V : CLI.OutVals)
        Ops.push_back(V.getValueType() == MVT::i64 ? V : DAG.getNode(ISD::ANY_EXTEND, CLI.DL, MVT::i64, V));
      SDValue R = DAG.getNode(Opc, CLI.DL, MVT::i64, Ops);
      if (CLI.Ins[0].VT != MVT::i64) R = DAG.getNode(ISD::TRUNCATE, CLI.DL, CLI.Ins[0].VT, R);
      InVals.push_back(R);
      return CLI.Chain;
    }
  if (auto *G = dyn_cast<GlobalAddressSDNode>(CLI.Callee))
    if (G->getGlobal()->getName() == "__va_start" && G->getGlobal()->isDeclaration()) {
      if (!HasVarArgsFI)
        aparaRefuse(DAG.getMachineFunction().getFunction(), "APARA: __va_start() used outside a variadic function");
      for (unsigned I = 0; I < CLI.Ins.size(); ++I)
        InVals.push_back(HasVarArgsFI ? DAG.getFrameIndex(VarArgsFI, MVT::i64) : DAG.getConstant(0, CLI.DL, MVT::i64));
      return CLI.Chain;
    }

  SmallVector<CCValAssign, 8> ArgLocs;
  CCState CCInfo(CLI.CallConv, CLI.IsVarArg, MF, ArgLocs, *DAG.getContext());
  for (unsigned I = 0; I < CLI.Outs.size(); ++I) {          // fixed args first, then the variadic slots
    MVT VT = CLI.Outs[I].VT;
    CCAssignFn *Fn = CLI.Outs[I].IsFixed ? CC_APARA : CC_APARA_VarArgSlot;
    if (Fn(I, VT, VT, CCValAssign::Full, CLI.Outs[I].Flags, CCInfo))
      report_fatal_error("APARA: cannot pass a call argument");
  }
  unsigned Bytes = CCInfo.getStackSize();
  // A struct passed BY VALUE (byval pointer): the callee may modify its parameter, so the caller passes the address
  // of its OWN copy (as Lanai does), never of the original object (found 2026-11-18: tests/abi/struct_byval_escape.c
  // changed the caller's struct). The copy is always inline -- APARA has no C library memcpy.
  SDValue Chain = CLI.Chain;
  SmallVector<SDValue, 8> ByValCopy(CLI.Outs.size());
  for (unsigned I = 0; I < CLI.Outs.size(); ++I) {
    ISD::ArgFlagsTy Flags = CLI.Outs[I].Flags;
    if (!Flags.isByVal())
      continue;
    unsigned Size = Flags.getByValSize();
    Align A = Flags.getNonZeroByValAlign();
    int FI = MF.getFrameInfo().CreateStackObject(Size, A, false);
    SDValue FIPtr = DAG.getFrameIndex(FI, MVT::i64);
    Chain = DAG.getMemcpy(Chain, DL, FIPtr, CLI.OutVals[I], DAG.getConstant(Size, DL, MVT::i64), A,
                          /*isVol=*/false, /*AlwaysInline=*/true, /*isTailCall=*/false, MachinePointerInfo(),
                          MachinePointerInfo());
    ByValCopy[I] = FIPtr;
  }
  Chain = DAG.getCALLSEQ_START(Chain, Bytes, 0, DL);

  SmallVector<std::pair<unsigned, SDValue>, 4> RegArgs;
  SmallVector<SDValue, 8> Stores;
  for (unsigned I = 0; I < ArgLocs.size(); ++I) {
    CCValAssign &VA = ArgLocs[I];
    SDValue Arg = ByValCopy[I] ? ByValCopy[I] : CLI.OutVals[I];
    if (VA.getLocInfo() == CCValAssign::SExt)
      Arg = DAG.getNode(ISD::SIGN_EXTEND, DL, MVT::i64, Arg);
    else if (VA.getLocInfo() == CCValAssign::ZExt)
      Arg = DAG.getNode(ISD::ZERO_EXTEND, DL, MVT::i64, Arg);
    else if (VA.getLocInfo() == CCValAssign::AExt)
      Arg = DAG.getNode(ISD::ANY_EXTEND, DL, MVT::i64, Arg);
    if (VA.isRegLoc()) {
      RegArgs.push_back({VA.getLocReg(), Arg});
    } else {                                     // [SP + 8 + offset]: the callee's FP + 8 + offset
      SDValue SP = DAG.getRegister(APARA::R27, MVT::i64);
      SDValue Addr = DAG.getNode(ISD::ADD, DL, MVT::i64, SP,
                                 DAG.getIntPtrConstant(VA.getLocMemOffset() + 8, DL));
      // (2026-12-06) the stack slot is 8-byte aligned whatever the value's type: an ap_u256 argument must not become
      // one 32-byte $st at an 8-aligned address -- Align(8) makes lowerWideStore split it into four word stores
      Stores.push_back(DAG.getStore(Chain, DL, Arg, Addr, MachinePointerInfo(), Align(8)));
    }
  }
  if (!Stores.empty())
    Chain = DAG.getNode(ISD::TokenFactor, DL, MVT::Other, Stores);

  SDValue Callee = CLI.Callee;
  if (auto *G = dyn_cast<GlobalAddressSDNode>(Callee))
    Callee = DAG.getTargetGlobalAddress(G->getGlobal(), DL, MVT::i64);
  else if (auto *E = dyn_cast<ExternalSymbolSDNode>(Callee))
    Callee = DAG.getTargetExternalSymbol(E->getSymbol(), MVT::i64);
  else {
    // indirect: `$call` takes target - pc (PC-relative); the call's own address comes from the ICALLPC placeholder,
    // chained here (after CALLSEQ_START and every earlier call) so no other register `$call` can come between
    SDNode *PC = DAG.getMachineNode(APARA::ICALLPC, DL, MVT::i64, MVT::Other,
                                    DAG.getTargetConstant(NextICall++, DL, MVT::i64), Chain);
    Chain = SDValue(PC, 1);
    Callee = DAG.getNode(ISD::SUB, DL, MVT::i64, Callee, SDValue(PC, 0));
  }
  SDValue Glue;
  for (auto &R : RegArgs) {
    Chain = DAG.getCopyToReg(Chain, DL, R.first, R.second, Glue);
    Glue = Chain.getValue(1);
  }

  SmallVector<SDValue, 8> Ops = {Chain, Callee};
  for (auto &R : RegArgs)
    Ops.push_back(DAG.getRegister(R.first, MVT::i64));
  Ops.push_back(DAG.getRegisterMask(STI.getRegisterInfo()->getCallPreservedMask(MF, CLI.CallConv)));
  if (Glue.getNode())
    Ops.push_back(Glue);
  Chain = DAG.getNode(APARAISD::CALL, DL, DAG.getVTList(MVT::Other, MVT::Glue), Ops);
  Glue = Chain.getValue(1);
  Chain = DAG.getCALLSEQ_END(Chain, Bytes, 0, Glue, DL);
  Glue = Chain.getValue(1);

  SmallVector<CCValAssign, 2> RetLocs;
  CCState RetInfo(CLI.CallConv, CLI.IsVarArg, MF, RetLocs, *DAG.getContext());
  RetInfo.AnalyzeCallResult(CLI.Ins, RetCC_APARA);
  for (CCValAssign &VA : RetLocs) {
    SDValue V = DAG.getCopyFromReg(Chain, DL, VA.getLocReg(), MVT::i64, Glue);
    Chain = V.getValue(1);
    Glue = V.getValue(2);
    if (VA.getValVT() != MVT::i64)
      V = DAG.getNode(ISD::TRUNCATE, DL, VA.getValVT(), V);
    InVals.push_back(V);
  }
  return Chain;
}

bool APARATargetLowering::CanLowerReturn(CallingConv::ID CC, MachineFunction &MF, bool IsVarArg,
                                         const SmallVectorImpl<ISD::OutputArg> &Outs, LLVMContext &Ctx) const {
  SmallVector<CCValAssign, 2> Locs;
  CCState Info(CC, IsVarArg, MF, Locs, Ctx);
  return Info.CheckReturn(Outs, RetCC_APARA);
}

SDValue APARATargetLowering::LowerReturn(SDValue Chain, CallingConv::ID CC, bool IsVarArg,
                                         const SmallVectorImpl<ISD::OutputArg> &Outs,
                                         const SmallVectorImpl<SDValue> &OutVals, const SDLoc &DL,
                                         SelectionDAG &DAG) const {
  MachineFunction &MF = DAG.getMachineFunction();
  SmallVector<CCValAssign, 2> Locs;
  CCState Info(CC, IsVarArg, MF, Locs, *DAG.getContext());
  Info.AnalyzeReturn(Outs, RetCC_APARA);
  SDValue Glue;
  SmallVector<SDValue, 4> Ops = {Chain};
  for (unsigned I = 0; I < Locs.size(); ++I) {
    SDValue V = OutVals[I];
    if (Locs[I].getLocInfo() == CCValAssign::SExt)
      V = DAG.getNode(ISD::SIGN_EXTEND, DL, MVT::i64, V);
    else if (Locs[I].getLocInfo() == CCValAssign::ZExt)
      V = DAG.getNode(ISD::ZERO_EXTEND, DL, MVT::i64, V);
    else if (Locs[I].getLocInfo() == CCValAssign::AExt)
      V = DAG.getNode(ISD::ANY_EXTEND, DL, MVT::i64, V);
    Chain = DAG.getCopyToReg(Chain, DL, Locs[I].getLocReg(), V, Glue);
    Glue = Chain.getValue(1);
    Ops.push_back(DAG.getRegister(Locs[I].getLocReg(), MVT::i64));
  }
  Ops[0] = Chain;
  if (Glue.getNode())
    Ops.push_back(Glue);
  return DAG.getNode(APARAISD::RET, DL, MVT::Other, Ops);
}


// va_start: the va_list (a pointer) gets the address of the first variadic slot.
SDValue APARATargetLowering::lowerVASTART(SDValue Op, SelectionDAG &DAG) const {
  SDLoc DL(Op);
  if (!HasVarArgsFI) {
    aparaRefuse(DAG.getMachineFunction().getFunction(), "APARA: va_start outside a variadic function");
    return Op.getOperand(0);
  }
  const Value *SV = cast<SrcValueSDNode>(Op.getOperand(2))->getValue();
  return DAG.getStore(Op.getOperand(0), DL, DAG.getFrameIndex(VarArgsFI, MVT::i64), Op.getOperand(1),
                      MachinePointerInfo(SV));
}

// va_arg: every variadic argument is one 8-byte slot holding the value widened to 64 bits (CC_APARA_VarArg);
// read the slot, advance the pointer by 8, narrow to the requested type.
SDValue APARATargetLowering::lowerVAARG(SDValue Op, SelectionDAG &DAG) const {
  SDLoc DL(Op);
  EVT VT = Op.getValueType();
  if (VT != MVT::i64) {
    aparaRefuse(DAG.getMachineFunction().getFunction(), "APARA: va_arg of a non-integer type");
    return DAG.getMergeValues({DAG.getUNDEF(VT), Op.getOperand(0)}, DL);
  }
  SDValue Chain = Op.getOperand(0), List = Op.getOperand(1);
  const Value *SV = cast<SrcValueSDNode>(Op.getOperand(2))->getValue();
  SDValue AP = DAG.getLoad(MVT::i64, DL, Chain, List, MachinePointerInfo(SV));
  SDValue Next = DAG.getNode(ISD::ADD, DL, MVT::i64, AP, DAG.getConstant(8, DL, MVT::i64));
  Chain = DAG.getStore(AP.getValue(1), DL, Next, List, MachinePointerInfo(SV));
  SDValue V = DAG.getLoad(MVT::i64, DL, Chain, AP, MachinePointerInfo());
  return DAG.getMergeValues({V, V.getValue(1)}, DL);
}

bool APARATargetLowering::shouldSinkOperands(Instruction *I, SmallVectorImpl<Use *> &Ops) const {
  if (sinkDotExtends(I, Ops))                      // ML $dot (ipb-ml-dot): the extends of reduce.add(mul(ext, ext))
    return true;
  auto *VT = dyn_cast<FixedVectorType>(I->getType());
  if (!VT || VT->getPrimitiveSizeInBits() != 64)
    return false;
  unsigned Opc = I->getOpcode();
  if (Opc != Instruction::Add && Opc != Instruction::Sub && Opc != Instruction::Mul)
    return false;
  for (unsigned K = (Opc == Instruction::Sub ? 1 : 0); K < 2; ++K) {
    auto *Shuf = dyn_cast<ShuffleVectorInst>(I->getOperand(K));
    if (!Shuf || !Shuf->isZeroEltSplat())
      continue;
    auto *Ins = dyn_cast<InsertElementInst>(Shuf->getOperand(0));
    if (!Ins)
      continue;
    Ops.push_back(&Shuf->getOperandUse(0));        // the insertelement, then the shuffle
    Ops.push_back(&I->getOperandUse(K));
    return true;
  }
  return false;
}
