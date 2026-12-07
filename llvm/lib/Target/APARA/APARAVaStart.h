#ifndef LLVM_LIB_TARGET_APARA_APARAVASTART_H
#define LLVM_LIB_TARGET_APARA_APARAVASTART_H
#include "llvm/IR/PassManager.h"
namespace llvm {
struct APARAVaStartPass : PassInfoMixin<APARAVaStartPass> {
  PreservedAnalyses run(Module &M, ModuleAnalysisManager &);
};
struct APARAStoreIfCvtPass : PassInfoMixin<APARAStoreIfCvtPass> {       // APARAStoreIfCvt.cpp (experiment)
  unsigned Phase = 0;   // 0 = every candidate; 1 = early phase of `hybrid`: only arms whose loop cannot overlap
  APARAStoreIfCvtPass(unsigned P = 0) : Phase(P) {}
  PreservedAnalyses run(Function &F, FunctionAnalysisManager &);
};
struct APARAUnrollPlanPass : PassInfoMixin<APARAUnrollPlanPass> {     // APARAUnrollPlan.cpp (G2-b, opt-in)
  PreservedAnalyses run(Module &M, ModuleAnalysisManager &);
};
struct APARABorderVersionPass : PassInfoMixin<APARABorderVersionPass> { // APARABorderVersion.cpp (experiment)
  PreservedAnalyses run(Function &F, FunctionAnalysisManager &);
};
struct APARAAccumPlanPass : PassInfoMixin<APARAAccumPlanPass> {       // APARAAccumPlan.cpp (experiment)
  bool PostLV = false;   // true: after the loop vectoriser, only loops it left scalar
  APARAAccumPlanPass(bool P = false) : PostLV(P) {}
  PreservedAnalyses run(Function &F, FunctionAnalysisManager &);
};
struct APARABranchIC1Pass : PassInfoMixin<APARABranchIC1Pass> {        // APARAAccumPlan.cpp (2026-12-06)
  PreservedAnalyses run(Function &F, FunctionAnalysisManager &FAM);
};
struct APARAWholeProgramPass : PassInfoMixin<APARAWholeProgramPass> { // APARAWholeProgram.cpp (experiment)
  PreservedAnalyses run(Module &M, ModuleAnalysisManager &);
};
struct APARANarrowMulPass : PassInfoMixin<APARANarrowMulPass> {       // APARANarrowMul.cpp (experiment)
  PreservedAnalyses run(Function &F, FunctionAnalysisManager &);
};
struct APARASafeLoadIfCvtPass : PassInfoMixin<APARASafeLoadIfCvtPass> { // APARASafeLoadIfCvt.cpp (experiment)
  PreservedAnalyses run(Function &F, FunctionAnalysisManager &);
};
struct APARAPadCopyPass : PassInfoMixin<APARAPadCopyPass> {           // APARAPadCopy.cpp (experiment)
  PreservedAnalyses run(Function &F, FunctionAnalysisManager &);
};
struct APARALoopReversePass : PassInfoMixin<APARALoopReversePass> {   // APARALoopReverse.cpp (experiment)
  PreservedAnalyses run(Function &F, FunctionAnalysisManager &);
};
struct APARADecidePass : PassInfoMixin<APARADecidePass> {   // APARADecide.cpp (MACRO tuning, replay policy)
  PreservedAnalyses run(Function &F, FunctionAnalysisManager &);
};
struct APARAJamPlanPass : PassInfoMixin<APARAJamPlanPass> {   // APARAJamPlan.cpp (experiment)
  PreservedAnalyses run(Function &F, FunctionAnalysisManager &);
};
struct APARAAlignGlobalsPass : PassInfoMixin<APARAAlignGlobalsPass> {   // APARAAlignGlobals.cpp
  PreservedAnalyses run(Module &M, ModuleAnalysisManager &);
};
} // namespace llvm
#endif
