//===-- APARACountdownLoops.cpp - hardware-loop counters for APARA --------===//
// Q6 / C2.1 (2026-11-20). LLVM's HardwareLoops pass (run before instruction selection, as PowerPC does) gives the
// loops chosen by APARATTIImpl::isHardwareLoopProfitable a counter in a register:
//   start = llvm.start.loop.iterations(TC); c = phi(start, dec); dec = llvm.loop.decrement.reg(c, 1); br (dec != 0)
// APARA's decrementing branch `? r != --1` tests the OLD value against 0 and then decrements (ISA_VERIFIED §5;
// simulator-confirmed, BACKEND_B2_B10.md M4), so the register holds TC - 1: with c' = c - 1, (dec != 0) is (c' != 0)
// and dec' = c' - 1. This pass rewrites the intrinsics into that form with ordinary IR:
//   start' = TC - 1; c' = phi(start', c' - 1); br (c' != 0)
// The branch then reads the counter directly (no compare chain before it), and the decrement can sit in the
// branch's own bundle (a write after a read of one register is legal inside a bundle).
#include "APARA.h"
#include "llvm/IR/Function.h"
#include "llvm/IR/InstIterator.h"
#include "llvm/IR/IRBuilder.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/IntrinsicInst.h"
#include "llvm/IR/PatternMatch.h"
#include "llvm/Pass.h"
using namespace llvm;
using namespace llvm::PatternMatch;

namespace {
struct APARACountdownLoops : public FunctionPass {
  static char ID;
  APARACountdownLoops() : FunctionPass(ID) {}
  StringRef getPassName() const override { return "APARA count-down loop counters"; }
  bool runOnFunction(Function &F) override {
    SmallVector<IntrinsicInst *, 8> Dec;
    for (Instruction &I : instructions(F))
      if (auto *II = dyn_cast<IntrinsicInst>(&I))
        if (II->getIntrinsicID() == Intrinsic::loop_decrement_reg)
          Dec.push_back(II);
    for (IntrinsicInst *D : Dec) {
      // The TC - 1 form is exact only when the decremented value feeds nothing but the counter phi and its tests
      // against 0, and the start value nothing but that phi; otherwise lower with LLVM's own meaning (start = TC).
      auto *P = dyn_cast<PHINode>(D->getArgOperand(0));
      IntrinsicInst *S = nullptr;
      bool Shift = P && P->getNumIncomingValues() == 2;
      if (Shift)
        for (Value *In : P->incoming_values())
          if (In != D) {
            auto *X = dyn_cast<IntrinsicInst>(In);
            if (X && X->getIntrinsicID() == Intrinsic::start_loop_iterations && X->hasOneUse())
              S = X;
            else
              Shift = false;
          }
      Shift &= S != nullptr;
      if (Shift)
        for (User *U : D->users()) {
          auto *Cmp = dyn_cast<ICmpInst>(U);
          if (U != P && !(Cmp && Cmp->isEquality() && Cmp->getOperand(0) == D && match(Cmp->getOperand(1), m_Zero())))
            Shift = false;
        }
      if (Shift) {
        IRBuilder<> B(S);
        Value *V = B.CreateSub(S->getArgOperand(0), ConstantInt::get(S->getType(), 1), "apara.tc1");
        S->replaceAllUsesWith(V);
        S->eraseFromParent();
        for (User *U : make_early_inc_range(D->users()))
          if (U != P)
            cast<ICmpInst>(U)->setOperand(0, P);       // (dec != 0) == (old TC-1-based counter != 0)
      }
      IRBuilder<> B(D);
      Value *V = B.CreateSub(D->getArgOperand(0), D->getArgOperand(1), "apara.cnt");
      D->replaceAllUsesWith(V);
      D->eraseFromParent();
    }
    // a start intrinsic left without a matching decrement (none expected): its LLVM meaning is the count itself
    SmallVector<IntrinsicInst *, 4> Rest;
    for (Instruction &I : instructions(F))
      if (auto *II = dyn_cast<IntrinsicInst>(&I))
        if (II->getIntrinsicID() == Intrinsic::start_loop_iterations)
          Rest.push_back(II);
    for (IntrinsicInst *II : Rest) {
      II->replaceAllUsesWith(II->getArgOperand(0));
      II->eraseFromParent();
    }
    return !Dec.empty() || !Rest.empty();
  }
};
} // namespace
char APARACountdownLoops::ID = 0;
FunctionPass *llvm::createAPARACountdownLoops() { return new APARACountdownLoops(); }
