//===-- APARATargetInfo.cpp - APARA target registration -------------------===//
#include "TargetInfo/APARATargetInfo.h"
#include "llvm/MC/TargetRegistry.h"
using namespace llvm;

Target &llvm::getTheAPARATarget() {
  static Target TheAPARATarget;
  return TheAPARATarget;
}

extern "C" LLVM_EXTERNAL_VISIBILITY void LLVMInitializeAPARATargetInfo() {
  RegisterTarget<Triple::apara> X(getTheAPARATarget(), "apara", "APARA 8-issue VLIW", "APARA");
}
