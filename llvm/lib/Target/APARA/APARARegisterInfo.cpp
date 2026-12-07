//===-- APARARegisterInfo.cpp - APARA registers -----------------------------===//
#include "APARARegisterInfo.h"
#include "llvm/Support/CommandLine.h"
#include "APARA.h"
#include "APARAFrameLowering.h"
#include "llvm/CodeGen/MachineFrameInfo.h"
#include "llvm/CodeGen/MachineFunction.h"
#include "llvm/CodeGen/MachineInstrBuilder.h"
#include "llvm/CodeGen/MachineRegisterInfo.h"
#include "llvm/CodeGen/TargetInstrInfo.h"
#include "llvm/CodeGen/TargetFrameLowering.h"
#include "llvm/CodeGen/TargetSubtargetInfo.h"
#include "llvm/Support/ErrorHandling.h"

#define GET_REGINFO_TARGET_DESC
#include "APARAGenRegisterInfo.inc"

using namespace llvm;

APARARegisterInfo::APARARegisterInfo() : APARAGenRegisterInfo(APARA::R0) {}

// default none: the prologue saves r26 itself (codegen.py convention); -apara-csr=4 / 8: callee-saved experiment
static cl::opt<unsigned> APARACSR("apara-csr", cl::init(0),
    cl::desc("APARA experiment: number of callee-saved registers (0, 4 = r22-r25, 8 = r18-r25)"));
const MCPhysReg *APARARegisterInfo::getCalleeSavedRegs(const MachineFunction *) const {
  return APARACSR >= 8 ? CSR_APARA8_SaveList : APARACSR >= 4 ? CSR_APARA4_SaveList : CSR_APARA_SaveList;
}
const uint32_t *APARARegisterInfo::getCallPreservedMask(const MachineFunction &, CallingConv::ID) const {
  return APARACSR >= 8 ? CSR_APARA8_RegMask : APARACSR >= 4 ? CSR_APARA4_RegMask : CSR_APARA_RegMask;
}
BitVector APARARegisterInfo::getReservedRegs(const MachineFunction &) const {
  BitVector R(getNumRegs());
  for (MCPhysReg Reg : {APARA::R0, APARA::R26, APARA::R27, APARA::R28})   // zero, FP, SP, GBASE
    R.set(Reg);
  return R;
}
Register APARARegisterInfo::getFrameRegister(const MachineFunction &) const { return APARA::R26; }

// Frame objects: [FP + offset] (FP = SP at entry, so the frame-info offset is the FP offset), or
// [SP + stack size + offset] when only that fits imm10 (big frames: objects near SP), otherwise the address is
// built in a scratch register the register scavenger assigns: `$set t 0 -off` ; `- t2 FP t` (frame < 64 KB).
bool APARARegisterInfo::eliminateFrameIndex(MachineBasicBlock::iterator II, int, unsigned FIOperandNum,
                                            RegScavenger *) const {
  MachineInstr &MI = *II;
  MachineBasicBlock &MBB = *MI.getParent();
  MachineFunction &MF = *MBB.getParent();
  const MachineFrameInfo &MFI = MF.getFrameInfo();
  const TargetInstrInfo &TII = *MF.getSubtarget().getInstrInfo();
  int FI = MI.getOperand(FIOperandNum).getIndex();
  int64_t Off = MFI.getObjectOffset(FI) + MI.getOperand(FIOperandNum + 1).getImm();
  int64_t SPOff = Off + (int64_t)MFI.getStackSize();
  // a quad spill / reload (QSPILL / QRELOAD) touches imm .. imm + 24: both ends must fit imm10
  int64_t Span = (MI.getOpcode() == APARA::QSPILL || MI.getOpcode() == APARA::QRELOAD) ? 24
               : (MI.getOpcode() == APARA::DSPILL || MI.getOpcode() == APARA::DRELOAD) ? 8 : 0;
  auto Fits = [&](int64_t X) { return isInt<10>(X) && isInt<10>(X + Span); };
  if (Fits(Off)) {
    MI.getOperand(FIOperandNum).ChangeToRegister(APARA::R26, false);
    MI.getOperand(FIOperandNum + 1).ChangeToImmediate(Off);
    return false;
  }
  if (Fits(SPOff) && SPOff >= 0) {
    MI.getOperand(FIOperandNum).ChangeToRegister(APARA::R27, false);
    MI.getOperand(FIOperandNum + 1).ChangeToImmediate(SPOff);
    return false;
  }
  if (Off >= 0 || !isUInt<16>(-Off))
    aparaRefuse(MF.getFunction(), "APARA: frame object beyond 64 KB of the frame pointer");
  MachineRegisterInfo &MRI = MF.getRegInfo();
  Register T = MRI.createVirtualRegister(&APARA::GPRRegClass);
  Register A = MRI.createVirtualRegister(&APARA::GPRRegClass);
  DebugLoc DL = MI.getDebugLoc();
  BuildMI(MBB, II, DL, TII.get(APARA::SETi), T).addImm(0).addImm(-Off);
  BuildMI(MBB, II, DL, TII.get(APARA::SUBrr), A).addReg(APARA::R26).addReg(T, RegState::Kill);
  MI.getOperand(FIOperandNum).ChangeToRegister(A, false, false, true);
  MI.getOperand(FIOperandNum + 1).ChangeToImmediate(0);
  return false;
}
