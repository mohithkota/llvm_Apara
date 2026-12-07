//===-- APARAFrameLowering.cpp - the codegen.py frame -----------------------===//
// Prologue  : $st ($i64) [SP + 0] FP ; + FP ($i64) $r0 SP ; SP -= frame
// Epilogue  : + SP ($i64) $r0 FP ; $ld ($i64) FP [SP + 0]
// The word at [entry SP + 0] is the link slot; a function with calls keeps its own
// [SP + 0] free (8 bytes added) because every callee writes its link slot there.
#include "APARAFrameLowering.h"
#include "APARA.h"
#include "APARAInstrInfo.h"
#include "llvm/CodeGen/MachineFrameInfo.h"
#include "llvm/CodeGen/MachineFunction.h"
#include "llvm/CodeGen/MachineInstrBuilder.h"
#include "llvm/CodeGen/TargetSubtargetInfo.h"
#include "llvm/CodeGen/RegisterScavenging.h"
#include "llvm/Support/ErrorHandling.h"

using namespace llvm;

static uint64_t frameSize(MachineFunction &MF) {
  MachineFrameInfo &MFI = MF.getFrameInfo();
  uint64_t S = MFI.getStackSize() + (MFI.hasCalls() ? 8 : 0);
  return alignTo(S, 8);
}

void APARAFrameLowering::emitPrologue(MachineFunction &MF, MachineBasicBlock &MBB) const {
  const TargetInstrInfo &TII = *MF.getSubtarget().getInstrInfo();
  MachineBasicBlock::iterator I = MBB.begin();
  DebugLoc DL;
  uint64_t S = frameSize(MF);
  MF.getFrameInfo().setStackSize(S);
  BuildMI(MBB, I, DL, TII.get(APARA::ST_64)).addReg(APARA::R26).addReg(APARA::R27).addImm(0);
  BuildMI(MBB, I, DL, TII.get(APARA::ADDrr), APARA::R26).addReg(APARA::R0).addReg(APARA::R27);
  if (!S)
    return;
  if (isInt<10>(-(int64_t)S)) {
    BuildMI(MBB, I, DL, TII.get(APARA::ADDri), APARA::R27).addReg(APARA::R27).addImm(-(int64_t)S);
  } else {
    if (!isUInt<16>(S))
      aparaRefuse(MF.getFunction(), "APARA: frame larger than 64 KB");
    // r1 is free at entry: return value only, arguments are in r2-r5 (codegen.py does the same)
    BuildMI(MBB, I, DL, TII.get(APARA::SETi), APARA::R1).addImm(0).addImm(S);
    BuildMI(MBB, I, DL, TII.get(APARA::SUBrr), APARA::R27).addReg(APARA::R27).addReg(APARA::R1);
  }
}

void APARAFrameLowering::emitEpilogue(MachineFunction &MF, MachineBasicBlock &MBB) const {
  const TargetInstrInfo &TII = *MF.getSubtarget().getInstrInfo();
  MachineBasicBlock::iterator I = MBB.getFirstTerminator();
  DebugLoc DL = I != MBB.end() ? I->getDebugLoc() : DebugLoc();
  BuildMI(MBB, I, DL, TII.get(APARA::ADDrr), APARA::R27).addReg(APARA::R0).addReg(APARA::R26);
  BuildMI(MBB, I, DL, TII.get(APARA::LD_I64), APARA::R26).addReg(APARA::R27).addImm(0);
}

MachineBasicBlock::iterator APARAFrameLowering::eliminateCallFramePseudoInstr(
    MachineFunction &, MachineBasicBlock &MBB, MachineBasicBlock::iterator I) const {
  return MBB.erase(I);                      // reserved call frame: outgoing area is part of the fixed frame
}

// Big frames may need a scratch register for an address (eliminateFrameIndex); give the scavenger an emergency
// slot, which LLVM places near the incoming SP (= FP), i.e. inside the imm10 reach.
void APARAFrameLowering::processFunctionBeforeFrameFinalized(MachineFunction &MF, RegScavenger *RS) const {
  MachineFrameInfo &MFI = MF.getFrameInfo();
  if (RS && MFI.estimateStackSize(MF) + 64 > 511)
    RS->addScavengingFrameIndex(MFI.CreateStackObject(8, Align(8), false));
}
