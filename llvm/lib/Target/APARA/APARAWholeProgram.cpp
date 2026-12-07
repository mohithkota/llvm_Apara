//===-- APARAWholeProgram.cpp - read-only globals become constants ---------===//
// EXPERIMENT (2026-11-24, opt-in -apara-whole-program). An APARA image is ONE program: the module plus the fixed
// startup code (apara_start: set SP / global base, call main, halt), which never touches the program's globals.
// So a global that the module never writes and whose address never escapes keeps its initial value for the whole
// run. LLVM cannot assume that for globals with external linkage (another file could change them), so sizes such as
// `int g_h = 12;` stay unknown: no constant trip counts -> no full unrolling, weaker vectorisation, no $dot.
// Measured (independent hand-written comparison, program 001): sizes as constants alone took 15,952 -> 3,901 ticks.
// The pass marks such globals `constant` (their loads fold to the initial value) and keeps them emitted
// (llvm.compiler.used), so the data image and every memory check are unchanged.
// Legality: every use, through constant GEPs / casts, must be a non-volatile load; any store, call argument,
// ptrtoint, select / phi of the address, memcpy / memset, atomic or volatile access keeps the global writable.
#include "APARA.h"
#include "APARAVaStart.h"
#include "llvm/IR/Constants.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/Module.h"
#include "llvm/Support/CommandLine.h"
#include "llvm/Support/raw_ostream.h"
#include "llvm/Transforms/Utils/ModuleUtils.h"
using namespace llvm;

cl::opt<bool> llvm::APARAWholeProgram("apara-whole-program", cl::init(false),
    cl::desc("APARA experiment: globals that the program never writes (and whose address never escapes) are "
             "constants -- an APARA image is one whole program (APARAWholeProgram.cpp)"));
static cl::opt<bool> WPTrace("apara-whole-program-trace", cl::init(false), cl::desc("APARA: print each decision"));

static bool onlyLoads(const Value *V, int Depth = 0) {
  if (Depth > 8)
    return false;
  for (const User *U : V->users()) {
    if (auto *LI = dyn_cast<LoadInst>(U)) {
      if (LI->isVolatile() || LI->isAtomic())
        return false;
      continue;
    }
    if (auto *CE = dyn_cast<ConstantExpr>(U)) {
      if ((CE->getOpcode() == Instruction::GetElementPtr || CE->isCast()) && CE->getOpcode() != Instruction::PtrToInt &&
          onlyLoads(CE, Depth + 1))
        continue;
      return false;
    }
    if (auto *GEP = dyn_cast<GetElementPtrInst>(U)) {
      if (onlyLoads(GEP, Depth + 1))
        continue;
      return false;
    }
    return false;                                      // store, call, ptrtoint, phi, select, compare, ...
  }
  return true;
}

PreservedAnalyses APARAWholeProgramPass::run(Module &M, ModuleAnalysisManager &) {
  if (!APARAWholeProgram)
    return PreservedAnalyses::all();
  SmallVector<GlobalValue *, 16> Keep;
  for (GlobalVariable &G : M.globals()) {
    if (G.isConstant() || G.isDeclaration() || !G.hasInitializer() || G.isThreadLocal() || G.hasSection() ||
        G.isInterposable() || G.getName().starts_with("llvm."))
      continue;
    bool RO = onlyLoads(&G);
    if (WPTrace)
      errs() << "apara-whole-program " << G.getName() << (RO ? ": read-only -> constant" : ": written / escapes") << "\n";
    if (!RO)
      continue;
    G.setConstant(true);
    Keep.push_back(&G);
  }
  if (Keep.empty())
    return PreservedAnalyses::all();
  appendToCompilerUsed(M, Keep);                       // stays in the data image (memory checks unchanged)
  return PreservedAnalyses::none();
}
