//===-- APARAMCTargetDesc.cpp - APARA MC descriptions ---------------------===//
// The APARA assembler (engine_isp) encodes; LLVM only needs the register /
// instruction / subtarget tables, the assembler syntax facts and an instruction
// printer object (the AsmPrinter writes .mcode text itself, see APARAAsmPrinter).
#include "APARAMCTargetDesc.h"
#include "TargetInfo/APARATargetInfo.h"
#include "llvm/MC/MCAsmInfoELF.h"
#include "llvm/MC/MCInst.h"
#include "llvm/MC/MCInstPrinter.h"
#include "llvm/MC/MCInstrInfo.h"
#include "llvm/MC/MCRegisterInfo.h"
#include "llvm/MC/MCSubtargetInfo.h"
#include "llvm/MC/TargetRegistry.h"

#define GET_INSTRINFO_MC_DESC
#include "APARAGenInstrInfo.inc"
#define GET_SUBTARGETINFO_MC_DESC
#include "APARAGenSubtargetInfo.inc"
#define GET_REGINFO_MC_DESC
#include "APARAGenRegisterInfo.inc"

using namespace llvm;

namespace {
class APARAMCAsmInfo : public MCAsmInfoELF {
public:
  explicit APARAMCAsmInfo(const Triple &) {
    IsLittleEndian = false;                    // big-endian inside a 64-bit word (DATA_TYPES.md section 3)
    CodePointerSize = CalleeSaveStackSlotSize = 8;
    CommentString = "//";                      // .mcode comment syntax
    PrivateGlobalPrefix = "Lg_";
    PrivateLabelPrefix = "L_";                 // assembler labels are identifiers: no leading '.'
    SupportsDebugInformation = false;
    UsesELFSectionDirectiveForBSS = true;
  }
};
class APARAInstPrinter : public MCInstPrinter {        // not used for .mcode (see APARAAsmPrinter)
public:
  using MCInstPrinter::MCInstPrinter;
  std::pair<const char *, uint64_t> getMnemonic(const MCInst *) override { return {"", 0}; }
  void printInst(const MCInst *, uint64_t, StringRef, const MCSubtargetInfo &, raw_ostream &O) override {
    O << "\t// (apara: instructions are written by APARAAsmPrinter)";
  }
};
} // namespace

static MCInstrInfo *createAPARAMCInstrInfo() {
  auto *X = new MCInstrInfo();
  InitAPARAMCInstrInfo(X);
  return X;
}
static MCRegisterInfo *createAPARAMCRegisterInfo(const Triple &) {
  auto *X = new MCRegisterInfo();
  InitAPARAMCRegisterInfo(X, APARA::R0);
  return X;
}
static MCSubtargetInfo *createAPARAMCSubtargetInfo(const Triple &TT, StringRef CPU, StringRef FS) {
  return createAPARAMCSubtargetInfoImpl(TT, CPU.empty() ? "generic" : CPU, CPU.empty() ? "generic" : CPU, FS);
}
static MCAsmInfo *createAPARAMCAsmInfo(const MCRegisterInfo &, const Triple &TT, const MCTargetOptions &) {
  return new APARAMCAsmInfo(TT);
}
static MCInstPrinter *createAPARAMCInstPrinter(const Triple &, unsigned, const MCAsmInfo &MAI,
                                               const MCInstrInfo &MII, const MCRegisterInfo &MRI) {
  return new APARAInstPrinter(MAI, MII, MRI);
}

extern "C" LLVM_EXTERNAL_VISIBILITY void LLVMInitializeAPARATargetMC() {
  Target &T = getTheAPARATarget();
  TargetRegistry::RegisterMCAsmInfo(T, createAPARAMCAsmInfo);
  TargetRegistry::RegisterMCInstrInfo(T, createAPARAMCInstrInfo);
  TargetRegistry::RegisterMCRegInfo(T, createAPARAMCRegisterInfo);
  TargetRegistry::RegisterMCSubtargetInfo(T, createAPARAMCSubtargetInfo);
  TargetRegistry::RegisterMCInstPrinter(T, createAPARAMCInstPrinter);
}
