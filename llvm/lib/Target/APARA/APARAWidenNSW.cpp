//===-- APARAWidenNSW.cpp - 32-bit signed arithmetic computed in 64 bits ---===//
// IPB Target 1a.2 (2026-11-21; owner decision 2026-11-21: casts after nsw arithmetic may be removed).
// APARA registers are 64-bit; C `int` is 32-bit. The type legalizer promotes i32 add/sub/mul to i64 and DROPS the
// nsw flag, so every user that needs the extended value (a compare, an address, a sext) gets a `$cast ($i32)` after
// the operation. This pass works on the IR, where nsw is still known: for a value v of a web, W(v) is an i64
// computation equal to sext(v) on every execution where the IR has no poison (signed overflow of an nsw op is
// poison; INT_MIN / -1 is UB):
//   add/sub/mul nsw a, b -> op nsw i64 W(a), W(b)      sdiv / srem a, b -> sdiv / srem i64 W(a), W(b)
//   and/or/xor a, b      -> op i64 W(a), W(b)          select c, a, b   -> select c, W(a), W(b)
//   phi(a, b, ...)       -> phi(W(a), W(b), ...)       constant         -> its sign extension
//   any other i32 value is a leaf: W = sext (free after a $ld ($i32)).
// v4 (2026-11-21, from the Target-1a design review ipb/llvm/fable_1a/DESIGN_1A.md, after 7 unseen programs rose
// under v3) -- each rule a fact proven on the IR, every weight LLVM's BlockFrequencyInfo or the machine model:
//  M1 one decision per connected web (union of node operands); the saving counts exactly the uses the pass rewrites
//     (sext, signed / equality compares, GEP indices of web nodes), and ALL of them are rewritten -- no consumer that
//     needs the extension is left on trunc(W) (v3 credited uses it then refused, and the DAG re-cast them).
//  M2 an induction variable (loop-header phi with an add-recurrence SCEV of its loop) is a leaf: IndVarSimplify and
//     LSR own IVs; widening them cost LSR's count-down exits and multiplied IVs (v3: pr45034 15 IVs, +11 % instr).
//  M3 compares: var / var -> (a - b) pred 0 with the ORIGINAL predicate; constant C != 0 -> (x - C) pred 0
//     (add nsw W, -C); C == 0 keeps v3's form (`0 - x` vs 0; the native form cost a coalescer copy). |W|, |C| < 2^31,
//     so the 64-bit subtraction cannot overflow.
//  M4 a constant leaf costs the extra materialisation of its 64-bit sign extension over its 32-bit value (16-bit
//     `$set` fields ORed as a tree: APARADAGToDAGISel::materialize), at the frequency of its user.
//  M5 no saving where the DAG never extended (an `and` with a constant whose sign bit is clear); an i32 load is a
//     free leaf only if none of its other users needs the zero-extended value (zext, unsigned compare, udiv / urem,
//     lshr) -- those would then pay a cast.
//  M5b a load leaf also pays one cast per equality test it reaches (directly or through and / or / xor), unless a
//     signed user already makes it a sign-extending load: the type legalizer zero-extends equality operands.
// Runs first in the code generator's IR passes (before LoopStrengthReduce). Opt-in -apara-widen-nsw.
// Reference: RISC-V sign-extension elimination (RISCVOptWInstrs, LLVM); Kawahito et al., "Effective sign extension
// elimination", PLDI 2002; LLVM IndVarSimplify WidenIV (IVs only).
#include "APARA.h"
#include "llvm/ADT/DenseMap.h"
#include "llvm/ADT/EquivalenceClasses.h"
#include "llvm/ADT/SmallPtrSet.h"
#include "llvm/Analysis/BlockFrequencyInfo.h"
#include "llvm/Analysis/LoopInfo.h"
#include "llvm/Analysis/ScalarEvolution.h"
#include "llvm/Analysis/ScalarEvolutionExpressions.h"
#include "llvm/Analysis/ValueTracking.h"
#include "llvm/IR/Constants.h"
#include "llvm/IR/Function.h"
#include "llvm/IR/IRBuilder.h"
#include "llvm/IR/InstIterator.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/Operator.h"
#include "llvm/IR/PatternMatch.h"
#include "llvm/Pass.h"
#include "llvm/Support/CommandLine.h"
#include "llvm/Support/raw_ostream.h"
using namespace llvm;
using namespace llvm::PatternMatch;

static cl::opt<bool> WidenTrace("apara-widen-nsw-trace", cl::init(false), cl::desc("print each widen-nsw decision"));
// v4 rules, each switchable for one-at-a-time measurement (default on with -apara-widen-nsw)
static cl::opt<bool> RuleM2("apara-widen-m2", cl::init(true), cl::desc("widen-nsw v4 M2: induction variables are leaves"));
static cl::opt<bool> RuleM3("apara-widen-m3", cl::init(true), cl::desc("widen-nsw v4 M3: compare forms (orig. predicate vs 0)"));
static cl::opt<bool> RuleM4("apara-widen-m4", cl::init(true), cl::desc("widen-nsw v4 M4: constant materialisation cost"));
static cl::opt<bool> RuleM5("apara-widen-m5", cl::init(true), cl::desc("widen-nsw v4 M5: known-extended uses, load leaf cost"));
static cl::opt<bool> RuleV4b("apara-widen-v4b", cl::init(false),
                             cl::desc("widen-nsw v4b: credit the operand casts of member sdiv / srem"));
static cl::opt<bool> RuleM5c("apara-widen-m5c", cl::init(true),
                             cl::desc("widen-nsw v4 M5c: no saving for a value whose bit 31 is known zero"));
static cl::opt<bool> RuleV4c("apara-widen-v4c", cl::init(true),
                            cl::desc("widen-nsw v4c: widen a division whose operand casts are the web's saving"));
static cl::opt<bool> RuleM6("apara-widen-m6", cl::init(true),
                            cl::desc("widen-nsw v4 M6: saving of at least one instruction per call"));
static cl::opt<bool> RuleM5b("apara-widen-m5b", cl::init(true),
                             cl::desc("widen-nsw v4 M5b: a load leaf pays for the equality tests it reaches"));

namespace {
// instructions to build a 64-bit constant: imm10 -> 1; else one `$set` per non-zero 16-bit field + ORs
static unsigned constCost(int64_t V) {
  if (V >= -512 && V <= 511)
    return 1;
  unsigned F = 0;
  for (unsigned K = 0; K < 4; ++K)
    F += ((uint64_t)V >> (16 * K)) & 0xffff ? 1 : 0;
  return F ? 2 * F - 1 : 1;
}

struct APARAWidenNSW : public FunctionPass {
  static char ID;
  APARAWidenNSW() : FunctionPass(ID) {}
  StringRef getPassName() const override { return "APARA 32-bit signed arithmetic in 64 bits"; }
  void getAnalysisUsage(AnalysisUsage &AU) const override {
    AU.addRequired<BlockFrequencyInfoWrapperPass>();
    AU.addRequired<LoopInfoWrapperPass>();
    AU.addRequired<ScalarEvolutionWrapperPass>();
    AU.setPreservesCFG();
  }
  BlockFrequencyInfo *BFI = nullptr;
  LoopInfo *LI = nullptr;
  ScalarEvolution *SE = nullptr;
  Function *CurF = nullptr;
  Type *I32 = nullptr, *I64 = nullptr;
  DenseMap<Value *, Value *> W;
  SmallVector<Instruction *, 32> Widened;
  uint64_t freq(const BasicBlock *B) const { return BFI->getBlockFreq(B).getFrequency(); }

  bool isIV(const PHINode *P) const {
    if (!RuleM2)
      return false;
    Loop *L = LI->getLoopFor(P->getParent());
    if (!L || L->getHeader() != P->getParent() || !SE->isSCEVable(P->getType()))
      return false;
    auto *AR = dyn_cast<SCEVAddRecExpr>(SE->getSCEV(const_cast<PHINode *>(P)));
    return AR && AR->getLoop() == L;
  }
  bool isNode(Value *V) const {
    auto *I = dyn_cast<Instruction>(V);
    if (!I || !I->getType()->isIntegerTy(32))
      return false;
    if (auto *BO = dyn_cast<BinaryOperator>(I)) {
      switch (BO->getOpcode()) {
      case Instruction::Add: case Instruction::Sub: case Instruction::Mul:
        return BO->hasNoSignedWrap();
      case Instruction::SDiv: case Instruction::SRem:
      case Instruction::And: case Instruction::Or: case Instruction::Xor:
        return true;
      default:
        return false;
      }
    }
    if (auto *P = dyn_cast<PHINode>(I))
      return !isIV(P);
    return isa<SelectInst>(I);
  }
  // the consumers the pass rewrites (and the only uses it credits, M1)
  bool isConsumerUse(const Use &U) const {
    auto *I = dyn_cast<Instruction>(U.getUser());
    if (!I)
      return false;
    if (auto *S = dyn_cast<SExtInst>(I))
      return S->getType()->isIntegerTy(64);
    if (auto *C = dyn_cast<ICmpInst>(I))
      return !C->isUnsigned();
    if (auto *G = dyn_cast<GetElementPtrInst>(I))
      return U.getOperandNo() > 0;
    return false;
  }
  // M5a: the DAG never extended this node's value (its promoted high bits are already known)
  bool knownExtended(Value *V) const {
    if (!RuleM5)
      return false;
    const APInt *C;
    if (match(V, m_And(m_Value(), m_APInt(C))) && !C->isNegative())
      return true;
    // M5c: bit 31 provably zero (masks, small constants, narrow zero-extended values): the DAG's known bits prove the
    // promoted value extended and never casts it (2026-11-21 rnd_1121169: srem by `(x & 63) + 1` credited, +1 instr)
    return RuleM5c && computeKnownBits(V, CurF->getParent()->getDataLayout()).isNonNegative();
  }
  bool zextUser(const User *U) const {
    if (isa<ZExtInst>(U) || isa<UIToFPInst>(U))
      return true;
    if (auto *C = dyn_cast<ICmpInst>(U))
      return C->isUnsigned();
    if (auto *BO = dyn_cast<BinaryOperator>(U))
      return BO->getOpcode() == Instruction::UDiv || BO->getOpcode() == Instruction::URem ||
             BO->getOpcode() == Instruction::LShr;
    return false;
  }
  // frequency of the equality compares V reaches directly or through i32 and / or / xor: the type legalizer promotes
  // their operands with zero extension (PromoteSetCCOperands) -- free on a zero-extending load, one cast once the
  // load sign-extends (M5b). A compare against a web node is skipped: the web may rewrite it to 64 bits.
  uint64_t eqSinks(const Value *V, unsigned Depth) const {
    if (!RuleM5b || Depth > 3)
      return 0;
    uint64_t C = 0;
    for (const User *U : V->users()) {
      if (auto *Cm = dyn_cast<ICmpInst>(U)) {
        Value *Other = Cm->getOperand(0) == V ? Cm->getOperand(1) : Cm->getOperand(0);
        if (Cm->isEquality() && !isNode(Other))
          C += freq(Cm->getParent());
      } else if (auto *BO = dyn_cast<BinaryOperator>(U)) {
        if (!W.count(BO) && (BO->getOpcode() == Instruction::And || BO->getOpcode() == Instruction::Or ||
                             BO->getOpcode() == Instruction::Xor))
          C += eqSinks(BO, Depth + 1);
      }
    }
    return C;
  }
  // casts the widened web adds at a leaf, frequency-weighted
  uint64_t leafCost(Value *V, Instruction *Usr) const {
    if (W.count(V) || isa<UndefValue>(V))
      return 0;
    if (auto *C = dyn_cast<ConstantInt>(V)) {
      if (!RuleM4)
        return 0;
      int64_t S = C->getSExtValue();
      int64_t Z = (int64_t)(C->getZExtValue() & 0xffffffffu);
      unsigned D = constCost(S) > constCost(Z) ? constCost(S) - constCost(Z) : 0;
      return D * freq(Usr->getParent());
    }
    if (isa<Argument>(V) || isa<Constant>(V))
      return freq(&CurF->getEntryBlock());
    auto *I = cast<Instruction>(V);
    if (auto *L = dyn_cast<LoadInst>(I)) {
      if (!RuleM5)
        return 0;
      uint64_t C = 0;
      bool SignedToday = false;                    // a signed user already makes it a sign-extending load
      for (const User *U : L->users()) {
        if (zextUser(U))
          C += freq(cast<Instruction>(U)->getParent());
        if (auto *S = dyn_cast<SExtInst>(U))
          SignedToday |= S->getType()->isIntegerTy(64);
        if (auto *Cm = dyn_cast<ICmpInst>(U))
          SignedToday |= Cm->isSigned();
      }
      // M5b (2026-11-21 g855 op_137: `g || h` of shared loads, +19 % instructions)
      if (!SignedToday)
        C += eqSinks(L, 0);
      return C;
    }
    return freq(I->getParent());
  }

  Value *widen(Value *V) {
    if (Value *X = W.lookup(V))
      return X;
    if (auto *C = dyn_cast<ConstantInt>(V))
      return ConstantInt::get(I64, C->getSExtValue());
    if (isa<UndefValue>(V) || isa<PoisonValue>(V))
      return PoisonValue::get(I64);
    if (isa<Constant>(V)) {
      BasicBlock &E = CurF->getEntryBlock();
      IRBuilder<> B(&E, E.getFirstInsertionPt());
      Value *S = B.CreateSExt(V, I64, "c.w");
      W[V] = S;
      return S;
    }
    auto *I = dyn_cast<Instruction>(V);
    if (!isNode(V)) {
      IRBuilder<> B(V->getContext());
      if (I) {
        if (isa<PHINode>(I))
          B.SetInsertPoint(I->getParent(), I->getParent()->getFirstInsertionPt());
        else
          B.SetInsertPoint(I->getNextNode());
      } else {
        auto *A = dyn_cast<Argument>(V);
        if (!A)
          return nullptr;
        BasicBlock &E = A->getParent()->getEntryBlock();
        B.SetInsertPoint(&E, E.getFirstInsertionPt());
      }
      Value *S = B.CreateSExt(V, I64, V->getName() + ".w");
      W[V] = S;
      return S;
    }
    if (auto *P = dyn_cast<PHINode>(I)) {
      IRBuilder<> B(P);
      PHINode *NP = B.CreatePHI(I64, P->getNumIncomingValues(), P->getName() + ".w");
      W[V] = NP;
      for (unsigned K = 0; K < P->getNumIncomingValues(); ++K) {
        Value *In = widen(P->getIncomingValue(K));
        if (!In)
          return nullptr;
        NP->addIncoming(In, P->getIncomingBlock(K));
      }
      Widened.push_back(P);
      return NP;
    }
    if (auto *S = dyn_cast<SelectInst>(I)) {
      Value *A = widen(S->getTrueValue()), *Bv = widen(S->getFalseValue());
      if (!A || !Bv)
        return nullptr;
      if (Value *X = W.lookup(V))
        return X;
      IRBuilder<> B(S->getNextNode());
      Value *R = B.CreateSelect(S->getCondition(), A, Bv, S->getName() + ".w");
      W[V] = R;
      Widened.push_back(S);
      return R;
    }
    auto *BO = cast<BinaryOperator>(I);
    Value *A = widen(BO->getOperand(0)), *Bv = widen(BO->getOperand(1));
    if (!A || !Bv)
      return nullptr;
    if (Value *X = W.lookup(V))
      return X;
    IRBuilder<> B(BO->getNextNode());
    Value *R = B.CreateBinOp(BO->getOpcode(), A, Bv, BO->getName() + ".w");
    if (auto *RI = dyn_cast<BinaryOperator>(R))
      if (isa<OverflowingBinaryOperator>(RI))
        RI->setHasNoSignedWrap(BO->hasNoSignedWrap());
    W[V] = R;
    Widened.push_back(BO);
    return R;
  }

  // M3: rewrite a signed / equality compare of widened values
  void rewriteCompare(ICmpInst *C) {
    Value *A0 = C->getOperand(0), *B0 = C->getOperand(1);
    Value *A = widen(A0), *B = widen(B0);
    if (!A || !B)
      return;
    if (C->isEquality()) {
      C->setOperand(0, A);
      C->setOperand(1, B);
      return;
    }
    IRBuilder<> Bld(C);
    ICmpInst::Predicate P = C->getPredicate();
    Value *D;
    ICmpInst::Predicate NP;
    auto *KB = dyn_cast<ConstantInt>(B0), *KA = dyn_cast<ConstantInt>(A0);
    if (RuleM3 && KB && !KB->isZero()) {               // x pred C  ->  (x - C) pred 0
      D = Bld.CreateNSWAdd(A, ConstantInt::get(I64, -KB->getSExtValue()), C->getName() + ".d");
      NP = P;
    } else if (RuleM3 && KA && !KA->isZero()) {        // C pred x  ->  (x - C) swapped-pred 0
      D = Bld.CreateNSWAdd(B, ConstantInt::get(I64, -KA->getSExtValue()), C->getName() + ".d");
      NP = ICmpInst::getSwappedPredicate(P);
    } else if (RuleM3 && !(KA && KA->isZero()) && !(KB && KB->isZero())) {   // var / var: (a - b) pred 0
      D = Bld.CreateNSWSub(A, B, C->getName() + ".d");
      NP = P;
    } else {                                           // v3 form (also every compare with 0)
      bool Swap = P == ICmpInst::ICMP_SGT || P == ICmpInst::ICMP_SLE;
      NP = (P == ICmpInst::ICMP_SLT || P == ICmpInst::ICMP_SGT) ? ICmpInst::ICMP_SLT : ICmpInst::ICMP_SGE;
      D = Bld.CreateNSWSub(Swap ? B : A, Swap ? A : B, C->getName() + ".d");
    }
    Value *N = Bld.CreateICmp(NP, D, ConstantInt::get(I64, 0), C->getName());
    C->replaceAllUsesWith(N);
    C->eraseFromParent();
  }

  bool runOnFunction(Function &F) override {
    CurF = &F;
    I32 = Type::getInt32Ty(F.getContext());
    I64 = Type::getInt64Ty(F.getContext());
    BFI = &getAnalysis<BlockFrequencyInfoWrapperPass>().getBFI();
    LI = &getAnalysis<LoopInfoWrapperPass>().getLoopInfo();
    SE = &getAnalysis<ScalarEvolutionWrapperPass>().getSE();
    W.clear();
    Widened.clear();
    // M1: webs = connected components of nodes (node -> node operand edges)
    SmallVector<Instruction *, 64> Nodes;
    for (Instruction &I : instructions(F))
      if (isNode(&I))
        Nodes.push_back(&I);
    if (Nodes.empty())
      return false;
    EquivalenceClasses<Instruction *> Webs;
    for (Instruction *N : Nodes) {
      Webs.insert(N);
      for (Value *Op : N->operands())
        if (isNode(Op))
          Webs.unionSets(N, cast<Instruction>(Op));
    }
    // a compare of two nodes rewrites both: their webs are decided together (no half-widened web)
    for (Instruction &I : instructions(F))
      if (auto *C = dyn_cast<ICmpInst>(&I))
        if (!C->isUnsigned() && isNode(C->getOperand(0)) && isNode(C->getOperand(1)))
          Webs.unionSets(cast<Instruction>(C->getOperand(0)), cast<Instruction>(C->getOperand(1)));
    bool Changed = false;
    for (auto It = Webs.begin(); It != Webs.end(); ++It) {
      if (!It->isLeader())
        continue;
      SmallVector<Instruction *, 16> Members(Webs.member_begin(It), Webs.member_end());
      SmallPtrSet<Instruction *, 16> InWeb(Members.begin(), Members.end());
      // consumers and the saving: every consumer use of a member (M1), unless the DAG never extended it (M5a)
      uint64_t Saved = 0, Added = 0;
      SmallVector<Instruction *, 16> Cons;
      SmallPtrSet<Instruction *, 16> ConsSet;
      for (Instruction *M : Members)
        for (const Use &U : M->uses())
          if (isConsumerUse(U)) {
            auto *UI = cast<Instruction>(U.getUser());
            if (!knownExtended(M))
              Saved += freq(UI->getParent());
            if (ConsSet.insert(UI).second)
              Cons.push_back(UI);
          }
      // v4b: a 32-bit sdiv / srem is promoted with both operands sign-extended (sext_inreg); a member operand of a
      // member division arrives already extended once the web is 64-bit, so those casts are saved too (they are
      // rewritten: the division itself is widened). Dev: adpcm_enc division webs kept at saved 18 < added 20.
      SmallVector<Instruction *, 4> Divs;
      SmallPtrSet<Instruction *, 4> DivSet;
      if (RuleV4b)
        for (Instruction *M : Members)
          if (auto *BO = dyn_cast<BinaryOperator>(M))
            if (BO->getOpcode() == Instruction::SDiv || BO->getOpcode() == Instruction::SRem)
              for (Value *Op : BO->operands())
                if (auto *OI = dyn_cast<Instruction>(Op))
                  if (InWeb.count(OI) && !knownExtended(OI)) {
                    Saved += freq(BO->getParent());
                    if (DivSet.insert(BO).second)
                      Divs.push_back(BO);
                  }
      // v4c: a web whose only saving is a division's operand casts has no consumer to rewrite; the division itself
      // is then widened (2026-11-22: `seed = (seed * 133 + 81) % 8095` was skipped before its credit counted)
      if (Cons.empty() && (!RuleV4c || Divs.empty()))
        continue;
      // leaves: operands of members that are not members; and the other operand of a consumer compare
      SmallPtrSet<Value *, 16> LeafSeen;
      auto AddLeaf = [&](Value *V, Instruction *User) {
        if (auto *VI = dyn_cast<Instruction>(V))
          if (InWeb.count(VI))
            return;
        if (LeafSeen.insert(V).second)
          Added += leafCost(V, User);
      };
      for (Instruction *M : Members)
        for (Value *Op : M->operands())
          if (Op->getType()->isIntegerTy(32))
            AddLeaf(Op, M);
      for (Instruction *C : Cons)
        if (auto *IC = dyn_cast<ICmpInst>(C))
          for (Value *Op : IC->operands())
            AddLeaf(Op, IC);
      // M6: the expected saving must reach one instruction per call of the function: a smaller margin is below the
      // accuracy of the static block frequencies (2026-11-21 rnd_1120006: switch-case estimate, saved/added = 1.0000007,
      // +23 instructions when run)
      uint64_t Margin = RuleM6 ? freq(&F.getEntryBlock()) : 1;
      bool Do = Saved >= Added + Margin;
      if (WidenTrace)
        errs() << "widen-nsw v4 " << F.getName() << " web of " << Members.size() << " (" << *Members.front()
               << ") consumers " << Cons.size() << " saved " << Saved << " added " << Added
               << (Do ? "  -> widen\n" : "  -> keep\n");
      if (!Do)
        continue;
      for (Instruction *C : Cons) {
        if (auto *S = dyn_cast<SExtInst>(C)) {
          if (Value *X = widen(S->getOperand(0))) {
            S->replaceAllUsesWith(X);
            S->eraseFromParent();
          }
        } else if (auto *IC = dyn_cast<ICmpInst>(C)) {
          rewriteCompare(IC);
        } else if (auto *G = dyn_cast<GetElementPtrInst>(C)) {
          for (Use &U : G->indices())
            if (U->getType()->isIntegerTy(32))
              if (auto *UI = dyn_cast<Instruction>(U.get()))
                if (InWeb.count(UI))
                  if (Value *X = widen(UI))
                    U.set(X);
        }
      }
      if (RuleV4c)
        for (Instruction *D : Divs)
          widen(D);                                // its i32 uses read trunc W(D) below
      Changed = true;
    }
    // remaining i32 uses of every widened original read trunc W(v); the originals die
    for (Instruction *O : Widened) {
      if (O->use_empty())
        continue;
      Value *X = W.lookup(O);
      Instruction *At = isa<PHINode>(X) ? &*cast<PHINode>(X)->getParent()->getFirstInsertionPt()
                                        : cast<Instruction>(X)->getNextNode();
      IRBuilder<> B(At);
      Value *T = B.CreateTrunc(X, I32, O->getName() + ".t");
      O->replaceUsesWithIf(T, [&](Use &U) { return U.getUser() != T; });
    }
    for (Instruction *O : llvm::reverse(Widened))
      if (O->use_empty())
        O->eraseFromParent();
    return Changed;
  }
};
} // namespace
char APARAWidenNSW::ID = 0;
FunctionPass *llvm::createAPARAWidenNSW() { return new APARAWidenNSW(); }
