//===-- APARAVaStart.cpp - production's __va_start() as llvm.va_start -------===//
//
// APARA programs written for the production compiler (`#ifdef __APARA__`) get their variadic arguments from
//     long long *__va_start();      ap = __va_start();     x = (type)*(ap)++;
// To LLVM that is an opaque external call, so the inliner copies a variadic function into its caller and the
// variadic frame is gone. This pass (pipeline start, before inlining) rewrites each __va_start() call inside a
// VARIADIC function into the standard form: an alloca'd va_list, llvm.va_start, and a load of the pointer -- the
// same slots CC_APARA_VarArgSlot fills (one 8-byte slot per variadic argument). llvm.va_start also keeps the
// function from being inlined. A call outside a variadic function is left alone: llc refuses it with its name.
//
//===----------------------------------------------------------------------===//
#include "APARAVaStart.h"
#include "llvm/IR/IRBuilder.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/IntrinsicInst.h"
#include "llvm/IR/Module.h"

using namespace llvm;

PreservedAnalyses APARAVaStartPass::run(Module &M, ModuleAnalysisManager &) {
  Function *VS = M.getFunction("__va_start");
  if (!VS || !VS->isDeclaration())
    return PreservedAnalyses::all();
  SmallVector<CallInst *, 8> Calls;
  for (User *U : VS->users())
    if (auto *CI = dyn_cast<CallInst>(U))
      if (CI->getCalledOperand() == VS && CI->getFunction()->isVarArg())
        Calls.push_back(CI);
  for (CallInst *CI : Calls) {
    Function &F = *CI->getFunction();
    IRBuilder<> E(&*F.getEntryBlock().getFirstInsertionPt());
    AllocaInst *AP = E.CreateAlloca(PointerType::getUnqual(M.getContext()), nullptr, "apara.va");
    IRBuilder<> B(CI);
    B.CreateIntrinsic(Intrinsic::vastart, {}, {AP});
    Value *P = B.CreateLoad(PointerType::getUnqual(M.getContext()), AP, "apara.va.ptr");
    if (!CI->getType()->isVoidTy())
      CI->replaceAllUsesWith(CI->getType()->isPointerTy() ? P : B.CreatePtrToInt(P, CI->getType()));
    CI->eraseFromParent();
  }
  return Calls.empty() ? PreservedAnalyses::all() : PreservedAnalyses::none();
}
