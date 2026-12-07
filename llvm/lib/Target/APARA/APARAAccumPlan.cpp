//===-- APARAAccumPlan.cpp - per-loop interleave count from the APARA model ===//
// EXPERIMENT (2026-11-23, opt-in -apara-accum-plan). Chain-bound inner loops leave most of APARA's 8 slots empty:
// one iteration is a dependence chain (load -> multiply -> add into ONE accumulator). LLVM's loop vectoriser can run
// k copies of the body side by side with k separate accumulators (interleaving), but its interleave count comes
// from generic costs (measured on 100 ML programs: 151 loops "interleaving is not beneficial"; forcing k = 4 for
// every loop: x0.931 ticks yet 22 programs slower, worst x3.8 -- code size, spills, IMEM).
// This pass decides k per innermost loop from the APARA machine model and passes it to the vectoriser as the
// standard hint llvm.loop.interleave.count (the vectoriser still checks legality; results never change):
//   time per original iteration with k copies  T(k) = max(H, Rk, ceil(k N / 8), ceil(k M / 4), D k) / k
//     H  = dependence height of one iteration (unit latency) + 1 bundle for the loop branch
//     Rk = max(non-reduction recurrence x k, reduction recurrence)  (k accumulators run in parallel; other carried
//          chains, e.g. x = f(x), stay serial)
//     N / M / D = instructions / memory operations / divides per iteration (8 slots, 4 lanes, 1 divider)
//   registers: k x (values live in one iteration) + loop-invariant inputs <= 28
//   size: k x N within APARA's unroll threshold (IMEM share); constant trip count: k <= TC / 2
// k is the smallest of {1, 2, 4, 8} with the lowest T(k). Literature: modulo variable expansion / accumulator
// splitting (Lam 1988; Rau 1994), LLVM's own interleaving (selectInterleaveCount) with an APARA cost.
#include "llvm/IR/Dominators.h"
#include "APARAFacts.h"
#include "APARA.h"
#include "APARAVaStart.h"
#include "llvm/Analysis/IVDescriptors.h"
#include "llvm/Analysis/LoopAccessAnalysis.h"
#include "llvm/Analysis/LoopInfo.h"
#include "llvm/Analysis/ScalarEvolution.h"
#include "llvm/Analysis/ScalarEvolutionExpressions.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/IntrinsicInst.h"
#include "llvm/Support/CommandLine.h"
#include "llvm/Support/raw_ostream.h"
#include "llvm/Transforms/Utils/LoopUtils.h"
using namespace llvm;
namespace llvm { extern cl::opt<unsigned> APARAUnrollThreshold; }

cl::opt<bool> llvm::APARAAccumPlan("apara-accum-plan", cl::init(false),
    cl::desc("APARA experiment: choose the vectoriser's interleave count per inner loop from the APARA machine "
             "model (chain height, 8 slots, 4 memory lanes, 1 divider, 28 registers, IMEM) (APARAAccumPlan.cpp)"));
static cl::opt<bool> APTrace("apara-accum-plan-trace", cl::init(false), cl::desc("APARA: print every decision"));
namespace llvm { extern cl::opt<bool> APARAAccumOwnsScalar; }
// 2026-12-06: the branch rule alone (no change to who decides): AccumPlan gives k = 1 to a body that branches inside
static cl::opt<bool> APARAAccumBranchK1("apara-accum-branch-k1", cl::init(false),
    cl::desc("APARA: AccumPlan chooses k = 1 for loops whose body still has conditional branches (copies cannot overlap)"));
static cl::opt<unsigned> APMaxK("apara-accum-plan-max", cl::init(8), cl::desc("APARA: largest interleave count"));

namespace {
struct Facts {
  unsigned N = 0, M = 0, D = 0, H = 1, RecRed = 0, RecOther = 0, Live = 0, Inv = 0, Streams = 0;
};

static bool ignorable(const Instruction &I) {
  return isa<PHINode>(I) || isa<BranchInst>(I) || isa<DbgInfoIntrinsic>(I) || I.isLifetimeStartOrEnd();
}

// value -> depth (bundles) inside one iteration; operands from outside the iteration (phis, invariants) start at 0
static unsigned depthOf(Instruction *I, DenseMap<Instruction *, unsigned> &Dep, const Loop *L, int Guard = 0) {
  auto It = Dep.find(I);
  if (It != Dep.end())
    return It->second;
  if (Guard > 200 || isa<PHINode>(I) || !L->contains(I->getParent()))
    return Dep[I] = 0;
  unsigned D = 0;
  for (Value *Op : I->operands())
    if (auto *OI = dyn_cast<Instruction>(Op))
      D = std::max(D, depthOf(OI, Dep, L, Guard + 1));
  // free in the machine code: casts between same-size words, bitcasts, GEPs folded into [r + imm]
  bool Free = isa<BitCastInst>(I) || (isa<GetElementPtrInst>(I) && cast<GetElementPtrInst>(I)->hasAllConstantIndices());
  return Dep[I] = D + (Free ? 0 : 1);
}

static Facts gather(Loop *L, ScalarEvolution &SE) {
  Facts F;
  DenseMap<Instruction *, unsigned> Dep;
  SmallPtrSet<Value *, 16> Inv;
  // order of instructions for a linear-scan live estimate
  DenseMap<Instruction *, unsigned> Pos;
  unsigned P = 0;
  for (BasicBlock *BB : L->blocks())
    for (Instruction &I : *BB)
      Pos[&I] = P++;
  std::vector<int> Delta(P + 2, 0);
  for (BasicBlock *BB : L->blocks())
    for (Instruction &I : *BB) {
      if (ignorable(I))
        continue;
      ++F.N;
      F.M += I.mayReadFromMemory() || I.mayWriteToMemory();
      if (auto *B = dyn_cast<BinaryOperator>(&I))
        F.D += B->getOpcode() == Instruction::SDiv || B->getOpcode() == Instruction::UDiv ||
               B->getOpcode() == Instruction::SRem || B->getOpcode() == Instruction::URem;
      F.H = std::max(F.H, depthOf(&I, Dep, L) + 1);           // + the loop branch's bundle
      for (Value *Op : I.operands())
        if (!isa<Constant>(Op) && !isa<BasicBlock>(Op) && L->isLoopInvariant(Op))
          Inv.insert(Op);
      // live range of I's value inside the iteration: from I to its last in-loop user (users across the back-edge
      // through a phi live to the end of the body)
      unsigned Last = Pos[&I];
      for (User *U : I.users())
        if (auto *UI = dyn_cast<Instruction>(U))
          if (L->contains(UI->getParent()))
            Last = isa<PHINode>(UI) ? P : std::max(Last, Pos[UI]);
      if (Last > Pos[&I]) {
        Delta[Pos[&I]] += 1;
        Delta[Last] -= 1;
      }
    }
  int Cur = 0, Peak = 0;
  for (int V : Delta) {
    Cur += V;
    Peak = std::max(Peak, Cur);
  }
  F.Live = unsigned(Peak);
  F.Inv = Inv.size();
  // every distinct address stream becomes its own pointer register after loop strength reduction (shared by the
  // copies: constant offsets fold into [r + imm]); measured: a stencil with 10 streams spilled 134 live ranges at
  // k = 2 when only the in-iteration values were counted
  SmallPtrSet<const SCEV *, 16> Bases;
  for (BasicBlock *BB : L->blocks())
    for (Instruction &I : *BB)
      if (Value *Ptr = getLoadStorePointerOperand(&I))
        if (!L->isLoopInvariant(Ptr)) {
          const SCEV *S = SE.getSCEV(Ptr);
          if (auto *AR = dyn_cast<SCEVAddRecExpr>(S))
            S = SE.getPointerBase(AR->getStart()) == AR->getStart() ? AR : SE.getMinusSCEV(AR, SE.getConstant(
                    AR->getType(), 0));
          // streams that differ only by a constant share one register
          const SCEV *Base = SE.getPointerBase(S);
          const SCEV *Off = SE.getMinusSCEV(S, Base);
          if (auto *A = dyn_cast<SCEVAddRecExpr>(Off))
            Off = A->getStepRecurrence(SE);
          Bases.insert(SE.getAddExpr(Base, Off));
        }
  F.Streams = Bases.size();
  // recurrences through header phis: depth of the latch value measured from the phi
  BasicBlock *Latch = L->getLoopLatch();
  for (PHINode &Phi : L->getHeader()->phis()) {
    auto *In = dyn_cast<Instruction>(Phi.getIncomingValueForBlock(Latch));
    if (!In || !L->contains(In->getParent()))
      continue;
    unsigned R = depthOf(In, Dep, L);
    if (R == 0)
      continue;
    InductionDescriptor ID;
    if (InductionDescriptor::isInductionPHI(&Phi, L, &SE, ID))
      continue;                                               // the counter: every copy has its own offset
    RecurrenceDescriptor RD;
    if (RecurrenceDescriptor::isReductionPHI(&Phi, L, RD))
      F.RecRed = std::max(F.RecRed, R);
    else
      F.RecOther = std::max(F.RecOther, R);
  }
  return F;
}

static uint64_t ceilDiv(uint64_t A, uint64_t B) { return (A + B - 1) / B; }

static unsigned choose(Loop *L, ScalarEvolution &SE, const Facts &F, double &BestT, double &T1) {
  // trip count per entry: constant, else SCEV's maximum; unknown -> amortised, but k capped at 4
  unsigned Exact = SE.getSmallConstantTripCount(L);
  unsigned TC = Exact ? Exact : SE.getSmallConstantMaxTripCount(L);
  unsigned MaxK = TC ? (unsigned)APMaxK : std::min<unsigned>(APMaxK, 4);
  // registers per copy: IR live values undercount machine values (addresses, materialised constants, casts);
  // allowance of one register per 4 instructions of the body
  unsigned PerCopy = std::max<unsigned>(F.Live, (F.N + 3) / 4);
  unsigned Best = 1;
  BestT = 1e30;
  T1 = 0;
  auto bundles = [&](uint64_t K) {
    return std::max<uint64_t>({F.H, uint64_t(F.RecOther) * K, F.RecRed, ceilDiv(K * F.N, 8), ceilDiv(K * F.M, 4),
                               uint64_t(F.D) * K, 1});
  };
  for (unsigned K = 1; K <= MaxK; K *= 2) {
    if (K > 1) {
      if (K * PerCopy + F.Inv + F.Streams + 1 > APARAFacts::PoolRegs)
        break;
      if (uint64_t(K) * F.N > APARAUnrollThreshold)           // IMEM share
        break;
      if (TC && K > TC / 2)                                   // the copies must run
        break;
      // below LLVM's tiny-trip threshold (16) the vectoriser refuses a remainder loop and folds the tail by
      // predicating every load / divide -> a chain of small blocks (measured: 034 x1.99; the decision is taken
      // before the interleave count, so even an exact multiple is predicated): no interleaving there
      if (TC && TC < 16)
        break;
    }
    double T;
    if (TC) {
      // per loop entry: full groups of K + combining K accumulators (log2 K adds) + remainder iterations + setup
      uint64_t Groups = TC / K, Rem = TC % K, LogK = 0;
      for (unsigned X = K; X > 1; X /= 2)
        ++LogK;
      double Entry = double(Groups * bundles(K) + Rem * bundles(1) + (K > 1 ? LogK + 2 : 0));
      T = Entry / TC;
    } else
      T = double(bundles(K)) / K;
    if (K == 1)
      T1 = T;
    if (T < BestT - 1e-9) {
      BestT = T;
      Best = K;
    }
  }
  return Best;
}
} // namespace

PreservedAnalyses APARAAccumPlanPass::run(Function &Fn, FunctionAnalysisManager &FAM) {
  bool PostLV = this->PostLV;
  if (!APARAAccumPlan || Fn.isDeclaration())
    return PreservedAnalyses::all();
  auto &LI = FAM.getResult<LoopAnalysis>(Fn);
  auto &SE = FAM.getResult<ScalarEvolutionAnalysis>(Fn);
  bool Changed = false;
  for (Loop *L : LI.getLoopsInPreorder()) {
    if (!L->isInnermost() || !L->getLoopLatch() || !L->getLoopPreheader())
      continue;
    if (findStringMetadataForLoop(L, "llvm.loop.interleave.count"))
      continue;                                               // the program asked for something: keep it
    // post-vectoriser mode: loops the vectoriser already transformed keep its own interleave choice (the planner's
    // scalar model does not know the vector width: measured 058 +22 % when it hinted vectorised loops)
    if (PostLV && findStringMetadataForLoop(L, "llvm.loop.isvectorized"))
      continue;
    bool Call = false;
    for (BasicBlock *BB : L->blocks())
      for (Instruction &I : *BB)
        if (auto *CB = dyn_cast<CallBase>(&I))
          if (!isa<IntrinsicInst>(CB))
            Call = true;
    if (Call)
      continue;
    // SAFETY (2026-11-23, found by the gate: 3 WRONG on gcc predcom-dse tests): LLVM treats the interleave hint like
    // a programmer's pragma -- it skips its own rule "no interleaving when a memory dependence limits the distance"
    // and allows reordering floating-point reductions. The planner only hints when LoopAccessAnalysis proves the
    // memory accesses independent for ANY distance without run-time checks, and no reduction needs strict FP order.
    const LoopAccessInfo &LAI = FAM.getResult<LoopAccessAnalysis>(Fn).getInfo(*L);
    bool Safe = LAI.canVectorizeMemory() && LAI.getDepChecker().isSafeForAnyVectorWidth() &&
                !LAI.getRuntimePointerChecking()->Need;
    for (PHINode &Phi : L->getHeader()->phis()) {
      RecurrenceDescriptor RD;
      if (RecurrenceDescriptor::isReductionPHI(&Phi, L, RD) && RD.getExactFPMathInst())
        Safe = false;
    }
    if (!Safe) {
      if (APTrace)
        errs() << "apara-accum " << Fn.getName() << " " << L->getHeader()->getName()
               << ": not proven safe (memory dependence / run-time checks / strict FP) -> no hint\n";
      continue;
    }
    Facts F = gather(L, SE);
    double BestT, T1;
    unsigned K = choose(L, SE, F, BestT, T1);
    // 2026-12-06 (-apara-accum-owns-scalar): APARA ends a bundle at every conditional branch, so copies of a body that
    // still branches inside (beyond the loop's own exit test) cannot overlap -- k copies cost k times one iteration.
    if (APARAAccumOwnsScalar || APARAAccumBranchK1) {
      // refined 2026-12-06 (m031): only a CONDITIONALLY executed block that loads / stores keeps its branch after
      // interleaving (memory cannot be speculated); pure arithmetic under a condition becomes selects and overlaps
      auto &DT = FAM.getResult<DominatorTreeAnalysis>(Fn);
      unsigned CondMem = 0;
      for (BasicBlock *BB : L->blocks())
        if (!DT.dominates(BB, L->getLoopLatch()))
          for (Instruction &I : *BB)
            if (I.mayReadOrWriteMemory()) { ++CondMem; break; }
      if (CondMem) {
        if (APTrace)
          errs() << "apara-accum " << Fn.getName() << " " << L->getHeader()->getName() << ": " << CondMem
                 << " conditional block(s) with loads / stores -> k 1 (copies cannot overlap across branches)\n";
        K = 1;
      }
    }
    if (APTrace)
      errs() << "apara-accum " << Fn.getName() << " " << L->getHeader()->getName() << ": N " << F.N << " M " << F.M
             << " H " << F.H << " rec(red) " << F.RecRed << " rec(other) " << F.RecOther << " live " << F.Live
             << " inv " << F.Inv << " streams " << F.Streams << " TC " << SE.getSmallConstantTripCount(L) << " -> k " << K << " (" << T1 << " -> "
             << BestT << " bundles/iter)\n";
    addStringMetadataToLoop(L, "llvm.loop.interleave.count", K);
    Changed = true;
  }
  return Changed ? PreservedAnalyses::none() : PreservedAnalyses::all();
}


// 2026-12-06 (-apara-branch-ic1, being proven): APARA ends a bundle at every conditional branch, so interleaved copies
// of a loop body that still branches inside cannot overlap -- they only add work (m054: LLVM's generic "small loop ->
// interleave 4" rule, 26 branches, x1.47 slower). Before the vectoriser, such innermost loops get the standard hint
// llvm.loop.interleave.count = 1 (always legal: no copies, no reordering). Every other loop keeps LLVM's / AccumPlan's
// own choice. A branch = a conditional branch in a loop block other than the latch.
namespace llvm { cl::opt<bool> APARABranchIC1("apara-branch-ic1", cl::init(false),
    cl::desc("APARA (2026-12-06): no interleaving of innermost loops whose body still contains conditional branches")); }
PreservedAnalyses APARABranchIC1Pass::run(Function &Fn, FunctionAnalysisManager &FAM) {
  if (!APARABranchIC1 || Fn.isDeclaration())
    return PreservedAnalyses::all();
  auto &LI = FAM.getResult<LoopAnalysis>(Fn);
  bool Changed = false;
  for (Loop *L : LI.getLoopsInPreorder()) {
    if (!L->isInnermost() || !L->getLoopLatch() || findStringMetadataForLoop(L, "llvm.loop.interleave.count"))
      continue;
    unsigned CondBr = 0;
    for (BasicBlock *BB : L->blocks())
      if (auto *Br = dyn_cast<BranchInst>(BB->getTerminator()))
        if (Br->isConditional() && BB != L->getLoopLatch())
          ++CondBr;
    if (!CondBr)
      continue;
    if (APTrace)
      errs() << "apara-branch-ic1 " << Fn.getName() << " " << L->getHeader()->getName() << ": " << CondBr
             << " conditional branch(es) inside -> interleave 1\n";
    addStringMetadataToLoop(L, "llvm.loop.interleave.count", 1);
    Changed = true;
  }
  return Changed ? PreservedAnalyses::none() : PreservedAnalyses::all();
}
