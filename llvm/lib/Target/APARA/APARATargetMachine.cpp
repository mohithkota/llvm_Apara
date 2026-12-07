//===-- APARATargetMachine.cpp - APARA target machine -----------------------===//
#include "APARAFacts.h"
#include "APARATargetMachine.h"
#include "llvm/IR/DiagnosticInfo.h"
#include "llvm/IR/Module.h"
#include "APARA.h"
#include "llvm/Transforms/Utils.h"
#include "APARATargetTransformInfo.h"
#include "APARAVaStart.h"
#include "llvm/Passes/PassBuilder.h"
#include "llvm/Transforms/Vectorize/LoopVectorize.h"
#include "llvm/Transforms/Scalar/InductiveRangeCheckElimination.h"
#include "llvm/Transforms/Scalar/ConstraintElimination.h"
#include "llvm/Transforms/Scalar/CorrelatedValuePropagation.h"
#include "llvm/Transforms/Scalar/SCCP.h"
#include "llvm/Transforms/Scalar/LoopBoundSplit.h"
#include "llvm/Transforms/Scalar/SimpleLoopUnswitch.h"
#include "llvm/Transforms/Scalar/SimplifyCFG.h"
#include "llvm/Transforms/Scalar/LoopPassManager.h"
#include "TargetInfo/APARATargetInfo.h"
#include "llvm/CodeGen/Passes.h"
#include "llvm/CodeGen/TargetLoweringObjectFileImpl.h"
#include "llvm/CodeGen/TargetPassConfig.h"
#include "llvm/CodeGen/MachineScheduler.h"
#include "llvm/CodeGen/VLIWMachineScheduler.h"
#include "llvm/Support/CommandLine.h"
#include "llvm/MC/TargetRegistry.h"

using namespace llvm;

// Cost-model knobs, measured on the fixed test set (defaults: machine-model derived).
cl::opt<unsigned> llvm::APARAUnrollThreshold("apara-unroll-threshold", cl::init(APARAFacts::ImemWords / 8 / 4),
                                             cl::desc("APARA: unroll cost budget per loop"));
// B1 (2026-11-18): LLVM's post-RA machine scheduler (PostGenericScheduler, top-down against the itinerary
// resources: 8 slots, 4 memory lanes, 1 control transfer, 1 divide) orders each block for the bundle packer
cl::opt<bool> llvm::APARAPostSched("apara-post-sched", cl::init(false),
                                   cl::desc("APARA: LLVM post-RA machine scheduler before the bundle packer (B1)"));
cl::opt<bool> llvm::APARAInterleaveRed("apara-interleave-reductions", cl::init(true),
                                        cl::desc("APARA L3: interleave scalar reductions in small loops"));
cl::opt<bool> llvm::APARAReassoc("apara-reassoc", cl::init(true),
                                  cl::desc("APARA L2: MachineCombiner reassociation of + * & | ^ chains"));
cl::opt<bool> llvm::APARAFarFree("apara-far-free", cl::init(true),
                                  cl::desc("APARA: allocate the free register idle the longest (register reuse)"));
cl::opt<bool> llvm::APARAUnrollPressure("apara-unroll-pressure", cl::init(false),
                                        cl::desc("APARA: cap the unroll count by the 28 pool registers"));
cl::opt<bool> llvm::APARAMaxVBW("apara-max-vbw", cl::init(false),
                                 cl::desc("APARA: maximise vector bandwidth (mixed-width loops, vector $cast)"));
cl::opt<bool> llvm::APARAPopcntIdiom("apara-popcnt-idiom", cl::init(false),
                                     cl::desc("APARA what-if: report fast popcount so loop-idiom forms ctpop"));
cl::opt<bool> llvm::APARAEarlyIfCvt("apara-early-ifcvt", cl::init(true),
                                    cl::desc("APARA Q5: machine if-conversion (EarlyIfConversion) with $cmov"));
cl::opt<bool> llvm::APARASWP("apara-swp", cl::init(false),
                             cl::desc("APARA B10: software pipelining with LLVM's MachinePipeliner"));
cl::opt<bool> llvm::APARAALUNand("apara-alu-nand", cl::init(false), cl::desc("APARA P2: select ~& ~| ~^"));
static cl::opt<bool> APARAUnrollPlan("apara-unroll-plan", cl::init(false),
    cl::desc("APARA G2-b (2026-12-05): after -O2, fully unroll the constant-trip innermost loops one whole-program IMEM "
             "budget pays for, hottest per unit of growth first (off when the R1 guard recompiles)"));
cl::opt<bool> llvm::APARAUnrollAnalyze("apara-unroll-analyze", cl::init(false),
    cl::desc("APARA U2 (2026-12-05): LLVM's full-unroll benefit analysis may simulate loops up to the per-loop size "
             "threshold (ImemWords/8/4) iterations instead of 10"));
cl::opt<bool> llvm::APARAImemBudget("apara-imem-budget", cl::init(false),
    cl::desc("APARA R1: unroll thresholds from one whole-program IMEM budget"));
cl::opt<unsigned> llvm::APARAImemBudgetMode("apara-imem-budget-mode", cl::init(0),
    cl::desc("APARA R1: 0 = budget for full and partial unrolling, 1 = full only, 2 = partial only"));
cl::opt<bool> llvm::APARADivCost("apara-div-cost", cl::init(false),
    cl::desc("APARA: calibrated cost of scalar division / remainder by a constant (calib/calib.py)"));
cl::opt<bool> llvm::APARAUnrollUpperBound("apara-unroll-upperbound", cl::init(false),
    cl::desc("APARA: LoopUnroll may fully unroll a loop to its known maximum trip count (UP.UpperBound)"));
cl::opt<bool> llvm::APARAALUImm("apara-alu-imm", cl::init(false), cl::desc("APARA P2: imm10 forms of & | ^ *"));
cl::opt<bool> llvm::APARADivCheap("apara-div-cheap", cl::init(false),
                                  cl::desc("APARA what-if: keep the hardware divide for division by a constant"));
cl::opt<bool> llvm::APARATeachT2("apara-teach-t2", cl::init(false),
    cl::desc("APARA teach T2: branch-vs-select decisions from APARAFacts (SimplifyCFG speculation budget in issue slots via "
             "TTI::getSpeculationSlots, SelectionDAG does not split a && b into two branches)"));
cl::opt<bool> llvm::APARATeachT3("apara-teach-t3", cl::init(false),
    cl::desc("APARA teach T3: per-site native divide by a constant (keep `/` when the multiply expansion lies on the "
             "block's critical dependence chain and the divider lane is free; else expand). Overrides -apara-div-cheap"));
cl::opt<unsigned> llvm::APARAImemGuard("apara-imem-guard", cl::init(0),
    cl::desc("APARA R1 IMEM guard level, set by clang only when the image does not fit: 1 unroll thresholds / 2, "
             "2 / 4 and no interleaving, 3 no partial unrolling and full unrolling of tiny loops only, 4 also no "
             "vectorisation"));
cl::opt<bool> llvm::APARAReplicateCost("apara-replicate-cost", cl::init(false),
    cl::desc("APARA experiment: price a broadcast as the $replicate operand (1) and lane-0 insert into an empty vector "
             "as free"));
cl::opt<bool> llvm::APARAOneRegClass("apara-one-register-class", cl::init(false),
    cl::desc("APARA experiment: one register class for scalars and vectors in the cost model (the 28 pool registers "
             "hold both)"));
cl::opt<bool> llvm::APARAImemGuardOrder("apara-imem-guard-order", cl::init(false),
    cl::desc("APARA R1 budget ordering: guard levels cut unrolling of cold loops first (estimated execution count = "
             "product of the trip counts of the loop and its enclosing loops below 16 / 256 / 4096 / all)"));
// DEFAULT since 2026-11-21 (gate G1, 10 sets + ml1, 0 wrong): fresh acc21 x0.998, acc22 x0.994, u20 x0.996 (5 faster /
// 0 slower), PolyBench equal, tripwire 11 faster / 0 slower; dev 855 0 / 3 slower (worst x1.055)
// Roadmap item 2 experiment (2026-11-23): LLVM's own border / range-check splitting passes, not in its default
// pipeline: irce (InductiveRangeCheckElimination), lbs (LoopBoundSplit), unswitch (non-trivial SimpleLoopUnswitch).
// Comma list; scheduled after the loop optimisations (LoopOptimizerEnd). Measurement only.
// Step 3 (2026-11-27): non-trivial unswitching of loop-invariant tests with the APARA profitability rule. On APARA
// every executed branch closes its bundle, so an invariant test inside a loop costs >= 1 bundle per iteration and
// keeps the blocks around it apart; the price of unswitching is program memory. The rule: unswitch when the
// duplicated code fits one clone's IMEM share (4096 / 8 words, the border-versioning budget) and the loop is not
// proven to run at most once; never at R1 code-size guard level >= 1 (the program is short of IMEM).
static cl::opt<bool> APARAUnswitch("apara-unswitch", cl::init(false),
    cl::desc("APARA step 3: non-trivial loop unswitching with the APARA clone budget (late loop optimisations)"));
static cl::opt<bool> APARAUnswitchInnermost("apara-unswitch-innermost", cl::init(true),
    cl::desc("with -apara-unswitch: only innermost loops (an invariant test costs a bundle per iteration there)"));
static cl::opt<bool> APARAUnswitchSkipBorderCopies("apara-unswitch-skip-border-copies", cl::init(true),
    cl::desc("with -apara-unswitch: never unswitch the border copies of the row split / border versioning"));
static cl::opt<bool> APARAUnswitchHybrid("apara-unswitch-hybrid", cl::init(false),
    cl::desc("with -apara-unswitch: early stage skips tests on enclosing counters; a second stage after border "
             "versioning takes what it left"));
static cl::opt<bool> APARAUnswitchAfterBV("apara-unswitch-after-bv", cl::init(false),
    cl::desc("with -apara-unswitch: run after APARA border versioning (vectorizer start)"));
static cl::opt<bool> APARAUnswitchAfterUnroll("apara-unswitch-after-unroll", cl::init(false),
    cl::desc("with -apara-unswitch: run at the end of the loop optimisations (after full unrolling)"));
namespace llvm { extern cl::opt<int> UnswitchCloneBudget; extern cl::opt<bool> UnswitchSkipOuterIV; }
namespace {
struct APARAUnswitchPass : PassInfoMixin<APARAUnswitchPass> {
  bool SkipOuterIV = false;                       // hybrid early stage: border tests are left to border versioning
  explicit APARAUnswitchPass(bool Skip = false) : SkipOuterIV(Skip) {}
  PreservedAnalyses run(Loop &L, LoopAnalysisManager &AM, LoopStandardAnalysisResults &AR, LPMUpdater &U) {
    if (APARAImemGuard >= 1)
      return PreservedAnalyses::all();
    // m016 (2026-11-27): an invariant test in a NON-innermost loop runs once per outer iteration (e.g. the guard
    // "does the inner loop run at all"): it saves almost nothing, while each unswitch doubles the whole inner nest
    // (m016: 8 copies, +30 % executed instructions). The saving is >= 1 bundle per iteration only where the test
    // sits in the loop that runs most: the innermost one.
    if (APARAUnswitchInnermost && !L.getSubLoops().empty())
      return PreservedAnalyses::all();
    // c005 (2026-11-27): border copies made by the row split (loop_constrainer.loop.clone) and border versioning's
    // slow copies (apara.border.slow) run only the few border iterations: duplicating them costs code and saves
    // little (c005: the parity test unswitched in pre-, fast and post-loop, +26 % executed instructions)
    if (APARAUnswitchSkipBorderCopies)
      for (BasicBlock *BB : L.blocks())
        if (BB->getTerminator()->getMetadata("loop_constrainer.loop.clone") ||
            BB->getTerminator()->getMetadata("apara.border.slow"))
          return PreservedAnalyses::all();
    int Saved = UnswitchCloneBudget;
    bool SavedSkip = UnswitchSkipOuterIV;
    if (SkipOuterIV)
      UnswitchSkipOuterIV = true;
    if (Saved == 0)
      UnswitchCloneBudget = APARAFacts::ImemWords / 8;
    // trivial + non-trivial, as LLVM's own non-trivial mode runs it
    PreservedAnalyses PA = SimpleLoopUnswitchPass(/*NonTrivial=*/true, /*Trivial=*/true).run(L, AM, AR, U);
    UnswitchCloneBudget = Saved;
    UnswitchSkipOuterIV = SavedSkip;
    return PA;
  }
};
} // namespace

static cl::opt<std::string> APARABorderPasses("apara-border-passes", cl::init(""),
    cl::desc("APARA experiment: comma list of irce, lbs, unswitch -- LLVM border-splitting passes at LoopOptimizerEnd"));
static cl::opt<std::string> APARAIfCvtStoresEP("apara-ifcvt-stores-ep", cl::init("peephole"),
    cl::desc("APARA experiment: pipeline point of store if-conversion: peephole (default) | vecstart | last | both (peephole + vecstart) | hybrid (early only for loops that cannot overlap, the rest at vecstart)"));
cl::opt<bool> llvm::APARACalibThroughputOnly("apara-calib-throughput-only", cl::init(false),
    cl::desc("APARA cost-input fix 1: with -apara-calib-costs, calibrated costs only for throughput / latency queries"));
cl::opt<bool> llvm::APARABranchCost("apara-branch-cost", cl::init(false),
    cl::desc("APARA cost-input fix 3a (opt-in): a conditional branch costs half the issue width (it closes its bundle)"));
cl::opt<bool> llvm::APARAInlineLoopBound("apara-inline-loopbound", cl::init(false),
    cl::desc("APARA cost-input fix 3b (opt-in): inlining bonus for calls passing a constant the callee compares (loop bound)"));
cl::opt<bool> llvm::APARAPeelModel("apara-peel-model", cl::init(false),
    cl::desc("APARA Milestone 3 (opt-in): profile-based peeling only when the APARA rules allow it (stable trip count, "
             "estimate consistent with SCEV, no displaced enclosing unroll, fits the IMEM share)"));
cl::opt<bool> llvm::APARAPeelModelTrace("apara-peel-model-trace", cl::init(false),
    cl::desc("APARA: print each profile-peeling decision of -apara-peel-model"));
cl::opt<bool> llvm::APARANoProfilePeel("apara-no-profile-peel", cl::init(false),
    cl::desc("APARA PART A experiment: no profile-based loop peeling (PeelProfiledIterations = false)"));
static cl::opt<bool> APARACodegenNoProfile("apara-codegen-ignore-profile", cl::init(false),
    cl::desc("APARA PART A experiment: drop branch weights (!prof) before the code generator, so switch lowering, "
             "block placement and tail duplication use static probabilities; the IR passes still used the profile"));
namespace {
struct APARAStripBranchWeights : public FunctionPass {
  static char ID;
  APARAStripBranchWeights() : FunctionPass(ID) {}
  StringRef getPassName() const override { return "APARA strip branch weights (experiment)"; }
  bool runOnFunction(Function &F) override {
    bool C = false;
    for (BasicBlock &B : F)
      for (Instruction &I : B)
        if (I.getMetadata(LLVMContext::MD_prof) && (isa<BranchInst>(I) || isa<SwitchInst>(I) || isa<SelectInst>(I))) {
          I.setMetadata(LLVMContext::MD_prof, nullptr);
          C = true;
        }
    return C;
  }
};
char APARAStripBranchWeights::ID = 0;
} // namespace
cl::opt<bool> llvm::APARADotWide("apara-dot-wide", cl::init(false), cl::Hidden,
    cl::desc("with -apara-ml-dot: a 128 / 256-bit $dot tree becomes 2 / 4 $dot + adds, priced so (2026-12-05, gap3 G2-v)"));
cl::opt<bool> llvm::APARADotPrice("apara-dot-price", cl::init(true), cl::Hidden,
    cl::desc("with -apara-ml-dot: price the whole reduce.add(mul(ext, ext)) $dot tree as one instruction (2026-12-05, gap3 C1)"));
// P1b-2c (2026-12-05, docs/steps/P1b2_corrections.md): TTI prices from the MEASURED table APARAPriceTable.inc
// (generated by llvm/utils/apara-macros/price/gen_price_table.py from bench_ops.py). Opt-in while being proven.
cl::opt<bool> llvm::APARAPriceTable("apara-price-table", cl::init(false), cl::Hidden,
    cl::desc("APARA P1b-2c: TTI prices = measured APARA instruction counts (generated APARAPriceTable.inc)"));
// P1b-2b (2026-12-05, docs/steps/P1b2_corrections.md): keep llvm.vector.reduce.add of a one-register vector
// (8 x i8, 4 x i16, 2 x i32) and select it to ONE $vreduce + (signed lane form: the low bits of the 64-bit sum equal the
// wrapping sum of any width); TTI prices it 1. Opt-in while being proven.
cl::opt<bool> llvm::APARAVReduce("apara-vreduce", cl::init(false), cl::Hidden,
    cl::desc("APARA P1b-2b: one-register vector add reductions -> one $vreduce + (price 1)"));
cl::opt<bool> llvm::APARAMLDotTTI("apara-ml-dot", cl::init(true),
    cl::desc("APARA ML (opt-in): sums of products of 8 / 16-bit lanes -> $dot: vectoriser cost (one $dot), in-loop add\n"
             "reductions, reduce.add kept for instruction selection, $dot / $dot $accumulate selected"));
cl::opt<bool> llvm::APARAAccumOwnsScalar("apara-accum-owns-scalar", cl::init(false),
    cl::desc("APARA (2026-12-06, being proven): the loop vectoriser does not interleave SCALAR loops by itself (LLVM's "
             "CPU rule 'loop cost < 20 -> interleave to expose ILP'); AccumPlan (post mode) decides them with the APARA "
             "model, which knows that copies of a loop with branches cannot overlap (every branch ends a bundle)"));
cl::opt<bool> llvm::APARAMisalignedVLoadCost("apara-misaligned-vload-cost", cl::init(false),
    cl::desc("APARA (2026-12-06): price misaligned one-word vector loads from globals as two words + funnel shift in "
             "the vectoriser. Separate from the rewrite: on m055 it made the vectoriser pick 32-bit lanes that spill"));
cl::opt<bool> llvm::APARAMisalignedVLoadOpt("apara-misaligned-vload", cl::init(false),
    cl::desc("APARA (2026-12-06, being proven): misaligned one-word vector loads from globals -> two aligned word loads "
             "+ funnel shift (APARAWordGather.cpp), and the vectoriser prices them that way (TTI getMemoryOpCost)"));
cl::opt<bool> llvm::APARAVecAlignCost("apara-vec-align-cost", cl::init(false),
    cl::desc("APARA: a consecutive vector access from an aligned global's start is priced as aligned"));
cl::opt<bool> llvm::APARAUnrollAndJam("apara-unroll-and-jam", cl::init(false),
    cl::desc("APARA L5: allow unroll-and-jam with the 28-register cap and no remainder (needs -enable-unroll-and-jam)"));
cl::opt<bool> llvm::APARAUnrollAndJamTrace("apara-unroll-and-jam-trace", cl::init(false),
    cl::desc("APARA L5: print each nest's register estimate and cap"));
cl::opt<unsigned> llvm::APARAHWLoopMax("apara-hwloop-max", cl::init(32),
    cl::desc("APARA Q6: largest loop body (IR instructions) given a count-down counter"));
cl::opt<bool> llvm::APARAHWLoopTrace("apara-hwloop-trace", cl::init(false),
    cl::desc("APARA Q6: print why a loop gets no count-down counter (measurement only)"));
cl::opt<bool> llvm::APARAHWLoops("apara-hwloops", cl::init(true),
    cl::desc("APARA Q6: count-down loop counters (HardwareLoops, TC - 1 form of `? r != --1`) for short inner loops"));
static cl::opt<bool> APARAWidenNSWOpt("apara-widen-nsw", cl::init(false),
    cl::desc("APARA IPB step 3: 32-bit nsw / sdiv / srem / logic webs computed in 64 bits, no wrap casts "
             "(APARAWidenNSW.cpp; owner decision 2026-11-21: casts after nsw arithmetic may be removed)"));
static cl::opt<bool> APARARangeCmpOpt("apara-range-cmp", cl::init(true),
    cl::desc("APARA IPB step 1 (2026-11-22; default on 2026-12-01, stepsets/rangecmp_20261130): range-proven compares as (a - b) vs 0 -- unsigned when both operands are "
             "proven non-negative (= -apara-nonneg-cmp), signed and i64 smax / smin when both are proven to have >= 2 sign "
             "bits (a - b cannot overflow); APARANonNegCmp.cpp"));
static cl::opt<unsigned> APARAShortLoopInterleave("apara-short-loop-interleave", cl::init(0),
    cl::desc("APARA MACRO tuning B3 (opt-in): LoopVectorize may interleave loops with a RUNTIME trip count >= N (LLVM: 128); constant trip counts keep LLVM's rule (full unroll + SLP is better there, fixSLI round 1)"));
static cl::opt<bool> APARAWordGatherOpt("apara-word-gather", cl::init(false),
    cl::desc("APARA HIL 3b (opt-in): big-endian byte gathers -> aligned word loads (+ funnel shift); APARAWordGather.cpp"));
static cl::opt<bool> APARANonNegCmpOpt("apara-nonneg-cmp", cl::init(false),
    cl::desc("APARA IPB: 64-bit relational compares of two proven non-negative values as (a - b) vs 0 (one operation "
             "instead of the overflow-safe chain; APARANonNegCmp.cpp)"));
cl::opt<bool> llvm::APARACalibCosts("apara-calib-costs", cl::init(false),
    cl::desc("APARA R3: calibrated costs (calib/calib.py) for i64 relational compares, i64 min / max, abs, ctpop"));
cl::opt<unsigned> llvm::APARAInlineMult("apara-inline-mult", cl::init(1),
    cl::desc("APARA R3: inline threshold multiplier (a call ends a bundle, takes a RAS entry, no callee-saved registers)"));
cl::opt<bool> llvm::APARASplitVectors("apara-split-vectors", cl::init(false),
    cl::desc("APARA R3: split narrow-lane vectors wider than a word into packed words instead of promoting to v4i64"));
cl::opt<bool> llvm::APARAUnrollModel("apara-unroll-model", cl::init(false),
    cl::desc("APARA R1 v2: per-loop partial unroll count from a bundle estimate (resource / height / recurrence)"));
cl::opt<bool> llvm::APARAUnrollModelTrace("apara-unroll-model-trace", cl::init(false),
    cl::desc("APARA R1 v2: print each loop's bundle estimate and chosen count to stderr"));
cl::opt<unsigned> llvm::APARATeachT5("apara-teach-t5", cl::init(0),
    cl::desc("APARA teach T5: 1 = trace every LSR cost comparison (no decision change)"));
cl::opt<bool> llvm::APARAUnrollRuntime("apara-unroll-runtime", cl::init(false),
                                       cl::desc("APARA: allow runtime unrolling (remainder loops)"));

void llvm::aparaRefuse(const Function &F, const Twine &Msg) {
  F.getContext().diagnose(DiagnosticInfoUnsupported(F, Msg));
}
void llvm::aparaRefuse(const Module &M, const Twine &Msg) {
  const Function *F = M.getFunction("main");
  if (!F || F->isDeclaration())
    for (const Function &G : M)
      if (!G.isDeclaration()) {
        F = &G;
        break;
      }
  if (F)
    aparaRefuse(*F, Msg);
  else
    report_fatal_error(Msg, /*gen_crash_diag=*/false);
}

extern "C" LLVM_EXTERNAL_VISIBILITY void LLVMInitializeAPARATarget() {
  RegisterTargetMachine<APARATargetMachine> X(getTheAPARATarget());
  initializeAPARADAGToDAGISelPass(*PassRegistry::getPassRegistry());
}

// Must equal clang's APARATargetInfo data layout (clang/lib/Basic/Targets/APARA.h).
static const char *DataLayoutString = "E-m:e-p:64:64-i64:64-n8:16:32:64-S64";

APARATargetMachine::APARATargetMachine(const Target &T, const Triple &TT, StringRef CPU, StringRef FS,
                                       const TargetOptions &Options, std::optional<Reloc::Model> RM,
                                       std::optional<CodeModel::Model> CM, CodeGenOptLevel OL, bool)
    : LLVMTargetMachine(T, DataLayoutString, TT, CPU, FS, Options, RM.value_or(Reloc::Static),
                        getEffectiveCodeModel(CM, CodeModel::Small), OL),
      TLOF(std::make_unique<TargetLoweringObjectFileELF>()), Subtarget(TT, CPU, FS, *this) {
  initAsmInfo();
  // L3 (2026-11-19): LoopVectorize interleaves scalar reductions also in loops with a small trip count
  // (-apara-interleave-reductions): the reduction chain is the critical path on APARA
  if (APARAInterleaveRed) {
    auto &Opts = cl::getRegisteredOptions();
    auto It = Opts.find("interleave-small-loop-scalar-reduction");
    if (It != Opts.end() && It->second->getNumOccurrences() == 0)
      static_cast<cl::opt<bool> *>(It->second)->setValue(true);
  }
  // MACRO tuning B3 (2026-11-30, opt-in -apara-short-loop-interleave=N): LoopVectorize refuses to interleave loops whose
  // known / estimated trip count is below 128 (tiny-trip-count-interleave-threshold, a CPU rule: out-of-order cores
  // overlap short loops themselves). On APARA nothing overlaps them, and short loops are the common case (dm006: the
  // row subtract runs 2 elements per pass, 2-3 of 8 slots). L3 above lifted the same check for scalar reductions.
  if (APARAShortLoopInterleave) {
    auto &Opts = cl::getRegisteredOptions();
    auto It = Opts.find("short-runtime-trip-count-interleave-threshold");   // runtime trip counts only (v2)
    if (It != Opts.end() && It->second->getNumOccurrences() == 0)
      static_cast<cl::opt<unsigned> *>(It->second)->setValue(APARAShortLoopInterleave);
  }
  // fix 1 (2026-11-19): register allocation avoids reusing a register freed just before a new value (-apara-far-free)
  if (APARAFarFree) {
    auto &Opts = cl::getRegisteredOptions();
    auto It = Opts.find("regalloc-far-free");
    if (It != Opts.end() && It->second->getNumOccurrences() == 0)
      static_cast<cl::opt<bool> *>(It->second)->setValue(true);
  }
  // B10: with -apara-swp, LLVM's pipeliner keeps its schedules within the register file (28 pool registers)
  if (APARASWP) {
    auto &Opts = cl::getRegisteredOptions();
    auto It = Opts.find("pipeliner-register-pressure");
    if (It != Opts.end() && It->second->getNumOccurrences() == 0)
      static_cast<cl::opt<bool> *>(It->second)->setValue(true);
  }
}

namespace {
// LLVM's VLIW machine scheduler (VLIWMachineScheduler + ConvergingVLIWScheduler, shared with Hexagon): schedules
// before register allocation against the bundle resources (APARAItineraries / DFA), so independent work is
// interleaved and the register allocator does not serialise it through register reuse.
static cl::opt<bool> APARAVLIWSched("apara-vliw-sched", cl::init(false), cl::Hidden,
                                    cl::desc("APARA: use LLVM's VLIW machine scheduler before register allocation"));

// LLVM's ConvergingVLIWScheduler, plus per-word register pressure: a $u256 quad / $u128 pair is tracked lane by
// lane (sub-register liveness is on), so the scheduler sees when starting another wide load would exceed the
// 28 pool registers (without it every quad counts as live until its last word dies: all wide loads hoisted, spills).
struct APARAVLIWStrategy : public ConvergingVLIWScheduler {
  bool shouldTrackLaneMasks() const override { return true; }
};

class APARAPassConfig : public TargetPassConfig {
public:
  APARAPassConfig(APARATargetMachine &TM, PassManagerBase &PM) : TargetPassConfig(TM, PM) {}
  ScheduleDAGInstrs *createMachineScheduler(MachineSchedContext *C) const override {
    if (!APARAVLIWSched)
      return nullptr;                                    // LLVM's default (generic) machine scheduler
    ScheduleDAGMILive *DAG = new VLIWMachineScheduler(C, std::make_unique<APARAVLIWStrategy>());
    DAG->addMutation(createCopyConstrainDAGMutation(DAG->TII, DAG->TRI));
    return DAG;
  }
  void addIRPasses() override {
    if (APARACodegenNoProfile)
      addPass(new APARAStripBranchWeights());     // PART A experiment E5
    // before LoopStrengthReduce, so LSR sees the 64-bit computations (APARAWidenNSW.cpp)
    if (APARAWidenNSWOpt && getOptLevel() != CodeGenOptLevel::None)
      addPass(createAPARAWidenNSW());
    if (APARAAliasVersion && getOptLevel() != CodeGenOptLevel::None) {
      addPass(createLoopSimplifyPass());                 // loop-simplify form for the cloning below
      addPass(createAPARAAliasVersion());                // run-time alias checks (APARAAliasVersion.cpp)
    }
    // before LoopStrengthReduce: it rebuilds counter increments without their no-wrap flags (APARANonNegCmp.cpp)
    if ((APARANonNegCmpOpt || APARARangeCmpOpt) && getOptLevel() != CodeGenOptLevel::None)
      addPass(createAPARANonNegCmp(APARANonNegCmpOpt || APARARangeCmpOpt, APARARangeCmpOpt));
    if (APARAWordGatherOpt && getOptLevel() != CodeGenOptLevel::None)
      addPass(createAPARAWordGather());        // HIL 3b: after full unrolling, before LSR
    if (APARAMisalignedVLoadOpt && getOptLevel() != CodeGenOptLevel::None)
      addPass(createAPARAMisalignedVLoad());   // after the vectoriser made the loads, before LSR / instruction selection
    TargetPassConfig::addIRPasses();
  }
  bool addPreISel() override {
    if (APARAHWLoops && getOptLevel() != CodeGenOptLevel::None) {
      addPass(createHardwareLoopsLegacyPass());          // as PowerPC; APARATTIImpl::isHardwareLoopProfitable picks
      addPass(createAPARACountdownLoops());              // the loops; TC - 1 counter form (APARACountdownLoops.cpp)
    }
    return false;
  }
  bool addInstSelector() override {
    addPass(createAPARAISelDag(getTM<APARATargetMachine>(), getOptLevel()));
    return false;
  }
  ScheduleDAGInstrs *createPostMachineScheduler(MachineSchedContext *C) const override {
    return createAPARAPostScheduler(C);              // B1: bundle-aware list scheduling (APARAPostSched.cpp)
  }
  void addPreSched2() override {
    if (APARAHWLoops && getOptLevel() != CodeGenOptLevel::None)
      addPass(createAPARADecBranch());               // Q6: `? r != --1` from the count-down latch
    if (APARAPostSched && getOptLevel() != CodeGenOptLevel::None) {
      addPass(createAPARAIncHoist());                // offset update across in-place increments (Hexagon updateOffset)
      addPass(createAPARARename());                  // Q2: break register-reuse orderings first
      addPass(&PostMachineSchedulerID);
    }
  }
  void addPreEmitPass() override {
    if (APARAPacketize)
      addPass(createAPARAPacketizer());
    if (getOptLevel() != CodeGenOptLevel::None)
      addPass(createAPARALoopCost(true));            // final loop labels for the estimate check (analysis only)
  }
  bool addILPOpts() override {
    if (APARAEarlyIfCvt)
      addPass(&EarlyIfConverterID);                  // Q5
    if (APARAReassoc)
      addPass(&MachineCombinerID);                   // L2: reassociate dependence chains
    if (APARATypedTest)
      addPass(createAPARAOptTypedTest());            // casts that only feed a branch -> typed test (after if-conversion)
    return true;
  }
  void addPreRegAlloc() override {
    if (APARARebaseOpt && getOptLevel() != CodeGenOptLevel::None)
      addPass(createAPARARebase());                  // L1: address-window rebasing in register-bound loops
    if (getOptLevel() != CodeGenOptLevel::None)
      addPass(createAPARALoadStoreMerge());
    if (APARASWP && getOptLevel() != CodeGenOptLevel::None)
      addPass(&MachinePipelinerID);                  // B10
    if (getOptLevel() != CodeGenOptLevel::None)
      addPass(createAPARALoopCost(false));           // loop cost model estimate (analysis only, -apara-loop-cost-report)
  }
};
} // namespace

TargetPassConfig *APARATargetMachine::createPassConfig(PassManagerBase &PM) {
  return new APARAPassConfig(*this, PM);
}

TargetTransformInfo APARATargetMachine::getTargetTransformInfo(const Function &F) const {
  return TargetTransformInfo(APARATTIImpl(this, F));
}

// IR passes in front of LLVM's -O pipelines (clang --target=apara builds its PassBuilder with this TargetMachine).
static cl::opt<bool> APARAAccumPlanPost("apara-accum-plan-post", cl::init(false),
    cl::desc("APARA experiment: the accumulator planner decides after the vectoriser, only for loops left scalar"));
// step 1 (owner plan 2026-11-25): border tests that full unrolling made decidable (dm001: the middle-column test is
// always true) stay, because LLVM's range passes ran BEFORE the unroll; run them again after the loop optimisations
static cl::opt<bool> APARAFoldAfterUnroll("apara-fold-after-unroll", cl::init(false),
    cl::desc("APARA experiment: ConstraintElimination + CorrelatedValuePropagation + SCCP + SimplifyCFG after the loop optimisations"));
static cl::opt<bool> APARABorderIRCE("apara-border-irce", cl::init(false),
    cl::desc("APARA experiment: run IRCE after border versioning (index-set splitting of guards on the own counter)"));

void APARATargetMachine::registerPassBuilderCallbacks(PassBuilder &PB, bool) {
  PB.registerPipelineStartEPCallback(
      [](ModulePassManager &MPM, OptimizationLevel) {
        MPM.addPass(APARAVaStartPass());
        MPM.addPass(APARAAlignGlobalsPass());
        if (APARAWholeProgram)
          MPM.addPass(APARAWholeProgramPass());     // experiment: read-only globals are constants (one whole program)
      });
  // experiment (-apara-ifcvt-stores): where in the pipeline the decision is made (-apara-ifcvt-stores-ep, 2026-11-23):
  // peephole = early, while `if (c) { stores }` is still a triangle; vecstart = after the loop optimisations, before
  // the vectorisers; last = end of the middle end (closest to the code the back end receives)
  PB.registerPeepholeEPCallback([](FunctionPassManager &FPM, OptimizationLevel L) {
    // experiment (-apara-pad-copy): EARLY, while tap loops are loops and checks one condition
    if (APARAPadCopy && L != OptimizationLevel::O0)
      FPM.addPass(APARAPadCopyPass());
    if (APARAIfCvtStores && L != OptimizationLevel::O0 && (APARAIfCvtStoresEP == "peephole" || APARAIfCvtStoresEP == "both"))
      FPM.addPass(APARAStoreIfCvtPass());
    if (APARAIfCvtStores && L != OptimizationLevel::O0 && APARAIfCvtStoresEP == "hybrid")
      FPM.addPass(APARAStoreIfCvtPass(1));
  });
  PB.registerLateLoopOptimizationsEPCallback([](LoopPassManager &LPM, OptimizationLevel L) {
    if (L != OptimizationLevel::O0 && APARAUnswitch && !APARAUnswitchAfterUnroll && !APARAUnswitchAfterBV)
      LPM.addPass(APARAUnswitchPass(/*SkipOuterIV=*/APARAUnswitchHybrid));
  });
  PB.registerLoopOptimizerEndEPCallback([](LoopPassManager &LPM, OptimizationLevel L) {
    if (L != OptimizationLevel::O0 && APARAUnswitch && APARAUnswitchAfterUnroll && !APARAUnswitchAfterBV)
      LPM.addPass(APARAUnswitchPass());
  });
  PB.registerLoopOptimizerEndEPCallback([](LoopPassManager &LPM, OptimizationLevel L) {
    if (L == OptimizationLevel::O0 || APARABorderPasses.empty())
      return;
    StringRef B(APARABorderPasses);
    if (B.contains("lbs"))
      LPM.addPass(LoopBoundSplitPass());
    if (B.contains("unswitch"))
      LPM.addPass(SimpleLoopUnswitchPass(/*NonTrivial=*/true, /*Trivial=*/true));
  });
  PB.registerScalarOptimizerLateEPCallback([](FunctionPassManager &FPM, OptimizationLevel L) {
    if (L != OptimizationLevel::O0 && APARAFoldAfterUnroll) {
      FPM.addPass(ConstraintEliminationPass());
      FPM.addPass(CorrelatedValuePropagationPass());
      FPM.addPass(SCCPPass());
      FPM.addPass(SimplifyCFGPass());
    }
    if (L != OptimizationLevel::O0 && StringRef(APARABorderPasses).contains("irce"))
      FPM.addPass(IRCEPass());
  });
  PB.registerVectorizerStartEPCallback([](FunctionPassManager &FPM, OptimizationLevel L) {
    // experiment (-apara-border-version): counter-range versioning, then fold the specialised branches so the
    // vectorisers see single-block inner loops
    if (APARABorderVersion && L != OptimizationLevel::O0) {
      FPM.addPass(APARABorderVersionPass());
      FPM.addPass(SimplifyCFGPass());
      if (APARABorderIRCE)
        FPM.addPass(IRCEPass());                    // guards on the loop's own counter -> check-free interior loop
    }
    // step 3 placement (b001 / x008, 2026-11-27): unswitching before border versioning took border tests (y == 0)
    // the row split handles better (b001: split lost, x1.239). After it, unswitching gets only what remains.
    if (APARAUnswitch && (APARAUnswitchAfterBV || APARAUnswitchHybrid) && L != OptimizationLevel::O0)
      FPM.addPass(createFunctionToLoopPassAdaptor(APARAUnswitchPass()));
    // experiment (-apara-safe-load-ifcvt): if-convert arms that load, with an address clamped into the global
    if (APARASafeLoadIfCvt && L != OptimizationLevel::O0) {
      FPM.addPass(APARASafeLoadIfCvtPass());
      FPM.addPass(SimplifyCFGPass());
    }
    // experiment (-apara-loop-reverse): order-free down-counting loops read their arrays in increasing order
    if (APARALoopReverse && L != OptimizationLevel::O0)
      FPM.addPass(APARALoopReversePass());
    // experiment (-apara-jam-plan): unroll-and-jam before the vectoriser where copies share inner-loop loads
    if (APARAJamPlan && L != OptimizationLevel::O0)
      FPM.addPass(APARAJamPlanPass());
    // experiment (-apara-narrow-mul): multiply extended small values in 16 bits (exact by type)
    if (APARANarrowMul && L != OptimizationLevel::O0)
      FPM.addPass(APARANarrowMulPass());
    // experiment (-apara-accum-plan): per-loop interleave count (separate accumulators) from the APARA model;
    // -apara-accum-plan-post moves the decision after the vectoriser (VectorizerEnd) for loops it left scalar
    if (APARAAccumPlan && !APARAAccumPlanPost && L != OptimizationLevel::O0)
      FPM.addPass(APARAAccumPlanPass());
    // 2026-12-06 (-apara-branch-ic1): interleave 1 for innermost loops that still branch inside (APARA branch rule)
    if (L != OptimizationLevel::O0)
      FPM.addPass(APARABranchIC1Pass());
    if (APARAIfCvtStores && L != OptimizationLevel::O0 && (APARAIfCvtStoresEP == "vecstart" || APARAIfCvtStoresEP == "both" || APARAIfCvtStoresEP == "hybrid"))
      FPM.addPass(APARAStoreIfCvtPass());
  });
  PB.registerVectorizerEndEPCallback([](FunctionPassManager &FPM, OptimizationLevel L) {
    if (APARAAccumPlan && APARAAccumPlanPost && L != OptimizationLevel::O0) {
      FPM.addPass(APARAAccumPlanPass(/*PostLV=*/true));
      FPM.addPass(LoopVectorizePass());               // applies the hints to the loops left scalar (interleave only)
    }
  });
    PB.registerOptimizerLastEPCallback([](ModulePassManager &MPM, OptimizationLevel L) {
    // G2-b (2026-12-05, opt-in): whole-program full-unroll plan under the R1 IMEM budget (APARAUnrollPlan.cpp)
    if (APARAUnrollPlan && L != OptimizationLevel::O0)
      MPM.addPass(APARAUnrollPlanPass());
    if (APARAIfCvtStores && L != OptimizationLevel::O0 && APARAIfCvtStoresEP == "last")
      MPM.addPass(createModuleToFunctionPassAdaptor(APARAStoreIfCvtPass()));
  });
  // MACRO tuning (2026-11-30): per-loop decisions (APARADecide.cpp), after the other vectorizer-start passes
  PB.registerVectorizerStartEPCallback([](FunctionPassManager &FPM, OptimizationLevel L) {
    if (L != OptimizationLevel::O0)
      FPM.addPass(APARADecidePass());
  });
}
