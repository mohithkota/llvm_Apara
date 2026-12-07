#ifndef LLVM_LIB_TARGET_APARA_APARAFRAMELOWERING_H
#define LLVM_LIB_TARGET_APARA_APARAFRAMELOWERING_H
#include "llvm/CodeGen/TargetFrameLowering.h"
namespace llvm {
class APARAFrameLowering : public TargetFrameLowering {
public:
  // The prologue never realigns SP: tell LLVM so (StackRealignable = false), so a frame object asking for more than
  // 8 bytes is clamped to 8 instead of being laid out as if the stack were realigned.
  APARAFrameLowering() : TargetFrameLowering(StackGrowsDown, Align(8), 0, Align(8), /*StackRealignable=*/false) {}
  void emitPrologue(MachineFunction &MF, MachineBasicBlock &MBB) const override;
  void emitEpilogue(MachineFunction &MF, MachineBasicBlock &MBB) const override;
  MachineBasicBlock::iterator eliminateCallFramePseudoInstr(MachineFunction &MF, MachineBasicBlock &MBB,
                                                            MachineBasicBlock::iterator I) const override;
  bool hasFP(const MachineFunction &) const override { return true; }
  bool hasReservedCallFrame(const MachineFunction &) const override { return true; }
  void processFunctionBeforeFrameFinalized(MachineFunction &MF, RegScavenger *RS) const override;
};
} // namespace llvm
#endif
