//===-- APARANonNegCmp.cpp - one-operation unsigned compares for APARA -----===//
// IPB phase (2026-11-21), opt-in -apara-nonneg-cmp. APARA branches test ONE register against 0, so a 64-bit
// compare a <cc> b becomes (a - b) <cc'> 0. Signed and unsigned 64-bit compares need an overflow-safe form (no flags,
// no 64-bit compare instruction): unsigned = the 4-operation borrow chain (APARAISelLowering.cpp compareToZero).
// The plain form is exact when both operands are non-negative (a - b cannot wrap): compareToZero uses it when the
// DAG proves the sign bits, but the DAG sees one block at a time -- loop counters (phis) and values from other blocks
// arrive with unknown bits. InstCombine also canonicalises signed compares of non-negative values to unsigned.
// This pass runs first in the code generator's IR passes (before LoopStrengthReduce, which drops no-wrap flags of
// the counter increments it rebuilds) and uses IR facts across blocks (ValueTracking:
// isKnownNonNegative with the dominator tree) or ScalarEvolution (value range of a loop counter or of an expression
// of counters, bounded by the trip count, e.g. 100 - i for i in [0, 98]): when BOTH
// operands of a 64-bit unsigned (or signed) relational compare are proven non-negative,
//   a <u b  ->  (sub nsw a, b) <s 0      a <=u b  ->  (sub nsw b, a) >=s 0   (and the swapped forms)
// The comparison against 0 is native (one operation + branch). Exactness: a, b in [0, 2^63) -> a - b in
// (-2^63, 2^63), no wrap, and its sign is the order of a and b, signed or unsigned alike.
// Literature: the same fact drives RISC-V sign-extension elimination / LLVM's "icmp signed -> unsigned when both
// non-negative" canonicalisation (InstCombine), applied here in the direction this ISA needs.
#include "APARA.h"
#include "llvm/Analysis/AssumptionCache.h"
#include "llvm/Analysis/LoopInfo.h"
#include "llvm/Analysis/ScalarEvolution.h"
#include "llvm/Analysis/ValueTracking.h"
#include "llvm/Analysis/SimplifyQuery.h"
#include "llvm/ADT/SmallPtrSet.h"
#include "llvm/IR/Dominators.h"
#include "llvm/IR/Function.h"
#include "llvm/IR/InstIterator.h"
#include "llvm/IR/IRBuilder.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/IntrinsicInst.h"
#include "llvm/IR/ConstantRange.h"
#include "llvm/Pass.h"
using namespace llvm;

namespace {
struct APARANonNegCmp : public FunctionPass {
  static char ID;
  bool NonNegCmp, RangeCmp;
  APARANonNegCmp(bool NN = true, bool RC = false) : FunctionPass(ID), NonNegCmp(NN), RangeCmp(RC) {}
  StringRef getPassName() const override { return "APARA non-negative compares"; }
  void getAnalysisUsage(AnalysisUsage &AU) const override {
    AU.addRequired<DominatorTreeWrapperPass>();
    AU.addRequired<AssumptionCacheTracker>();
    AU.addRequired<ScalarEvolutionWrapperPass>();
    AU.setPreservesCFG();
  }
  // Optimistic sign analysis over a web of phis (Wegman & Zadeck's optimistic assumption, as in SCCP): counters
  // that run through several phis (loop exits, lcssa, re-entered inner loops) defeat ValueTracking's depth-limited
  // walk and SCEV (no add recurrence). Assume every member of the web is non-negative; it is when each member is
  //   a phi whose incoming values are members or proven,  add nsw of members / proven values,
  //   sub nuw X, Y with X a member / proven (no unsigned wrap: 0 <= X - Y <= X)
  // and every leaf is proven (Proven). By induction over execution order every value a member takes is computed
  // from values already shown non-negative (or is poison, which the IR already excludes). The cap bounds compile
  // time only (a web larger than it is simply not converted).
  template <typename P> static bool webNonNeg(Value *Root, P Proven) {
    SmallPtrSet<Value *, 32> Web;
    SmallVector<Value *, 32> Work{Root};
    while (!Work.empty()) {
      Value *V = Work.pop_back_val();
      if (Web.contains(V))
        continue;
      if (auto *C = dyn_cast<ConstantInt>(V)) {
        if (C->isNegative())
          return false;
        continue;
      }
      if (Proven(V))
        continue;
      if (Web.size() >= 64)
        return false;
      Web.insert(V);
      if (auto *Ph = dyn_cast<PHINode>(V)) {
        for (Value *In : Ph->incoming_values())
          Work.push_back(In);
        continue;
      }
      auto *BO = dyn_cast<BinaryOperator>(V);
      if (BO && BO->getOpcode() == Instruction::Add && BO->hasNoSignedWrap()) {
        Work.push_back(BO->getOperand(0));
        Work.push_back(BO->getOperand(1));
        continue;
      }
      if (BO && BO->getOpcode() == Instruction::Sub && BO->hasNoUnsignedWrap()) {
        Work.push_back(BO->getOperand(0));
        continue;
      }
      return false;
    }
    return true;
  }
  // Range-proven SIGNED compares (2026-11-22, -apara-range-cmp): a <s b == (a - b) <s 0 whenever a - b cannot
  // overflow, i.e. both operands lie in [-2^62, 2^62) (at least 2 sign bits). Same optimistic web as above, over
  // the operations that keep a value inside the union of their inputs' ranges: phi, select (the two arms), smax /
  // smin; every leaf must be proven (ValueTracking sign bits across blocks, or the SCEV signed range).
  template <typename P> static bool webTwoSignBits(Value *Root, P Proven) {
    SmallPtrSet<Value *, 32> Web;
    SmallVector<Value *, 32> Work{Root};
    while (!Work.empty()) {
      Value *V = Work.pop_back_val();
      if (Web.contains(V))
        continue;
      if (auto *C = dyn_cast<ConstantInt>(V)) {
        if (C->getValue().getNumSignBits() < 2)
          return false;
        continue;
      }
      if (Proven(V))
        continue;
      if (Web.size() >= 64)
        return false;
      Web.insert(V);
      if (auto *Ph = dyn_cast<PHINode>(V)) {
        for (Value *In : Ph->incoming_values())
          Work.push_back(In);
        continue;
      }
      if (auto *Sel = dyn_cast<SelectInst>(V)) {
        Work.push_back(Sel->getTrueValue());
        Work.push_back(Sel->getFalseValue());
        continue;
      }
      if (auto *II = dyn_cast<IntrinsicInst>(V))
        if (II->getIntrinsicID() == Intrinsic::smax || II->getIntrinsicID() == Intrinsic::smin) {
          Work.push_back(II->getArgOperand(0));
          Work.push_back(II->getArgOperand(1));
          continue;
        }
      return false;
    }
    return true;
  }
  bool runOnFunction(Function &F) override {
    auto &DT = getAnalysis<DominatorTreeWrapperPass>().getDomTree();
    auto &AC = getAnalysis<AssumptionCacheTracker>().getAssumptionCache(F);
    auto &SE = getAnalysis<ScalarEvolutionWrapperPass>().getSE();
    const DataLayout &DL = F.getParent()->getDataLayout();
    SmallVector<ICmpInst *, 16> Work;
    for (Instruction &I : instructions(F))
      if (auto *C = dyn_cast<ICmpInst>(&I))
        if (C->isRelational() && C->getOperand(0)->getType()->isIntegerTy(64))
          Work.push_back(C);
    bool Changed = false;
    auto TwoSignBits = [&](Value *V, Instruction *CxtI) {
      if (ComputeNumSignBits(V, DL, 0, &AC, CxtI, &DT) >= 2)
        return true;
      if (!SE.isSCEVable(V->getType()))
        return false;
      ConstantRange R = SE.getSignedRange(SE.getSCEV(V));
      return R.getSignedMin().getNumSignBits() >= 2 && R.getSignedMax().getNumSignBits() >= 2;
    };
    if (RangeCmp) {
      // i64 smax / smin of range-proven operands -> select on (a - b) vs 0 (the DAG would expand them with the
      // overflow-safe compare: the operand from another block arrives without known bits)
      SmallVector<IntrinsicInst *, 8> MM;
      for (Instruction &I : instructions(F))
        if (auto *II = dyn_cast<IntrinsicInst>(&I))
          if ((II->getIntrinsicID() == Intrinsic::smax || II->getIntrinsicID() == Intrinsic::smin) &&
              II->getType()->isIntegerTy(64))
            MM.push_back(II);
      for (IntrinsicInst *II : MM) {
        Value *A = II->getArgOperand(0), *B = II->getArgOperand(1);
        auto Pr = [&](Value *V) { return TwoSignBits(V, II); };
        if (!webTwoSignBits(A, Pr) || !webTwoSignBits(B, Pr))
          continue;
        IRBuilder<> Bld(II);
        Value *D = Bld.CreateNSWSub(A, B, "apara.rc");
        bool Max = II->getIntrinsicID() == Intrinsic::smax;
        Value *Cm = Bld.CreateICmp(Max ? ICmpInst::ICMP_SGT : ICmpInst::ICMP_SLT, D,
                                   ConstantInt::get(D->getType(), 0));
        Value *Sel = Bld.CreateSelect(Cm, A, B, II->getName());
        II->replaceAllUsesWith(Sel);
        II->eraseFromParent();
        Changed = true;
      }
    }
    for (ICmpInst *C : Work) {
      Value *A = C->getOperand(0), *B = C->getOperand(1);
      if (isa<Constant>(B) && cast<Constant>(B)->isNullValue())
        continue;                                    // already a compare against 0
      SimplifyQuery Q(DL, &DT, &AC, C);
      // ValueTracking (bits, across blocks) or ScalarEvolution (value ranges: loop counters and their trip bounds)
      auto Proven = [&](Value *V) { return isKnownNonNegative(V, Q) || SE.isKnownNonNegative(SE.getSCEV(V)); };
      bool NonNeg = NonNegCmp && webNonNeg(A, Proven) && webNonNeg(B, Proven);
      bool Signed = !NonNeg && RangeCmp && C->isSigned() && [&] {
        auto Pr = [&](Value *V) { return TwoSignBits(V, C); };
        return webTwoSignBits(A, Pr) && webTwoSignBits(B, Pr);
      }();
      if (!NonNeg && !Signed)
        continue;
      ICmpInst::Predicate P = ICmpInst::getSignedPredicate(C->getPredicate());
      // a < b: a - b < 0;  a >= b: a - b >= 0;  a > b: b - a < 0;  a <= b: b - a >= 0
      bool Swap = P == ICmpInst::ICMP_SGT || P == ICmpInst::ICMP_SLE;
      ICmpInst::Predicate NP = (P == ICmpInst::ICMP_SLT || P == ICmpInst::ICMP_SGT) ? ICmpInst::ICMP_SLT
                                                                                   : ICmpInst::ICMP_SGE;
      IRBuilder<> Bld(C);
      Value *D = Bld.CreateNSWSub(Swap ? B : A, Swap ? A : B, "apara.nn");
      Value *N = Bld.CreateICmp(NP, D, ConstantInt::get(D->getType(), 0), C->getName());
      C->replaceAllUsesWith(N);
      C->eraseFromParent();
      Changed = true;
    }
    return Changed;
  }
};
} // namespace
char APARANonNegCmp::ID = 0;
FunctionPass *llvm::createAPARANonNegCmp(bool NonNeg, bool Range) { return new APARANonNegCmp(NonNeg, Range); }
