#ifndef LLVM_LIB_TARGET_APARA_APARATARGETMACHINE_H
#define LLVM_LIB_TARGET_APARA_APARATARGETMACHINE_H
#include "APARASubtarget.h"
#include "llvm/Target/TargetLoweringObjectFile.h"
#include "llvm/Target/TargetMachine.h"
#include <optional>
namespace llvm {
class APARATargetMachine : public LLVMTargetMachine {
  std::unique_ptr<TargetLoweringObjectFile> TLOF;
  APARASubtarget Subtarget;
public:
  APARATargetMachine(const Target &T, const Triple &TT, StringRef CPU, StringRef FS,
                     const TargetOptions &Options, std::optional<Reloc::Model> RM,
                     std::optional<CodeModel::Model> CM, CodeGenOptLevel OL, bool JIT);
  const APARASubtarget *getSubtargetImpl(const Function &) const override { return &Subtarget; }
  TargetPassConfig *createPassConfig(PassManagerBase &PM) override;
  TargetLoweringObjectFile *getObjFileLowering() const override { return TLOF.get(); }
  TargetTransformInfo getTargetTransformInfo(const Function &F) const override;
  void registerPassBuilderCallbacks(PassBuilder &PB, bool PopulateClassToPassNames) override;
};
} // namespace llvm
#endif
