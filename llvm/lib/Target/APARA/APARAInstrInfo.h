#ifndef LLVM_LIB_TARGET_APARA_APARAINSTRINFO_H
#define LLVM_LIB_TARGET_APARA_APARAINSTRINFO_H
#include "APARARegisterInfo.h"
#include "llvm/CodeGen/TargetInstrInfo.h"
#define GET_INSTRINFO_HEADER
#include "APARAGenInstrInfo.inc"

namespace llvm {
class APARAInstrInfo : public APARAGenInstrInfo {
  const APARARegisterInfo RI;
public:
  APARAInstrInfo();
  const APARARegisterInfo &getRegisterInfo() const { return RI; }
  bool mayTrapIfSpeculated(const MachineInstr &MI) const override;
  void copyPhysReg(MachineBasicBlock &MBB, MachineBasicBlock::iterator I, const DebugLoc &DL,
                   MCRegister Dst, MCRegister Src, bool KillSrc) const override;
  void storeRegToStackSlot(MachineBasicBlock &MBB, MachineBasicBlock::iterator I, Register Src, bool IsKill,
                           int FI, const TargetRegisterClass *RC, const TargetRegisterInfo *TRI,
                           Register VReg) const override;
  void loadRegFromStackSlot(MachineBasicBlock &MBB, MachineBasicBlock::iterator I, Register Dst, int FI,
                            const TargetRegisterClass *RC, const TargetRegisterInfo *TRI,
                            Register VReg) const override;
  bool analyzeBranch(MachineBasicBlock &MBB, MachineBasicBlock *&TBB, MachineBasicBlock *&FBB,
                     SmallVectorImpl<MachineOperand> &Cond, bool AllowModify) const override;
  unsigned removeBranch(MachineBasicBlock &MBB, int *BytesRemoved = nullptr) const override;
  unsigned insertBranch(MachineBasicBlock &MBB, MachineBasicBlock *TBB, MachineBasicBlock *FBB,
                        ArrayRef<MachineOperand> Cond, const DebugLoc &DL,
                        int *BytesAdded = nullptr) const override;
  bool reverseBranchCondition(SmallVectorImpl<MachineOperand> &Cond) const override;
  bool expandPostRAPseudo(MachineInstr &MI) const override;
  // bundle-resource automaton (8 slots, 4 memory lanes, 1 control transfer, 1 divide) for LLVM's VLIW scheduler
  DFAPacketizer *CreateTargetScheduleState(const TargetSubtargetInfo &STI) const override;
  // L2 (2026-11-19): LLVM's MachineCombiner reassociates chains of 64-bit + * & | ^ (exact in two's complement)
  // when that shortens the critical path (IPB study: 24 % of ticks are dependence chains)
  bool useMachineCombiner() const override { return true; }
  // item 1 (2026-11-19): imm10 forms chosen per use AFTER MachineCombiner / MachineCSE (PeepholeOptimizer), so
  // selecting them early no longer blocks reassociation (-apara-fold-imm)
  bool getConstValDefinedInReg(const MachineInstr &MI, const Register Reg, int64_t &ImmVal) const override;
  bool FoldImmediate(MachineInstr &UseMI, MachineInstr &DefMI, Register Reg,
                     MachineRegisterInfo *MRI) const override;
  bool isAssociativeAndCommutative(const MachineInstr &Inst, bool Invert) const override;
  // Q5: EarlyIfConversion with $cmov
  bool canInsertSelect(const MachineBasicBlock &MBB, ArrayRef<MachineOperand> Cond, Register DstReg, Register TrueReg,
                       Register FalseReg, int &CondCycles, int &TrueCycles, int &FalseCycles) const override;
  void insertSelect(MachineBasicBlock &MBB, MachineBasicBlock::iterator I, const DebugLoc &DL, Register DstReg,
                    ArrayRef<MachineOperand> Cond, Register TrueReg, Register FalseReg) const override;
  std::unique_ptr<PipelinerLoopInfo> analyzeLoopForPipelining(MachineBasicBlock *LoopBB) const override;
  bool areMemAccessesTriviallyDisjoint(const MachineInstr &MIa, const MachineInstr &MIb) const override;
  bool isSchedulingBoundary(const MachineInstr &MI, const MachineBasicBlock *MBB,
                            const MachineFunction &MF) const override;
  // A constant that defines only one word of a $u256 quad (`undef %q.sub0 = ADDri $r0, 0` after coalescing) is not
  // rematerialised: greedy live-range splitting of such partial defs broke SSA dominance (h01, verifier). Whole-
  // register constants stay rematerialisable.
  bool isReallyTriviallyReMaterializable(const MachineInstr &MI) const override {
    if (MI.getNumOperands() && MI.getOperand(0).isReg() && MI.getOperand(0).isDef() && MI.getOperand(0).getSubReg())
      return false;
    return TargetInstrInfo::isReallyTriviallyReMaterializable(MI);
  }
};
} // namespace llvm
#endif
