//===-- APARAUnrollPlan.cpp - whole-program full-unroll plan under the IMEM budget (G2-b, 2026-12-05) -----===//
//
// gap3 / fix breeding generation 1-2 (macros_exp/gap3/breeding2): after the -O2 pipeline, many innermost loops with
// a constant trip count stay rolled because LLVM's per-loop threshold (APARA: ImemWords / 8 / 4 = 128) is far below
// what APARA's IMEM (4096 words) can hold for a small program. The imitation (full unroll of the loops a whole-module
// budget selects + a cleanup tail) gave geomean 0.74 on 58 of 78 fresh programs (55 faster, 3 slower) and 8 of 66
// firing programs over IMEM (independent jury 2: justified only as a guarded build behind a default-off switch).
//
// Rule (detect / legal / cost / apply / absent = unchanged):
//   detect : innermost loop, SCEV constant trip count T >= 2, single latch, LLVM's UnrollCostEstimator says it can be
//            duplicated (no convergent / non-duplicatable instructions);
//   cost   : growth = LLVM's own full-unroll size estimate (getUnrolledLoopSize, as LoopUnroll uses: (size - BE) x T
//            + BE, TTI code-size units = IR instructions) minus the rolled size -- the same formula LLVM and GCC use
//            (survey 2026-12-05); no new model;
//   budget : the existing R1 whole-program budget (budgetShare: 0.75 x ImemWords image words minus 2.5 words per IR
//            instruction of the module, in IR instructions) -- shared by ALL candidates of the module (UFS-style
//            global trade-off, greedy instead of ILP);
//   order  : descending hot / growth, hot = T x product of the enclosing loops' constant trip counts (unknown = 8 =
//            APARAFacts::IssueWidth, design choice carried from the imitation); a loop that does not fit is skipped;
//   apply  : llvm.loop.unroll.full on each selected loop, then LoopUnroll (full only) + the imitation's cleanup tail
//            (instcombine, simplifycfg, early-cse, gvn, instcombine, dce, simplifycfg) on the changed functions only;
//   bound  : the R1 compile-and-check guard: when the image does not fit IMEM clang recompiles with
//            -apara-imem-guard >= 1, and the plan is then OFF (static size estimates are off by up to 4.5x: G2-b).
// Deviation from the imitation (stated, R14): growth from LLVM's estimator instead of re-estimating the module after
// unrolling each loop alone; must be re-proved by its own 10/10/30 set.
// Opt-in -apara-unroll-plan; -apara-unroll-plan-trace prints every candidate and the decision.
//===----------------------------------------------------------------------===//
#include "APARAFacts.h"
#include "APARAVaStart.h"
#include "llvm/ADT/SmallPtrSet.h"
#include "llvm/Analysis/AssumptionCache.h"
#include "llvm/Analysis/CodeMetrics.h"
#include "llvm/Analysis/LoopInfo.h"
#include "llvm/Analysis/ScalarEvolution.h"
#include "llvm/Analysis/TargetTransformInfo.h"
#include "llvm/IR/Dominators.h"
#include "llvm/IR/Module.h"
#include "llvm/IR/PassManager.h"
#include "llvm/Support/CommandLine.h"
#include "llvm/Support/raw_ostream.h"
#include "llvm/Transforms/InstCombine/InstCombine.h"
#include "llvm/Transforms/Scalar/DCE.h"
#include "llvm/Transforms/Scalar/EarlyCSE.h"
#include "llvm/Transforms/Scalar/GVN.h"
#include "llvm/Transforms/Scalar/LoopUnrollPass.h"
#include "llvm/Transforms/Scalar/SimplifyCFG.h"
#include "llvm/Transforms/Utils/LoopUtils.h"
#include "llvm/Transforms/Utils/UnrollLoop.h"
#include <algorithm>

using namespace llvm;

namespace llvm {
extern cl::opt<unsigned> APARAImemGuard;
}
cl::opt<bool> APARAUnrollPlanTrace("apara-unroll-plan-trace", cl::init(false), cl::Hidden,
                                   cl::desc("print every -apara-unroll-plan candidate and decision"));

namespace {
struct Cand {
  Function *F;
  Loop *L;
  uint64_t Growth;
  double Hot;
  unsigned T;
  unsigned W;           // widest vector type in the loop, bits (0 = scalar)
  unsigned I, C, P;     // register estimate: invariants from outside, carried (header phis), peak live per iteration
};
// register estimate of one iteration (same idea as APARATargetTransformInfo.h pressureCount, without constants):
// P = peak number of loop-defined values live at once in block order, C = header phis, I = distinct outside values
void regEstimate(Loop *L, unsigned &I, unsigned &C, unsigned &P) {
  SmallPtrSet<const Value *, 32> Inv;
  DenseMap<const Instruction *, unsigned> Pos, Last;
  unsigned N = 0;
  for (BasicBlock *B : L->blocks())
    for (Instruction &X : *B)
      Pos[&X] = N++;
  C = 0;
  for (PHINode &Phi : L->getHeader()->phis())
    ++C;
  for (BasicBlock *B : L->blocks())
    for (Instruction &X : *B)
      for (const Use &Op : X.operands()) {
        const Value *V = Op.get();
        if (isa<Argument>(V) || isa<GlobalValue>(V) || (isa<Instruction>(V) && !L->contains(cast<Instruction>(V))))
          Inv.insert(V);
        else if (auto *D = dyn_cast<Instruction>(V))
          if (L->contains(D) && !isa<PHINode>(X))
            Last[D] = std::max(Last.lookup(D), Pos[&X]);
      }
  std::vector<int> Delta(N + 2, 0);
  for (auto &KV : Last)
    if (Pos[KV.first] < KV.second) {
      ++Delta[Pos[KV.first]];
      --Delta[KV.second];
    }
  int Cur = 0, Peak = 0;
  for (unsigned K = 0; K <= N; ++K) {
    Cur += Delta[K];
    Peak = std::max(Peak, Cur);
  }
  I = Inv.size();
  P = Peak;
}
} // namespace

PreservedAnalyses APARAUnrollPlanPass::run(Module &M, ModuleAnalysisManager &MAM) {
  if (APARAImemGuard)                                  // R1 guard recompile: the plan is the first thing given up
    return PreservedAnalyses::all();
  auto &FAM = MAM.getResult<FunctionAnalysisManagerModuleProxy>(M).getManager();
  // R1 budget (same constants as APARATargetTransformInfo.h budgetShare): IR instructions of free image space
  unsigned Insts = 0;
  for (Function &F : M)
    if (!F.isDeclaration())
      for (BasicBlock &B : F)
        Insts += B.size();
  const double WordsPerInst = 2.5, Fraction = 0.75;
  double Free = (Fraction * APARAFacts::ImemWords - WordsPerInst * Insts) / WordsPerInst;
  if (Free <= 0)
    return PreservedAnalyses::all();
  std::vector<Cand> Cs;
  for (Function &F : M) {
    if (F.isDeclaration())
      continue;
    auto &LI = FAM.getResult<LoopAnalysis>(F);
    auto &SE = FAM.getResult<ScalarEvolutionAnalysis>(F);
    auto &TTI = FAM.getResult<TargetIRAnalysis>(F);
    auto &AC = FAM.getResult<AssumptionAnalysis>(F);
    for (Loop *L : LI.getLoopsInPreorder()) {
      if (!L->isInnermost() || !L->getLoopLatch() || !L->isLoopSimplifyForm())
        continue;
      unsigned T = SE.getSmallConstantTripCount(L);
      if (T < 2)
        continue;
      SmallPtrSet<const Value *, 32> Eph;
      CodeMetrics::collectEphemeralValues(L, &AC, Eph);
      TargetTransformInfo::UnrollingPreferences UP;
      UP.BEInsns = 2;                                   // LoopUnroll's default (gatherUnrollingPreferences)
      UnrollCostEstimator UCE(L, TTI, Eph, UP.BEInsns);
      if (!UCE.canUnroll() || UCE.Convergent || UCE.NumInlineCandidates)
        continue;
      uint64_t Rolled = UCE.getRolledLoopSize(), Unrolled = UCE.getUnrolledLoopSize(UP, T);
      double Hot = T;
      for (Loop *P = L->getParentLoop(); P; P = P->getParentLoop()) {
        unsigned PT = SE.getSmallConstantTripCount(P);
        Hot *= PT ? PT : APARAFacts::IssueWidth;
      }
      unsigned RI, RC, RP, W = 0;
      regEstimate(L, RI, RC, RP);
      for (BasicBlock *B : L->blocks())
        for (Instruction &X : *B)
          if (auto *VT = dyn_cast<FixedVectorType>(X.getType()))
            W = std::max<unsigned>(W, VT->getPrimitiveSizeInBits().getFixedValue());
      Cs.push_back({&F, L, Unrolled > Rolled ? Unrolled - Rolled : 1, Hot, T, W, RI, RC, RP});
    }
  }
  std::stable_sort(Cs.begin(), Cs.end(),
                   [](const Cand &A, const Cand &B) { return A.Hot / A.Growth > B.Hot / B.Growth; });
  double Used = 0;
  SmallPtrSet<Function *, 8> Changed;
  for (Cand &C : Cs) {
    bool Take = Used + C.Growth <= Free;
    if (APARAUnrollPlanTrace)
      errs() << "apara-unroll-plan: " << C.F->getName() << ":" << C.L->getHeader()->getName() << " T=" << C.T
             << " growth=" << C.Growth << " W=" << C.W << " I=" << C.I << " C=" << C.C << " P=" << C.P << " hot=" << C.Hot << " used=" << Used << " free=" << Free << " -> "
             << (Take ? "UNROLL" : "skip (budget)") << "\n";
    if (!Take)
      continue;
    Used += C.Growth;
    addStringMetadataToLoop(C.L, "llvm.loop.unroll.full", 1);   // value 1 = true (0 is read as false)
    Changed.insert(C.F);
  }
  if (Changed.empty())
    return PreservedAnalyses::all();
  FunctionPassManager FPM;
  FPM.addPass(LoopUnrollPass(LoopUnrollOptions(2, /*OnlyWhenForced=*/true).setPartial(false).setRuntime(false).setUpperBound(false)));
  FPM.addPass(InstCombinePass());
  FPM.addPass(SimplifyCFGPass());
  FPM.addPass(EarlyCSEPass());
  FPM.addPass(GVNPass());
  FPM.addPass(InstCombinePass());
  FPM.addPass(DCEPass());
  FPM.addPass(SimplifyCFGPass());
  for (Function *F : Changed) {
    PreservedAnalyses PA = FPM.run(*F, FAM);
    FAM.invalidate(*F, PA);
  }
  return PreservedAnalyses::none();
}
