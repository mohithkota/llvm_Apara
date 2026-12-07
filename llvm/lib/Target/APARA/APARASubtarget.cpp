#include "llvm/Support/CommandLine.h"
#include "APARASubtarget.h"
#include "APARA.h"
#include "llvm/Support/Debug.h"
#define DEBUG_TYPE "apara-subtarget"
#define GET_SUBTARGETINFO_TARGET_DESC
#define GET_SUBTARGETINFO_CTOR
#include "APARAGenSubtargetInfo.inc"
using namespace llvm;
APARASubtarget::APARASubtarget(const Triple &TT, StringRef CPU, StringRef FS, const TargetMachine &TM)
    : APARAGenSubtargetInfo(TT, CPU.empty() ? "generic" : CPU, CPU.empty() ? "generic" : CPU, FS),
      TLInfo(TM, *this) {
  InstrItins = getInstrItineraryForCPU(CPU.empty() ? "generic" : CPU);
}

static cl::opt<std::string> PostRAAntiDep("apara-postra-antidep", cl::init("none"), cl::Hidden,
                                          cl::desc("APARA post-RA anti-dependence breaking: none | critical | all"));
bool APARASubtarget::enablePostRAScheduler() const { return PostRAAntiDep != "none"; }
bool APARASubtarget::enablePostRAMachineScheduler() const { return APARAPostSched; }
bool APARASubtarget::enableMachinePipeliner() const { return APARASWP; }
bool APARASubtarget::enableEarlyIfConversion() const { return APARAEarlyIfCvt; }
TargetSubtargetInfo::AntiDepBreakMode APARASubtarget::getAntiDepBreakMode() const {
  return PostRAAntiDep == "all" ? ANTIDEP_ALL : PostRAAntiDep == "critical" ? ANTIDEP_CRITICAL : ANTIDEP_NONE;
}
void APARASubtarget::getCriticalPathRCs(RegClassVector &CriticalPathRCs) const {
  CriticalPathRCs.clear();
  CriticalPathRCs.push_back(&APARA::GPRRegClass);
}
