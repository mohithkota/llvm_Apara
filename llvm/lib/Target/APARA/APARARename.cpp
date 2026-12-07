//===-- APARARename.cpp - post-RA register renaming against reuse (Q2) ------===//
// llvm_frontend_complier Part C Q1/Q2 (2026-11-18). After register allocation a value often gets a register that an
// earlier value in the same block is still being read from. On APARA that is an ordering constraint: the new value
// cannot be computed before the last read of the old one (and not in the same bundle when the reader is a $ld/$st:
// MemPhase). Measured cause of the remaining B1 losses (op_33: a divide could not fill the idle divide slot) and of
// P2b's regressions (op_193: a constant's half was given a register busy until the end of the block).
// LLVM's AggressiveAntiDepBreaker only breaks anti-dependences on its latency-critical path, which with APARA's unit
// latencies finds none (it renamed nothing). This pass renames LOCALLY and exactly: a definition whose register was
// read earlier in the block moves, with all its uses, to a register that is dead over the whole new live range.
// Conditions (all must hold, else nothing changes): one explicit GPR def, not a call / branch / $cmov / tied def;
// its value is used, dies inside the block (not live-out) and no use is implicit or through a pair / quad; no call
// in the range; the new register is allocatable, not referenced in the range and not live anywhere in it. APARA has
// no callee-saved registers, so any free allocatable register is safe. The choice prefers the register referenced
// longest ago (fewest new constraints). Same instructions, same values: only the false ordering is gone.
// -apara-rename (default on with the post-RA scheduler).
//===----------------------------------------------------------------------===//
#include "APARA.h"
#include "APARAInstrInfo.h"
#include "llvm/CodeGen/LivePhysRegs.h"
#include "llvm/CodeGen/MachineFunctionPass.h"
#include "llvm/CodeGen/MachineRegisterInfo.h"
#include "llvm/CodeGen/TargetRegisterInfo.h"
#include "llvm/Support/CommandLine.h"

using namespace llvm;

static cl::opt<bool> Rename("apara-rename", cl::init(true),
                            cl::desc("APARA: post-RA renaming of registers reused inside a block (with -apara-post-sched)"));

namespace {
class APARARename : public MachineFunctionPass {
public:
  static char ID;
  APARARename() : MachineFunctionPass(ID) {}
  StringRef getPassName() const override { return "APARA post-RA renaming"; }
  void getAnalysisUsage(AnalysisUsage &AU) const override {
    AU.setPreservesCFG();
    MachineFunctionPass::getAnalysisUsage(AU);
  }
  MachineFunctionProperties getRequiredProperties() const override {
    return MachineFunctionProperties().set(MachineFunctionProperties::Property::NoVRegs);
  }
  bool runOnMachineFunction(MachineFunction &MF) override;

private:
  const TargetRegisterInfo *TRI = nullptr;
  std::vector<MCPhysReg> Pool;
  bool block(MachineBasicBlock &MBB);
  static bool reads(const MachineInstr &MI, MCPhysReg R, const TargetRegisterInfo *TRI) {
    for (const MachineOperand &O : MI.operands())
      if (O.isReg() && O.readsReg() && O.getReg().isPhysical() && TRI->regsOverlap(O.getReg(), R))
        return true;
    return false;
  }
  static bool refs(const MachineInstr &MI, MCPhysReg R, const TargetRegisterInfo *TRI) {
    for (const MachineOperand &O : MI.operands())
      if (O.isReg() && O.getReg().isPhysical() && TRI->regsOverlap(O.getReg(), R))
        return true;
    if (MI.isCall())
      return true;                                   // a register mask clobbers everything
    return false;
  }
};
char APARARename::ID = 0;
} // namespace

bool APARARename::runOnMachineFunction(MachineFunction &MF) {
  if (!Rename || !APARAPostSched || skipFunction(MF.getFunction()))
    return false;
  TRI = MF.getSubtarget().getRegisterInfo();
  const MachineRegisterInfo &MRI = MF.getRegInfo();
  Pool.clear();
  for (MCPhysReg R : APARA::GPRRegClass)
    if (!MRI.isReserved(R))
      Pool.push_back(R);
  bool Changed = false;
  for (MachineBasicBlock &MBB : MF)
    Changed |= block(MBB);
  return Changed;
}

bool APARARename::block(MachineBasicBlock &MBB) {
  std::vector<MachineInstr *> V;
  for (MachineInstr &MI : MBB)
    if (!MI.isDebugInstr())
      V.push_back(&MI);
  size_t N = V.size();
  if (N < 3)
    return false;
  // Live[i] = registers live AFTER V[i]; LiveIn = live before V[0]
  std::vector<BitVector> Live(N, BitVector(TRI->getNumRegs()));
  LivePhysRegs LPR(*TRI);
  LPR.addLiveOuts(MBB);
  for (size_t I = N; I-- > 0;) {
    for (MCPhysReg R : Pool)
      if (LPR.contains(R))
        Live[I].set(R);
    LPR.stepBackward(*V[I]);
  }
  BitVector LiveIn(TRI->getNumRegs());
  for (MCPhysReg R : Pool)
    if (LPR.contains(R))
      LiveIn.set(R);
  bool Changed = false;
  for (size_t I = 1; I < N; ++I) {
    MachineInstr &MI = *V[I];
    if (MI.isCall() || MI.isTerminator() || MI.isBranch() || MI.isInlineAsm() || MI.getOpcode() == APARA::CMOV)
      continue;
    // exactly one register def, explicit, a plain GPR, not tied
    MachineOperand *Def = nullptr;
    bool Bad = false;
    for (MachineOperand &O : MI.operands())
      if (O.isReg() && O.isDef()) {
        if (Def || O.isImplicit() || O.isTied() || O.isDead() || !O.getReg().isPhysical() ||
            !APARA::GPRRegClass.contains(O.getReg()))
          Bad = true;
        Def = &O;
      }
    if (Bad || !Def)
      continue;
    MCPhysReg R = Def->getReg();
    if (std::find(Pool.begin(), Pool.end(), R) == Pool.end() || reads(MI, R, TRI))
      continue;
    // an earlier read of R in this block (the reuse that orders MI after it); stop at an earlier def of R
    bool Anti = false;
    for (size_t J = I; J-- > 0;) {
      if (reads(*V[J], R, TRI)) {
        Anti = true;
        break;
      }
      bool Defines = false;
      for (const MachineOperand &O : V[J]->operands())
        Defines |= O.isReg() && O.isDef() && O.getReg().isPhysical() && TRI->regsOverlap(O.getReg(), R);
      if (Defines)
        break;
    }
    if (!Anti)
      continue;
    // the new value's range: uses up to the next full redefinition of R; must die inside the block
    size_t L = I;
    bool Ok = true, Redefined = false;
    for (size_t K = I + 1; K < N && Ok; ++K) {
      const MachineInstr &U = *V[K];
      bool UsesR = false, DefsR = false;
      for (const MachineOperand &O : U.operands()) {
        if (!O.isReg() || !O.getReg().isPhysical() || !TRI->regsOverlap(O.getReg(), R))
          continue;
        if (O.getReg() != R || O.isImplicit() || O.isTied())
          Ok = false;                                // pair / quad / implicit / tied use: leave it
        if (O.readsReg())
          UsesR = true;
        if (O.isDef())
          DefsR = true;
      }
      if (UsesR) {
        if (U.isCall() || U.isTerminator() || U.getOpcode() == APARA::CMOV)
          Ok = false;
        L = K;
      }
      if (DefsR && !UsesR) {
        Redefined = true;
        break;
      }
      if (DefsR && UsesR) {                          // read-modify of R: the range continues through it
        Ok = false;
      }
    }
    if (!Ok || L == I)
      continue;
    if (!Redefined && Live[L].test(R))
      continue;                                      // live-out
    for (size_t K = I; K <= L && Ok; ++K)
      if (V[K]->isCall())
        Ok = false;
    if (!Ok)
      continue;
    // a free register: not referenced in [I, L], not live before I or after any of [I, L]
    MCPhysReg Best = 0;
    long BestAge = -1;
    for (MCPhysReg F : Pool) {
      if (F == R)
        continue;
      bool Free = !(I == 0 ? LiveIn.test(F) : Live[I - 1].test(F));
      for (size_t K = I; K <= L && Free; ++K)
        if (Live[K].test(F) || refs(*V[K], F, TRI))
          Free = false;
      if (!Free)
        continue;
      long Age = long(I);                            // instructions since F was last referenced
      for (size_t J = I; J-- > 0;)
        if (refs(*V[J], F, TRI)) {
          Age = long(I - 1 - J);
          break;
        }
      if (Age > BestAge) {
        BestAge = Age;
        Best = F;
      }
    }
    if (!Best)
      continue;
    Def->setReg(Best);
    for (size_t K = I + 1; K <= L; ++K)
      for (MachineOperand &O : V[K]->operands())
        if (O.isReg() && O.getReg() == R && O.readsReg())
          O.setReg(Best);
    for (size_t K = I; K <= L; ++K) {
      Live[K].set(Best);
      Live[K].reset(R);                              // R's old value died before I; its new value moved to Best
    }
    Live[L].reset(Best);                             // the value dies at its last use
    Changed = true;
  }
  return Changed;
}

FunctionPass *llvm::createAPARARename() { return new APARARename(); }
