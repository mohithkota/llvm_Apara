#ifndef LLVM_LIB_TARGET_APARA_APARAREGISTERINFO_H
#define LLVM_LIB_TARGET_APARA_APARAREGISTERINFO_H
#include "llvm/CodeGen/TargetRegisterInfo.h"
#define GET_REGINFO_HEADER
#include "APARAGenRegisterInfo.inc"

namespace llvm {
struct APARARegisterInfo : public APARAGenRegisterInfo {
  APARARegisterInfo();
  const MCPhysReg *getCalleeSavedRegs(const MachineFunction *MF) const override;
  const uint32_t *getCallPreservedMask(const MachineFunction &MF, CallingConv::ID) const override;
  BitVector getReservedRegs(const MachineFunction &MF) const override;
  bool eliminateFrameIndex(MachineBasicBlock::iterator II, int SPAdj, unsigned FIOperandNum,
                           RegScavenger *RS = nullptr) const override;
  Register getFrameRegister(const MachineFunction &MF) const override;
  bool requiresRegisterScavenging(const MachineFunction &) const override { return true; }
  bool requiresFrameIndexScavenging(const MachineFunction &) const override { return true; }
  // keep liveness (kill flags, live-ins) valid after register allocation: the post-RA anti-dependence breaker needs it
  bool trackLivenessAfterRegAlloc(const MachineFunction &) const override { return true; }
};
} // namespace llvm
#endif
