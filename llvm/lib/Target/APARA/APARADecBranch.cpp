//===-- APARADecBranch.cpp - form the decrementing branch `? r != --1` ----===//
// Q6 (2026-11-21). With -apara-hwloops a short loop counts down: c' = phi(TC - 1, c' - 1), branch on (old c' != 0)
// (APARACountdownLoops.cpp). After register allocation the latch then reads
//     t = c (copy)    c = t - 1    ? t != $goto L          (the old value is kept for the test)
// which is exactly one APARA instruction, `? c != --1 $goto L` (tests the old value of c, then c -= 1, taken or
// not). This pass replaces the three with it when t is only the copy (no other reader, not live out of the block)
// and nothing else in between reads or writes c or t. Runs after post-RA pseudo expansion (a copy is
// `+ t ($i64) $r0 c`), before scheduling and packing.
#include "APARA.h"
#include "APARAInstrInfo.h"
#include "APARASubtarget.h"
#include "llvm/CodeGen/MachineFunctionPass.h"
#include "llvm/CodeGen/MachineInstrBuilder.h"
using namespace llvm;

namespace {
struct APARADecBranch : public MachineFunctionPass {
  static char ID;
  APARADecBranch() : MachineFunctionPass(ID) {}
  StringRef getPassName() const override { return "APARA decrementing branch (? r != --1)"; }
  bool runOnMachineFunction(MachineFunction &MF) override {
    const TargetInstrInfo *TII = MF.getSubtarget().getInstrInfo();
    const TargetRegisterInfo *TRI = MF.getSubtarget().getRegisterInfo();
    bool Changed = false;
    for (MachineBasicBlock &MBB : MF) {
      MachineBasicBlock::iterator T = MBB.getFirstTerminator();
      if (T == MBB.end() || T->getOpcode() != APARA::BCC || T->getOperand(1).getImm() != APARACC::NE ||
          !T->getOperand(0).isReg())
        continue;
      Register Tr = T->getOperand(0).getReg();
      // the test register must not be live into a successor (it is only the copy of the old counter)
      bool LiveOut = false;
      for (MachineBasicBlock *S : MBB.successors())
        for (const auto &LI : S->liveins())
          LiveOut |= TRI->regsOverlap(LI.PhysReg, Tr);
      if (LiveOut)
        continue;
      // walk back from the branch: find `c = t - 1`, then `t = c` (copy); nothing else may touch t or c
      MachineInstr *Dec = nullptr, *Copy = nullptr;
      Register C;
      bool Bad = false;
      for (MachineBasicBlock::iterator I = T; I != MBB.begin();) {
        --I;
        MachineInstr &MI = *I;
        if (MI.isDebugInstr())
          continue;
        if (!Dec) {
          if (MI.getOpcode() == APARA::ADDri && MI.getOperand(1).isReg() && MI.getOperand(1).getReg() == Tr &&
              MI.getOperand(2).isImm() && MI.getOperand(2).getImm() == -1 && MI.getOperand(0).getReg() != Tr) {
            Dec = &MI;
            C = MI.getOperand(0).getReg();
            continue;
          }
        } else if (MI.getOpcode() == APARA::ADDrr && MI.getOperand(0).getReg() == Tr &&
                   MI.getOperand(1).getReg() == APARA::R0 && MI.getOperand(2).getReg() == C) {
          Copy = &MI;
          break;
        }
        for (const MachineOperand &O : MI.operands())
          if (O.isReg() && O.getReg().isPhysical() &&
              (TRI->regsOverlap(O.getReg(), Tr) || (Dec && TRI->regsOverlap(O.getReg(), C))))
            Bad = true;
        if (MI.isCall() || MI.hasUnmodeledSideEffects())
          Bad = true;
        if (Bad)
          break;
      }
      if (Bad || !Dec || !Copy)
        continue;
      // between the copy and the decrement nothing may read or write c / t either (checked above only after Dec)
      for (MachineBasicBlock::iterator I = std::next(Copy->getIterator()); &*I != Dec; ++I)
        for (const MachineOperand &O : I->operands())
          if (O.isReg() && O.getReg().isPhysical() &&
              (TRI->regsOverlap(O.getReg(), Tr) || TRI->regsOverlap(O.getReg(), C)))
            Bad = true;
      // between the decrement and the branch nothing may read c (it would expect the new value, which the fused
      // branch produces only at its end) or write c / t
      for (MachineBasicBlock::iterator I = std::next(Dec->getIterator()); I != T; ++I)
        for (const MachineOperand &O : I->operands())
          if (O.isReg() && O.getReg().isPhysical() &&
              (TRI->regsOverlap(O.getReg(), C) || (O.isDef() && TRI->regsOverlap(O.getReg(), Tr))))
            Bad = true;
      if (Bad)
        continue;
      BuildMI(MBB, T, T->getDebugLoc(), TII->get(APARA::BCCDEC), C)
          .addReg(C)
          .addImm(APARACC::NE)
          .add(T->getOperand(2));
      T->eraseFromParent();
      Dec->eraseFromParent();
      Copy->eraseFromParent();
      Changed = true;
    }
    return Changed;
  }
};
} // namespace
char APARADecBranch::ID = 0;
FunctionPass *llvm::createAPARADecBranch() { return new APARADecBranch(); }
