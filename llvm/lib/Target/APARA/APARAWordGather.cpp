//===-- APARAWordGather.cpp - byte gathers -> aligned word loads (HIL 3b) ---===//
//
// HIL step 3b (2026-11-29, opt-in -apara-word-gather). After the middle end (full unrolling done), a value built as
//   W = OR of (zext(load i8 [P + d]) << (56 - 8 d)),  d in 0..7 distinct (big-endian word assembly, `x = x<<8 | b`)
// is the big-endian word of bytes P..P+7 with the absent bytes zero. LLVM's load combiners miss it on APARA
// (AggressiveInstCombine runs before full unroll and rejects the reassociated shl-of-or trees; the DAG combiner
// does not fire; misaligned starts have no form at all: see hil_hand_injection_ladder/macros_exp/RESULT.txt 3a).
// Here it becomes
//   r = P & 7 (known at compile time or not), q = P - r (8-aligned):
//   one word  : W = (load64 q << 8r) & mask            when r + maxd <= 7 for every possible r
//   two words : W = fshl(load64 q, load64 q2, 8r) & mask, q2 = q + (r + maxd >= 8 ? 8 : 0)
// Proof: the tree's fields are disjoint bytes (distinct shifts of 8-bit values), so W equals the bytes P+d at bit
// 56-8d; fshl puts byte P+d of the two loaded words at the same bit; mask clears the absent bytes (which the tree
// had as zero). Memory safety: P's underlying object is a global, aligned >= 8, alloc size a multiple of 8; every
// loaded word contains at least one byte the program itself loads (in bounds), so the whole word is in the object
// (q2 = q + 8 only when byte P+maxd lies in that second word). Ordering: all loads and the root are in one block
// with no instruction that may write memory between the first load and the root; the new loads are placed at the
// root. Only simple (non-volatile, non-atomic) loads; only big-endian data layouts.
//
//===----------------------------------------------------------------------===//
#include "APARA.h"
#include "llvm/ADT/SmallPtrSet.h"
#include "llvm/Analysis/ScalarEvolution.h"
#include "llvm/Analysis/ScalarEvolutionExpressions.h"
#include "llvm/Analysis/ValueTracking.h"
#include "llvm/IR/Function.h"
#include "llvm/IR/IRBuilder.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/Intrinsics.h"
#include "llvm/IR/PatternMatch.h"
#include "llvm/Pass.h"
#include "llvm/Support/CommandLine.h"
#include "llvm/Support/KnownBits.h"
#include "llvm/Support/raw_ostream.h"
#include "llvm/Transforms/Utils/Local.h"
#include "llvm/Analysis/LoopInfo.h"
#include "llvm/Transforms/Utils/ScalarEvolutionExpander.h"

using namespace llvm;
using namespace llvm::PatternMatch;

static cl::opt<bool> WGTrace("apara-word-gather-trace", cl::init(false),
                             cl::desc("APARA HIL 3b: print each byte gather turned into word loads"));
static cl::opt<unsigned> WGMinBytes("apara-word-gather-min", cl::init(4),
                                    cl::desc("APARA HIL 3b: fewest gathered bytes worth a rewrite"));

static cl::opt<bool> WGColumns("apara-word-gather-columns", cl::init(false),
                               cl::desc("APARA MACRO 3c: groups of column gathers (byte d at P + t + d*RS) -> row word "
                                        "loads + 8x8 byte transpose"));

namespace {
struct Leaf { LoadInst *L; unsigned Shift; unsigned WB = 1; };   // WB = element bytes (1 or 2)

struct APARAWordGather : public FunctionPass {
  static char ID;
  APARAWordGather() : FunctionPass(ID) {}
  StringRef getPassName() const override { return "APARA byte gather -> word loads"; }
  void getAnalysisUsage(AnalysisUsage &AU) const override {
    AU.addRequired<ScalarEvolutionWrapperPass>();
    AU.setPreservesCFG();
  }

  // V is an i64 term at extra left shift Sh: OR / SHL-by-constant / zext(load i8) / 0
  static bool collect(Value *V, unsigned Sh, SmallVectorImpl<Leaf> &Out, SmallPtrSetImpl<Instruction *> &Tree,
                      unsigned Depth) {
    if (Depth > 32 || Sh > 56)
      return false;
    if (auto *C = dyn_cast<ConstantInt>(V))
      return C->isZero();
    auto *I = dyn_cast<Instruction>(V);
    if (!I)
      return false;
    Value *A, *B;
    const APInt *K;
    if (match(I, m_Or(m_Value(A), m_Value(B)))) {
      Tree.insert(I);
      return collect(A, Sh, Out, Tree, Depth + 1) && collect(B, Sh, Out, Tree, Depth + 1);
    }
    if (match(I, m_Shl(m_Value(A), m_APInt(K)))) {
      if (K->uge(64))
        return false;
      Tree.insert(I);
      return collect(A, Sh + unsigned(K->getZExtValue()), Out, Tree, Depth + 1);
    }
    if (auto *Z = dyn_cast<ZExtInst>(I)) {
      auto *L = dyn_cast<LoadInst>(Z->getOperand(0));
      unsigned WB = L && L->isSimple() && (L->getType()->isIntegerTy(8) || L->getType()->isIntegerTy(16))
                        ? L->getType()->getIntegerBitWidth() / 8 : 0;
      if (!WB || Sh % 8 || Sh + 8 * WB > 64)
        return false;
      Tree.insert(I);
      Out.push_back({L, Sh, WB});
      return true;
    }
    return false;
  }

  bool runOnFunction(Function &F) override {
    const DataLayout &DL = F.getParent()->getDataLayout();
    if (!DL.isBigEndian() || skipFunction(F))
      return false;
    auto &SE = getAnalysis<ScalarEvolutionWrapperPass>().getSE();
    bool Changed = false;
    SmallPtrSet<Instruction *, 32> Done;
    SmallVector<std::pair<Instruction *, SmallVector<Leaf, 8>>, 16> Cands;
    for (BasicBlock &BB : F) {
      for (auto It = BB.rbegin(); It != BB.rend(); ++It) {
        Instruction &I = *It;
        if (Done.count(&I) || !I.getType()->isIntegerTy(64) || I.getOpcode() != Instruction::Or)
          continue;
        SmallVector<Leaf, 8> Lv;
        SmallPtrSet<Instruction *, 32> Tree;
        if (!collect(&I, 0, Lv, Tree, 0))
          continue;
        for (Instruction *T : Tree)
          Done.insert(T);                       // inner ORs of a tree are not roots of their own
        Cands.push_back({&I, std::move(Lv)});
      }
    }
    Shared.clear();
    std::reverse(Cands.begin(), Cands.end());   // program order inside each block: a shared r / q dominates later uses
    SmallVector<std::pair<Instruction *, SmallVector<Leaf, 8>>, 16> Rest;
    for (auto &[Root, Lv] : Cands)
      if (tryRewrite(Root, Lv, SE, DL)) {
        Changed = true;
        RecursivelyDeleteTriviallyDeadInstructions(Root);
      } else if (WGColumns) {
        Rest.push_back({Root, Lv});
      }
    if (WGColumns && columnGroups(Rest, SE, DL))
      Changed = true;
    return Changed;
  }


  // ---- 3c: column gathers. A gather whose byte at bit 56-8d is loaded from C + d*RS (RS a positive multiple of 8,
  // the same for all its bytes) is column t = C & 7 (known low bits) of the 8x8 byte block whose rows are the aligned
  // words W + d*RS, W = C - t. Up to 8 such gathers with the same block (same W SCEV, RS, block) become: one aligned
  // load per needed row, the 3-stage byte transpose (output word t = column t, big-endian), and each column masked to
  // its own rows. Proof: transpose = exact byte permutation (checked exhaustively on random blocks); a row word is
  // loaded only when some gather loads one of its bytes, inside an 8-aligned global of whole words, so it is in
  // bounds; writes between the loads may only target other identified objects (no calls).
  struct Col { Instruction *Root; SmallVector<Leaf, 8> Lv; unsigned T; int64_t RS; const SCEV *W; uint8_t Rows;
               LoadInst *Anchor; int64_t AnchorOff; GlobalVariable *G; };

  bool columnGroups(SmallVectorImpl<std::pair<Instruction *, SmallVector<Leaf, 8>>> &Rest, ScalarEvolution &SE,
                    const DataLayout &DL) {
    SmallVector<Col, 16> Cs;
    for (auto &[Root, Lv] : Rest) {
      if (Lv.size() < 2 || llvm::any_of(Lv, [](const Leaf &X) { return X.WB != 1; }))
        continue;                                            // 3c: byte columns only
      Col C{Root, Lv, 0, 0, nullptr, 0, nullptr, 0, nullptr};
      llvm::sort(C.Lv, [](const Leaf &A, const Leaf &B) { return A.Shift > B.Shift; });
      bool OK = true;
      const SCEV *A0 = SE.getSCEV(C.Lv[0].L->getPointerOperand());
      int64_t D0 = (56 - int64_t(C.Lv[0].Shift)) / 8;
      for (unsigned K = 1; K < C.Lv.size() && OK; ++K) {
        int64_t DK = (56 - int64_t(C.Lv[K].Shift)) / 8;
        auto *Df = dyn_cast<SCEVConstant>(SE.getMinusSCEV(SE.getSCEV(C.Lv[K].L->getPointerOperand()), A0));
        if (!Df || C.Lv[K].L->getParent() != Root->getParent()) { OK = false; break; }
        int64_t V = Df->getAPInt().getSExtValue();
        if (K == 1) { if (V % (DK - D0)) { OK = false; break; } C.RS = V / (DK - D0); }
        if (V != (DK - D0) * C.RS) OK = false;
      }
      if (!OK || C.RS <= 0 || C.RS % 8 || C.Lv[0].L->getParent() != Root->getParent())
        continue;
      Value *P0 = C.Lv[0].L->getPointerOperand();
      KnownBits KB = computeKnownBits(P0, DL);
      if (KB.getBitWidth() < 3 || (KB.Zero | KB.One).extractBitsAsZExtValue(3, 0) != 7)
        continue;                                            // column inside the word must be known
      C.T = unsigned(KB.One.extractBitsAsZExtValue(3, 0));
      C.G = dyn_cast<GlobalVariable>(getUnderlyingObject(P0));
      if (!C.G || C.G->getAlign().valueOrOne().value() < 8 ||
          DL.getTypeAllocSize(C.G->getValueType()).getFixedValue() % 8)
        continue;
      // block id: W = address of row 0 column 0 = A0 - D0*RS - T
      C.W = SE.getAddExpr(A0, SE.getConstant(A0->getType(), -(D0 * C.RS) - int64_t(C.T)));
      for (Leaf &X : C.Lv)
        C.Rows |= uint8_t(1u << ((56 - X.Shift) / 8));
      C.Anchor = C.Lv[0].L; C.AnchorOff = -(D0 * C.RS) - int64_t(C.T);  // W = anchor pointer + AnchorOff
      Cs.push_back(std::move(C));
    }
    bool Changed = false;
    SmallVector<bool, 16> Used(Cs.size(), false);
    for (unsigned I = 0; I < Cs.size(); ++I) {
      if (Used[I])
        continue;
      SmallVector<unsigned, 8> Grp{I};
      unsigned TSeen = 1u << Cs[I].T;
      for (unsigned J = I + 1; J < Cs.size(); ++J)
        if (!Used[J] && Cs[J].Root->getParent() == Cs[I].Root->getParent() && Cs[J].RS == Cs[I].RS &&
            Cs[J].W == Cs[I].W && !(TSeen & (1u << Cs[J].T))) {
          Grp.push_back(J); TSeen |= 1u << Cs[J].T;
        }
      if (Grp.size() < 4) {
        if (WGTrace)
          errs() << "apara-word-gather-columns refuse " << Cs[I].Root->getFunction()->getName() << ": group of "
                 << Grp.size() << " columns\n";
        continue;
      }
      // program order: earliest leaf, earliest root, latest root
      BasicBlock *BB = Cs[I].Root->getParent();
      Instruction *FirstLeaf = nullptr, *FirstRoot = nullptr, *LastRoot = nullptr;
      for (unsigned G : Grp) {
        Col &C = Cs[G];
        if (!FirstRoot || C.Root->comesBefore(FirstRoot)) FirstRoot = C.Root;
        if (!LastRoot || LastRoot->comesBefore(C.Root)) LastRoot = C.Root;
        for (Leaf &X : C.Lv)
          if (!FirstLeaf || X.L->comesBefore(FirstLeaf)) FirstLeaf = X.L;
      }
      GlobalVariable *GV = Cs[I].G;
      bool Safe = true;
      for (Instruction *X = FirstLeaf; X && X != LastRoot && Safe; X = X->getNextNode()) {
        if (!X->mayWriteToMemory())
          continue;
        auto *St = dyn_cast<StoreInst>(X);
        const Value *O = St ? getUnderlyingObject(St->getPointerOperand()) : nullptr;
        if (!St || !St->isSimple() || O == GV || !(isa<AllocaInst>(O) || isa<GlobalVariable>(O)))
          Safe = false;
      }
      (void)BB;
      if (!Safe) {
        if (WGTrace)
          errs() << "apara-word-gather-columns refuse " << Cs[I].Root->getFunction()->getName() << ": a write\n";
        continue;
      }
      // anchor = the earliest leaf's pointer (dominates FirstRoot); every row address is anchor + constant
      Col *AC = nullptr;
      for (unsigned G : Grp)
        for (Leaf &X : Cs[G].Lv)
          if (X.L == FirstLeaf) AC = &Cs[G];
      int64_t DF = 0;
      for (Leaf &X : AC->Lv)
        if (X.L == FirstLeaf) DF = (56 - int64_t(X.Shift)) / 8;
      int64_t WOff = -(DF * AC->RS) - int64_t(AC->T);        // W = FirstLeaf pointer + WOff
      uint8_t Rows = 0;
      for (unsigned G : Grp) Rows |= Cs[G].Rows;
      IRBuilder<> B(FirstRoot);
      Type *I64 = B.getInt64Ty(), *I8 = B.getInt8Ty();
      Value *Anc = FirstLeaf->getOperand(0);
      Value *R[8];
      for (int D = 0; D < 8; ++D)
        R[D] = (Rows >> D) & 1
                   ? (Value *)B.CreateAlignedLoad(I64, B.CreateGEP(I8, Anc, B.getInt64(WOff + D * AC->RS)), Align(8), "wc.row")
                   : (Value *)B.getInt64(0);
      const uint64_t Ms[3] = {0xFFFFFFFF00000000ull, 0xFFFF0000FFFF0000ull, 0xFF00FF00FF00FF00ull};
      const unsigned Ss[3] = {32, 16, 8};
      for (int St = 0; St < 3; ++St) {
        unsigned Step = Ss[St] / 8;
        for (unsigned D = 0; D < 8; ++D) {
          if ((D / Step) % 2) continue;
          Value *A = R[D], *Bv = R[D + Step];
          Value *M = B.getInt64(Ms[St]), *NM = B.getInt64(~Ms[St]);
          R[D] = B.CreateOr(B.CreateAnd(A, M), B.CreateAnd(B.CreateLShr(Bv, Ss[St]), NM));
          R[D + Step] = B.CreateOr(B.CreateAnd(B.CreateShl(A, Ss[St]), M), B.CreateAnd(Bv, NM));
        }
      }
      for (unsigned G : Grp) {
        Col &C = Cs[G];
        uint64_t Mask = 0;
        for (int D = 0; D < 8; ++D)
          if ((C.Rows >> D) & 1) Mask |= 0xFFull << (56 - 8 * D);
        Value *Out = Mask == ~0ull ? R[C.T] : B.CreateAnd(R[C.T], B.getInt64(Mask));
        C.Root->replaceAllUsesWith(Out);
        Used[G] = true;
      }
      if (WGTrace)
        errs() << "apara-word-gather-columns " << Cs[I].Root->getFunction()->getName() << ": " << Grp.size()
               << " columns, rows mask " << unsigned(Rows) << ", row stride " << Cs[I].RS << " from " << GV->getName()
               << "\n";
      for (unsigned G : Grp)
        RecursivelyDeleteTriviallyDeadInstructions(Cs[G].Root);
      Changed = true;
    }
    return Changed;
  }

  // r / q computed once per base: gathers whose starts differ by a multiple of 8 in one block share them
  struct Base { BasicBlock *BB; const SCEV *SP; Value *R, *Sh, *Q; };
  SmallVector<Base, 8> Shared;

  bool tryRewrite(Instruction *Root, SmallVectorImpl<Leaf> &Lv, ScalarEvolution &SE, const DataLayout &DL) {
    auto Why = [&](const char *W) {
      if (WGTrace)
        errs() << "apara-word-gather refuse " << Root->getFunction()->getName() << ": " << W << "\n";
      return false;
    };
    if (Lv.size() < WGMinBytes || Lv.size() > 8)
      return Why("byte count");
    // the most significant byte (shift 56) is the word start P
    LoadInst *L0 = nullptr;
    unsigned Seen = 0;
    for (Leaf &X : Lv) {
      unsigned Bits = ((1u << X.WB) - 1) << (X.Shift / 8);    // bytes this field covers
      if (Seen & Bits)
        return Why("two elements on one field");
      Seen |= Bits;
      if (X.Shift == 64 - 8 * X.WB)
        L0 = X.L;
    }
    if (!L0)
      return Why("no element at the top of the word");
    Value *P = L0->getPointerOperand();
    const SCEV *SP = SE.getSCEV(P);
    unsigned MaxD = 0;
    uint64_t Mask = 0;
    for (Leaf &X : Lv) {
      if (X.L->getParent() != Root->getParent() || X.L->getPointerAddressSpace() != L0->getPointerAddressSpace())
        return Why("loads in another block / address space");
      auto *C = dyn_cast<SCEVConstant>(SE.getMinusSCEV(SE.getSCEV(X.L->getPointerOperand()), SP));
      if (!C)
        return Why("byte address not P + constant");
      int64_t D = C->getAPInt().getSExtValue();
      if (D < 0 || D + X.WB > 8 || int64_t(64 - 8 * (D + X.WB)) != int64_t(X.Shift))
        return Why("byte order is not big-endian P..P+7");
      MaxD = std::max<unsigned>(MaxD, unsigned(D + X.WB - 1));     // last byte used
      Mask |= (X.WB == 1 ? 0xFFull : 0xFFFFull) << X.Shift;
    }
    auto *G = dyn_cast<GlobalVariable>(getUnderlyingObject(P));
    if (!G || G->getAlign().valueOrOne().value() < 8 || DL.getTypeAllocSize(G->getValueType()).getFixedValue() % 8)
      return Why("not an 8-aligned global of whole words");
    // no write between the first byte load and the root
    Instruction *First = Root;
    for (Leaf &X : Lv)
      if (X.L->comesBefore(First))
        First = X.L;
    for (Instruction *I = First; I != Root; I = I->getNextNode())
      if (I->mayWriteToMemory())
        return Why("a write between the loads");
    // r = P & 7: known low bits decide one word / two words
    KnownBits KB = computeKnownBits(P, DL);
    unsigned TZ = std::min(3u, KB.countMinTrailingZeros());
    bool RConst = KB.getBitWidth() >= 3 && (KB.Zero | KB.One).extractBitsAsZExtValue(3, 0) == 7;
    unsigned RVal = RConst ? unsigned(KB.One.extractBitsAsZExtValue(3, 0)) : 0;
    unsigned MaxR = RConst ? RVal : 8 - (1u << TZ);
    bool OneWord = MaxR + MaxD <= 7;
    if (!OneWord && Lv.size() < 4)
      return Why("two words for fewer than 4 bytes");

    IRBuilder<> B(Root);
    Type *I64 = B.getInt64Ty(), *I8 = B.getInt8Ty();
    Value *R = nullptr, *Sh = nullptr, *Q = nullptr;
    for (Base &Bs : Shared)
      if (Bs.BB == Root->getParent())
        if (auto *C = dyn_cast<SCEVConstant>(SE.getMinusSCEV(SP, Bs.SP)))
          if (C->getAPInt().getSExtValue() % 8 == 0) {
            R = Bs.R; Sh = Bs.Sh;
            Q = B.CreateGEP(I8, Bs.Q, B.getInt64(C->getAPInt().getSExtValue()));
            break;
          }
    if (!R) {
      R = RConst ? (Value *)B.getInt64(RVal) : B.CreateAnd(B.CreatePtrToInt(P, I64), 7);
      Q = RConst && RVal == 0 ? P : B.CreateGEP(I8, P, B.CreateNeg(R));
      Sh = B.CreateShl(R, 3);
      if (!RConst)
        Shared.push_back({Root->getParent(), SP, R, Sh, Q});
    }
    Value *W0 = B.CreateAlignedLoad(I64, Q, Align(8), "wg.w0");
    Value *W;
    if (OneWord) {
      W = RConst && RVal == 0 ? W0 : B.CreateShl(W0, Sh);
    } else {
      // second word = the word holding the last needed byte P + MaxD: q + ((r + MaxD) & ~7) (q itself when r + MaxD < 8)
      Value *Q2 = B.CreateGEP(I8, Q, B.CreateAnd(B.CreateAdd(R, B.getInt64(MaxD)), B.getInt64(~7ull)));
      Value *W1 = B.CreateAlignedLoad(I64, Q2, Align(8), "wg.w1");
      Function *Fsh = Intrinsic::getDeclaration(Root->getModule(), Intrinsic::fshl, {I64});
      W = B.CreateCall(Fsh, {W0, W1, Sh});
    }
    if (Mask != ~0ull)
      W = B.CreateAnd(W, B.getInt64(Mask));
    if (WGTrace)
      errs() << "apara-word-gather " << Root->getFunction()->getName() << ": " << Lv.size() << " bytes, "
             << (OneWord ? "one word" : "two words") << (RConst ? " (r known " + std::to_string(RVal) + ")" : " (r runtime)")
             << " from " << G->getName() << "\n";
    Root->replaceAllUsesWith(W);
    return true;                                // the old tree is dead; later DCE removes it
  }
};
} // namespace

char APARAWordGather::ID = 0;
FunctionPass *llvm::createAPARAWordGather() { return new APARAWordGather(); }

// ---------------------------------------------------------------------------------------------------------------
// 2026-12-06 (-apara-misaligned-vload, dev set m055 / m044 / m047; owner: fix the mechanism, not the programs):
// a ONE-WORD vector load (<8 x i8>, <4 x i16>, <2 x i32>) whose address is not proven 8-aligned is expanded by LLVM
// element by element (the vectoriser therefore prices it 3P - 2 = 10 for 2-byte alignment and refuses loops such as
// m055's channel mix, whose rows start at odd word offsets). Here it becomes the same two-aligned-words form as the
// byte gathers above:   r = P & 7, q = P - r, q2 = q + ((r + 7) & ~7)   (q2 = q when r = 0)
//                       W = fshl(load64 q, load64 q2, 8 r)              bitcast to the vector type
// Big-endian: lane 0 = the most significant bits = the lowest address, as an aligned vector load gives.
// Memory safety: APARA lays every global out at an 8-byte boundary and the next one at or after the end rounded up
// to 8 (APARAAsmPrinter: alignTo(GlobalsEnd, max(pref, 8))); the data image covers that last word. The vector load
// reads bytes P..P+7 of its global (in bounds, or the program has undefined behaviour), so q holds byte P and q2
// holds byte P+7: both words lie in the global's 8-byte slot. Only simple loads from a global with a definition in this
// module; the global's IR alignment is raised to 8 (what the layout gives anyway), so constant offsets give a known r.
// Order: the one load is replaced in place by two loads of the same memory; nothing is moved.
namespace {
struct APARAMisalignedVLoad : public FunctionPass {
  static char ID;
  APARAMisalignedVLoad() : FunctionPass(ID) {}
  StringRef getPassName() const override { return "APARA misaligned one-word vector loads -> two aligned words"; }
  void getAnalysisUsage(AnalysisUsage &AU) const override {
    AU.addRequired<ScalarEvolutionWrapperPass>();
    AU.addRequired<LoopInfoWrapperPass>();
  }
  bool runOnFunction(Function &F) override {
    const DataLayout &DL = F.getParent()->getDataLayout();
    auto &SE = getAnalysis<ScalarEvolutionWrapperPass>().getSE();
    auto &LI = getAnalysis<LoopInfoWrapperPass>().getLoopInfo();
    if (DL.isLittleEndian())
      return false;
    SmallVector<LoadInst *, 16> Work;
    for (BasicBlock &BB : F)
      for (Instruction &I : BB)
        if (auto *L = dyn_cast<LoadInst>(&I))
          if (L->isSimple() && L->getType()->isVectorTy() && L->getAlign().value() < 8 &&
              DL.getTypeStoreSizeInBits(L->getType()).getFixedValue() == 64)
            Work.push_back(L);
    bool Changed = false;
    for (LoadInst *L : Work) {
      Value *P = L->getPointerOperand();
      auto *G = dyn_cast<GlobalVariable>(getUnderlyingObject(P));
      if (!G || G->isDeclaration() || L->getPointerAddressSpace() != 0)
        continue;
      if (G->getAlign().valueOrOne().value() < 8)
        G->setAlignment(Align(8));                       // the APARA layout's real alignment
      KnownBits KB = computeKnownBits(P, DL);
      bool RConst = KB.getBitWidth() >= 3 && (KB.Zero | KB.One).extractBitsAsZExtValue(3, 0) == 7;
      unsigned RVal = RConst ? unsigned(KB.One.extractBitsAsZExtValue(3, 0)) : 0;
      IRBuilder<> B(L);
      Type *I64 = B.getInt64Ty(), *I8 = B.getInt8Ty();
      Value *W;
      if (RConst && RVal == 0) {
        W = B.CreateAlignedLoad(I64, P, Align(8), "mv.w");
      } else {
        // the offset r is loop-invariant when the address steps by a multiple of 8 in its loop ({S,+,8k}): then
        // r = S & 7 and the two offsets are computed ONCE in the preheader (dev m055: computing them per iteration
        // made the copy loops slower than element loads)
        Value *R = nullptr, *NegR = nullptr, *Off2 = nullptr, *Sh = nullptr;
        if (RConst) {
          R = B.getInt64(RVal);
        } else if (Loop *Lp = LI.getLoopFor(L->getParent())) {
          auto *AR = dyn_cast<SCEVAddRecExpr>(SE.getSCEV(P));
          auto *St = AR && AR->getLoop() == Lp && AR->isAffine() ? dyn_cast<SCEVConstant>(AR->getStepRecurrence(SE)) : nullptr;
          SCEVExpander Exp(SE, DL, "mv");
          if (St && St->getAPInt().getSExtValue() % 8 == 0 && Lp->getLoopPreheader() &&
              Exp.isSafeToExpand(AR->getStart())) {
            Instruction *PT = Lp->getLoopPreheader()->getTerminator();
            Value *S0 = Exp.expandCodeFor(AR->getStart(), P->getType(), PT);
            IRBuilder<> PB(PT);
            R = PB.CreateAnd(PB.CreatePtrToInt(S0, I64), 7);
            NegR = PB.CreateNeg(R);
            Off2 = PB.CreateAnd(PB.CreateAdd(R, PB.getInt64(7)), PB.getInt64(~7ull));
            Sh = PB.CreateShl(R, 3);
          }
        }
        if (!R)
          R = B.CreateAnd(B.CreatePtrToInt(P, I64), 7);
        if (!NegR) NegR = B.CreateNeg(R);
        if (!Off2) Off2 = B.CreateAnd(B.CreateAdd(R, B.getInt64(7)), B.getInt64(~7ull));
        if (!Sh) Sh = B.CreateShl(R, 3);
        Value *Q = B.CreateGEP(I8, P, NegR);
        Value *Q2 = B.CreateGEP(I8, Q, Off2);
        Value *W0 = B.CreateAlignedLoad(I64, Q, Align(8), "mv.w0");
        Value *W1 = B.CreateAlignedLoad(I64, Q2, Align(8), "mv.w1");
        Function *Fsh = Intrinsic::getDeclaration(F.getParent(), Intrinsic::fshl, {I64});
        W = B.CreateCall(Fsh, {W0, W1, Sh});
      }
      L->replaceAllUsesWith(B.CreateBitCast(W, L->getType()));
      L->eraseFromParent();
      Changed = true;
    }
    return Changed;
  }
};
} // namespace
char APARAMisalignedVLoad::ID = 0;
FunctionPass *llvm::createAPARAMisalignedVLoad() { return new APARAMisalignedVLoad(); }
