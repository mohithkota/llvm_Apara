#ifndef LLVM_LIB_TARGET_APARA_APARASUBTARGET_H
#define LLVM_LIB_TARGET_APARA_APARASUBTARGET_H
#include "APARAFrameLowering.h"
#include "llvm/CodeGen/MachineScheduler.h"
#include "APARAISelLowering.h"
#include "APARAInstrInfo.h"
#include "llvm/CodeGen/SelectionDAGTargetInfo.h"
#include "llvm/CodeGen/TargetSubtargetInfo.h"
#include "llvm/Support/CommandLine.h"
namespace llvm { extern cl::opt<bool> APARAAliasVersion; }
#define GET_SUBTARGETINFO_HEADER
#include "APARAGenSubtargetInfo.inc"

namespace llvm {
class APARASubtarget : public APARAGenSubtargetInfo {
  APARAInstrInfo InstrInfo;
  APARAFrameLowering FrameLowering;
  APARATargetLowering TLInfo;
  SelectionDAGTargetInfo TSInfo;
  InstrItineraryData InstrItins;                       // bundle resources (APARAItineraries) for the VLIW scheduler
public:
  const InstrItineraryData *getInstrItineraryData() const override { return &InstrItins; }
  APARASubtarget(const Triple &TT, StringRef CPU, StringRef FS, const TargetMachine &TM);
  void ParseSubtargetFeatures(StringRef CPU, StringRef TuneCPU, StringRef FS);
  const APARAInstrInfo *getInstrInfo() const override { return &InstrInfo; }
  const APARAFrameLowering *getFrameLowering() const override { return &FrameLowering; }
  const APARARegisterInfo *getRegisterInfo() const override { return &InstrInfo.getRegisterInfo(); }
  const APARATargetLowering *getTargetLowering() const override { return &TLInfo; }
  const SelectionDAGTargetInfo *getSelectionDAGInfo() const override { return &TSInfo; }
  bool enableMachineScheduler() const override { return true; }
  // schedulers use alias analysis with the run-time alias checks (scoped-noalias fast copies); default unchanged
  bool useAA() const override { return APARAAliasVersion; }
  // $u256 quads: track each word of a quad separately, so a quad is not live until its last word dies
  bool enableSubRegLiveness() const override { return true; }
  // Post-RA scheduling with LLVM's anti-dependence breaker: after register allocation, rename registers whose reuse
  // creates false WAR / WAW dependences (the bundler packs the sequential stream but cannot rename). -apara-postra-
  // antidep=none|critical|all selects the mode (none = no post-RA pass, the previous behaviour).
  bool enablePostRAScheduler() const override;
  bool enablePostRAMachineScheduler() const override;   // B1: -apara-post-sched
  bool enableMachinePipeliner() const override;         // B10: -apara-swp
  bool enableEarlyIfConversion() const override;       // Q5: -apara-early-ifcvt
  CodeGenOptLevel getOptLevelToEnablePostRAScheduler() const override { return CodeGenOptLevel::Default; }
  AntiDepBreakMode getAntiDepBreakMode() const override;
  void getCriticalPathRCs(RegClassVector &CriticalPathRCs) const override;
  // ... and let the machine scheduler count register pressure per word of a quad (else 8 wide loads look cheap
  // and are all hoisted to the top of a loop: 32 live words > 28 pool registers -> spills)
  void overrideSchedPolicy(MachineSchedPolicy &Policy, unsigned) const override {
    Policy.ShouldTrackPressure = true;
    Policy.ShouldTrackLaneMasks = true;
  }
};
} // namespace llvm
#endif
