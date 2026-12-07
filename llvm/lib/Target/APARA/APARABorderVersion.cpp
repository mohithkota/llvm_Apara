//===-- APARABorderVersion.cpp - outer-body versioning by counter range ----===//
// EXPERIMENT (2026-11-23, opt-in -apara-border-version). Index-set splitting in its "predict, check, fall back" form
// (Wolfe; GCC -fsplit-loops; LLVM LoopVersioning's guard-and-clone idea), for conditions that LLVM's IRCE /
// LoopBoundSplit / unswitch cannot handle because they depend on OUTER counters and on INNER counters at once, e.g.
// the padding checks of a convolution:   for x: for f: for k: { ix = x + k - 1; if (ix < 0 || ix >= W) continue; ... }
//
// For a loop L (header H) the pass looks at the conditional branches strictly inside L that are not loop exits.
// A condition (an icmp, or an and / or tree of icmps) qualifies when each compared value is, by SCEV, an affine
// function of (a) counters of loops nested inside L, whose ranges are known from their trip counts, and (b) values
// fixed during one iteration of L (L's own counter, outer counters, loop-invariant values). Its extremes over every
// inner iteration are then expressions of (b) only, so at the top of each L iteration the pass computes
//     G = for every qualifying icmp: "it has the same value V for every inner iteration"
// (signed / unsigned min-max of the affine form; inner recurrences must not wrap: nsw / nuw).
// Transform:  H: phis; br G, Fast, Slow.   Slow = the original body.   Fast = a clone of the body in which each such
// icmp is replaced by its constant V (legal: G proved it). The clone is cleaned up later in the pipeline (the
// branches fold; inner loops become single-block, so unrolling, the vectorisers, $dot and the pipeliner apply).
// V (the direction specialised): the value at the midpoint of every loop's iteration range (constant trip counts);
// a leaf without a constant midpoint is left alone.
// L is chosen as the OUTERMOST loop whose guard holds at that midpoint (deeper = guard runs more often).
// Cost (APARA model): the guard is ~2 instructions per icmp + 1 branch per L iteration; the clone removes, per L
// iteration, every execution of the specialised branches inside L (a taken / not-taken branch closes a bundle on
// APARA, so each costs at least one bundle). Applied when removed branch executions per L iteration exceed the guard's
// bundles, and the body fits one eighth of IMEM (4096 words / 8) so the clone cannot crowd the image.
#include "APARAFacts.h"
#include "APARA.h"
#include "APARAVaStart.h"
#include "llvm/Analysis/AssumptionCache.h"
#include "llvm/Analysis/LoopInfo.h"
#include "llvm/Analysis/ScalarEvolution.h"
#include "llvm/Analysis/ScalarEvolutionExpressions.h"
#include "llvm/Analysis/ValueTracking.h"
#include "llvm/IR/Dominators.h"
#include "llvm/IR/IRBuilder.h"
#include "llvm/IR/MDBuilder.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/IntrinsicInst.h"
#include "llvm/IR/PatternMatch.h"
#include "llvm/IR/Verifier.h"
#include "llvm/Support/CommandLine.h"
#include <functional>
#include "llvm/Support/raw_ostream.h"
#include "llvm/Transforms/Utils/BasicBlockUtils.h"
#include "llvm/Transforms/Utils/Cloning.h"
#include "llvm/Transforms/Utils/LCSSA.h"
#include "llvm/Transforms/Utils/LoopUtils.h"
#include "llvm/Transforms/Utils/Local.h"
#include "llvm/Transforms/Utils/LoopSimplify.h"
#include "llvm/Transforms/Utils/LoopConstrainer.h"
#include "llvm/Transforms/Utils/ScalarEvolutionExpander.h"
#include "llvm/Transforms/Utils/ValueMapper.h"
using namespace llvm;
using namespace llvm::PatternMatch;
namespace llvm { extern cl::opt<unsigned> APARAUnrollThreshold; extern cl::opt<unsigned> APARAImemGuard; }

cl::opt<bool> llvm::APARABorderVersion("apara-border-version", cl::init(false),
    cl::desc("APARA experiment: version a loop body by a counter-range guard so border / padding checks disappear "
             "from the common case (APARABorderVersion.cpp)"));
static cl::opt<bool> BVClamps("apara-border-version-clamps", cl::init(false),
    cl::desc("APARA experiment: also specialise clamped loop bounds (min / max / saturating subtract / select feeding "
             "an inner loop's trip count). Off: measured mixed on the stress set (8 faster / 9 slower): LLVM has "
             "already partly unrolled the variable-trip loops before this pass runs, so the fast copy holds the "
             "leftovers -- needs an earlier placement"));
static cl::opt<bool> BVSymbolic("apara-border-version-symbolic", cl::init(false),
    cl::desc("APARA experiment: border versioning also with run-time sizes. The direction to specialise is taken as if "
             "every run-time size were large compared with the kernel offsets (value -apara-border-version-assume); "
             "correctness never depends on it: the guard is checked at run time"));
static cl::opt<unsigned> BVAssume("apara-border-version-assume", cl::init(1024),
    cl::desc("APARA: value assumed for a run-time size when choosing the direction (not for correctness)"));
static cl::opt<bool> BVSplit("apara-border-split", cl::init(false),
    cl::desc("APARA experiment: when a border guard depends only on the loop's own counter and on values fixed for the "
             "whole loop, split the loop into border / check-free interior / border loops (LLVM's LoopConstrainer, the "
             "engine behind IRCE) instead of testing the guard on every iteration"));
static cl::opt<bool> BVBoundGuard("apara-border-bound-guard", cl::init(false),
    cl::desc("APARA experiment (step 2b, NOT ready: the guarded bound is still refused and the loop copy trips the "
             "vectoriser on p013): guard a run-time loop bound before the loop, untouched copy for the rest"));
static cl::opt<bool> BVNoFactFold("apara-border-split-no-fact-fold", cl::init(false),
    cl::desc("APARA: after a split, do NOT fold the main loop's other tests decided by the guard's fixed part "
             "(fix A, 2026-11-27; off switch for gating / what-if only)"));
// fix B is OFF by default (2026-11-27 fix set r1): dropping split-only leaves cost fa004 ceil max-pool x1.218 and
// fc022 im2col x1.105 to save m021 x1.052 -- the same stride-2 pattern gains in one program and loses in another, so
// the rule is wrong; m021 stays an open cost-model item. -apara-border-split-no-invariant-keep=false turns it on.
static cl::opt<bool> BVNoInvKeep("apara-border-split-no-invariant-keep", cl::init(true),
    cl::desc("APARA: do NOT keep (refuse to version) a loop whose guard uses fixed-for-the-loop tests when the split "
             "is not possible (fix B, 2026-11-27; off switch for gating / what-if only)"));
static cl::opt<bool> BVNoImemOff("apara-border-split-no-imem-guard", cl::init(false),
    cl::desc("APARA: keep splitting at R1 IMEM guard levels >= 1 (fix C, 2026-11-27; off switch for gating only)"));
// m021 (2026-11-27): a branch leaf was counted where its compare sits (once per L iteration) although the branches
// that use it run in inner loops (8x per row in m021): the loop owning the test said keep, an inner loop then took the
// test as a split-only leaf and the outer loop versioned again on that copy (nested guards on one test, +208 ticks)
static cl::opt<bool> BVUserExecs("apara-border-user-execs", cl::init(false), cl::Hidden,
    cl::desc("count a branch leaf by the executions of the branches that use it, not of its compare"));
// m021 (2026-11-27): an enclosing loop took the guard branch of an inner versioning as a new leaf and versioned
// again on the same test (nested guards: the slow copy kept a per-row guard already decided, +208 ticks)
static cl::opt<bool> BVNoGuardLeaf("apara-border-no-guard-leaf", cl::init(false), cl::Hidden,
    cl::desc("never take the guard branch of an earlier versioning as a leaf of an enclosing loop"));
// m021 / m015 (2026-11-27): candidates were taken outermost first; with honest branch-leaf counts an outer row loop
// took the clone budget an inner loop (more saved tests) needed. Best-first: score = saved executions over the whole
// function (fraction x removed/iter x iterations of L) minus guard executions; the best candidate is versioned first.
static cl::opt<bool> BVBestFirst("apara-border-best-first", cl::init(false), cl::Hidden,
    cl::desc("version the candidate loop with the largest total saving first (not the outermost)"));
static cl::opt<bool> BVTrace("apara-border-version-trace", cl::init(false),
    cl::desc("APARA: print every border-versioning decision"));
// fix C (2026-11-27, graded after fix set r2): level 1-2 stop the split only (splitLoop / splitFeasible; g030 fits at 2 with its versioning: 73,781 vs 93,313 without); level >= 3: the pass behaves exactly as without
// -apara-border-split (no split AND no versioning on leaves that only pay with a split): fb006 still overflowed when
// only the split itself was stopped. Programs that fit never see a guard level.
static bool splitOn() { return BVSplit && !(APARAImemGuard >= 3 && !BVNoImemOff); }

namespace {
struct Range {
  const SCEV *Min = nullptr, *Max = nullptr;
};

struct Leaf {
  ICmpInst *Cmp;
  bool V;                         // value specialised in the fast copy
  const SCEV *Lo, *Hi;            // extremes of the compared side that varies (other side invariant)
  bool VaryLHS;
  const SCEV *Other;
  uint64_t Execs;                 // estimated executions per L iteration
  // range-check form (InstCombine's `x < lo || x >= hi` -> `x - lo u< hi - lo`): the icmp is true iff X is
  // inside [IA, IB] (Inside) or outside it; XLo / XHi are X's signed extremes; VIn = the fast copy has X inside
  bool Interval = false, TrueInside = false, VIn = false;
  bool Invariant = false;         // fixed for the whole loop L (a row test inside a column loop): -apara-border-split
  bool SplitOnly = false;         // accepted only because -apara-border-split is on (fixed for L, mask form, compare
                                  // outside L): worth versioning on only when the split follows (fix B, 2026-11-27)
  APInt IA, IB;
  const SCEV *XLo = nullptr, *XHi = nullptr;
};

class Versioner {
  Function &F;
  LoopInfo &LI;
  ScalarEvolution &SE;

public:
  Versioner(Function &F, LoopInfo &LI, ScalarEvolution &SE) : F(F), LI(LI), SE(SE) {}

  static bool inside(const Loop *M, const Loop *L) { return M != L && L->contains(M); }

  // constant trip count (backedge-taken count + 1) of M, or 0
  uint64_t constTrips(const Loop *M) {
    const SCEV *B = SE.getBackedgeTakenCount(M);
    if (auto *C = dyn_cast<SCEVConstant>(B))
      if (C->getAPInt().getActiveBits() < 32)
        return C->getAPInt().getZExtValue() + 1;
    return 0;
  }

  // no-wrap proof when SCEV lost the flag (InstCombine's range-check rewrite drops nsw): every operand's range
  // (SCEV's signed / unsigned range, which uses the trip counts) summed in wide arithmetic stays inside the type;
  // for an affine recurrence: start range + step x maximum backedge-taken count
  bool provenNoWrap(const SCEV *S, bool Sig) {
    unsigned W = SE.getTypeSizeInBits(S->getType());
    if (W > 64)
      return false;
    auto Lim = [&](APInt Lo, APInt Hi) {
      APInt TMin = Sig ? APInt::getSignedMinValue(W).sext(W + 66) : APInt(W + 66, 0);
      APInt TMax = Sig ? APInt::getSignedMaxValue(W).sext(W + 66) : APInt::getMaxValue(W).zext(W + 66);
      return Lo.sge(TMin) && Hi.sle(TMax);
    };
    auto Ext = [&](const APInt &V) { return Sig ? V.sext(W + 66) : V.zext(W + 66); };
    auto R = [&](const SCEV *X) { return Sig ? SE.getSignedRange(X) : SE.getUnsignedRange(X); };
    if (auto *A = dyn_cast<SCEVAddRecExpr>(S)) {
      auto *Step = dyn_cast<SCEVConstant>(A->getStepRecurrence(SE));
      APInt MaxB = SE.getConstantMaxBackedgeTakenCount(A->getLoop())->isZero() ? APInt(W, 0) : APInt(W, 0);
      const SCEV *MB = SE.getConstantMaxBackedgeTakenCount(A->getLoop());
      auto *MBC = dyn_cast<SCEVConstant>(MB);
      if (!Step || !MBC || !A->isAffine() || MBC->getAPInt().getActiveBits() > 32)
        return false;
      ConstantRange SR = R(A->getStart());
      if (SR.isFullSet() || SR.isWrappedSet() || (Sig && SR.isSignWrappedSet()))
        return false;
      APInt Span = Step->getAPInt().sext(W + 66) * MBC->getAPInt().zext(W + 66);
      APInt Lo = Ext(Sig ? SR.getSignedMin() : SR.getUnsignedMin()), Hi = Ext(Sig ? SR.getSignedMax() : SR.getUnsignedMax());
      (void)MaxB;
      if (Span.isNegative()) Lo += Span; else Hi += Span;
      return Lim(Lo, Hi);
    }
    if (auto *A = dyn_cast<SCEVAddExpr>(S)) {
      APInt Lo(W + 66, 0), Hi(W + 66, 0);
      for (const SCEV *Op : A->operands()) {
        ConstantRange OR = R(Op);
        if (OR.isFullSet() || OR.isWrappedSet() || (Sig && OR.isSignWrappedSet()))
          return false;
        Lo += Ext(Sig ? OR.getSignedMin() : OR.getUnsignedMin());
        Hi += Ext(Sig ? OR.getSignedMax() : OR.getUnsignedMax());
      }
      return Lim(Lo, Hi);
    }
    return false;
  }

  // trip count used for CHOOSING (midpoint / fraction): constant, or with -apara-border-version-symbolic the
  // backedge-taken count evaluated with every run-time size at its assumed value
  uint64_t chooseTrips(const Loop *M) {
    if (uint64_t T = constTrips(M))
      return T;
    if (!BVSymbolic)
      return 0;
    const SCEV *B = SE.getBackedgeTakenCount(M);
    if (isa<SCEVCouldNotCompute>(B))
      return 0;
    auto V = mid(B);
    if (!V || V->isNegative() || V->getActiveBits() > 30)
      return 0;
    return V->getZExtValue() + 1;
  }

  // range of S over every iteration of the loops nested inside L; the result only uses values fixed during one
  // iteration of L. Signed (Sig) or unsigned order.
  bool range(const SCEV *S, const Loop *L, bool Sig, Range &R, int Depth = 0) {
    if (Depth > 12)
      return false;
    bool VariesInside = false;
    for (const Loop *M : L->getLoopsInPreorder())
      if (M != L && !SE.isLoopInvariant(S, M)) {
        VariesInside = true;
        break;
      }
    if (!VariesInside) {
      R.Min = R.Max = S;
      return true;
    }
    if (auto *A = dyn_cast<SCEVAddRecExpr>(S)) {
      const Loop *M = A->getLoop();
      if (!inside(M, L) || !A->isAffine())
        return false;
      if (Sig ? !A->hasNoSignedWrap() && !provenNoWrap(A, true) : !A->hasNoUnsignedWrap() && !provenNoWrap(A, false))
        return false;
      const SCEV *BTC = SE.getBackedgeTakenCount(M);
      if (isa<SCEVCouldNotCompute>(BTC) || !SE.isLoopInvariant(BTC, L))
        return false;
      for (const Loop *K : L->getLoopsInPreorder())        // the trip count must not depend on inner counters
        if (K != L && !SE.isLoopInvariant(BTC, K))
          return false;
      auto *Step = dyn_cast<SCEVConstant>(A->getStepRecurrence(SE));
      if (!Step)
        return false;
      Range St;
      if (!range(A->getStart(), L, Sig, St, Depth + 1))
        return false;
      Type *Ty = A->getType();
      const SCEV *Span = SE.getMulExpr(SE.getTruncateOrZeroExtend(BTC, Ty), Step);
      if (Step->getAPInt().isNegative()) {
        R.Min = SE.getAddExpr(St.Min, Span);
        R.Max = St.Max;
      } else {
        R.Min = St.Min;
        R.Max = SE.getAddExpr(St.Max, Span);
      }
      return true;
    }
    if (auto *A = dyn_cast<SCEVAddExpr>(S)) {
      if (!(Sig ? A->hasNoSignedWrap() : A->hasNoUnsignedWrap()) && !provenNoWrap(A, Sig))
        return false;
      Range Acc;
      for (const SCEV *Op : A->operands()) {
        Range O;
        if (!range(Op, L, Sig, O, Depth + 1))
          return false;
        Acc.Min = Acc.Min ? SE.getAddExpr(Acc.Min, O.Min) : O.Min;
        Acc.Max = Acc.Max ? SE.getAddExpr(Acc.Max, O.Max) : O.Max;
      }
      R = Acc;
      return true;
    }
    if (auto *M = dyn_cast<SCEVMulExpr>(S)) {
      if (M->getNumOperands() != 2 || !(Sig ? M->hasNoSignedWrap() : M->hasNoUnsignedWrap()))
        return false;
      auto *C = dyn_cast<SCEVConstant>(M->getOperand(0));
      Range O;
      if (!C || !range(M->getOperand(1), L, Sig, O, Depth + 1))
        return false;
      if (C->getAPInt().isNegative()) {
        if (!Sig)
          return false;
        R.Min = SE.getMulExpr(C, O.Max);
        R.Max = SE.getMulExpr(C, O.Min);
      } else {
        R.Min = SE.getMulExpr(C, O.Min);
        R.Max = SE.getMulExpr(C, O.Max);
      }
      return true;
    }
    if (auto *X = dyn_cast<SCEVSignExtendExpr>(S)) {
      Range O;
      if (!Sig || !range(X->getOperand(), L, true, O, Depth + 1))
        return false;
      R.Min = SE.getSignExtendExpr(O.Min, X->getType());
      R.Max = SE.getSignExtendExpr(O.Max, X->getType());
      return true;
    }
    if (auto *X = dyn_cast<SCEVTruncateExpr>(S)) {
      // valid when the wide value always fits the narrow type (proven range), so truncation keeps order
      unsigned NW = SE.getTypeSizeInBits(X->getType());
      ConstantRange WR = Sig ? SE.getSignedRange(X->getOperand()) : SE.getUnsignedRange(X->getOperand());
      unsigned WW = WR.getBitWidth();
      ConstantRange Fit = Sig ? ConstantRange(APInt::getSignedMinValue(NW).sext(WW), APInt::getSignedMaxValue(NW).sext(WW) + 1)
                              : ConstantRange(APInt(WW, 0), APInt::getMaxValue(NW).zext(WW) + 1);
      Range O;
      if (!Fit.contains(WR) || !range(X->getOperand(), L, Sig, O, Depth + 1))
        return false;
      R.Min = SE.getTruncateExpr(O.Min, X->getType());
      R.Max = SE.getTruncateExpr(O.Max, X->getType());
      return true;
    }
    if (auto *X = dyn_cast<SCEVZeroExtendExpr>(S)) {
      Range O;
      if (!range(X->getOperand(), L, false, O, Depth + 1))
        return false;
      R.Min = SE.getZeroExtendExpr(O.Min, X->getType());
      R.Max = SE.getZeroExtendExpr(O.Max, X->getType());
      return true;
    }
    return false;
  }

  // value of S when every loop counter sits at the midpoint of its iteration range (constant trip counts only)
  std::optional<APInt> mid(const SCEV *S, int Depth = 0) {
    if (Depth > 16)
      return std::nullopt;
    if (auto *C = dyn_cast<SCEVConstant>(S))
      return C->getAPInt();
    if (auto *U = dyn_cast<SCEVUnknown>(S)) {           // a run-time size, defined outside every loop
      if (!BVSymbolic || !U->getType()->isIntegerTy())
        return std::nullopt;
      if (auto *I = dyn_cast<Instruction>(U->getValue()))
        if (LI.getLoopFor(I->getParent()))
          return std::nullopt;
      if (!isa<Instruction>(U->getValue()) && !isa<Argument>(U->getValue()))
        return std::nullopt;
      return APInt(SE.getTypeSizeInBits(U->getType()), BVAssume);
    }
    if (auto *A = dyn_cast<SCEVAddRecExpr>(S)) {
      uint64_t T = chooseTrips(A->getLoop());
      auto St = mid(A->getStart(), Depth + 1);
      auto *Step = dyn_cast<SCEVConstant>(A->getStepRecurrence(SE));
      if (!T || !St || !Step || !A->isAffine())
        return std::nullopt;
      uint64_t K = (T - 1) / 2;
      if (At) {
        auto It = At->find(A->getLoop());
        if (It != At->end())
          K = It->second;
      }
      return *St + Step->getAPInt() * APInt(St->getBitWidth(), K);
    }
    if (auto *A = dyn_cast<SCEVAddExpr>(S)) {
      std::optional<APInt> Acc;
      for (const SCEV *Op : A->operands()) {
        auto V = mid(Op, Depth + 1);
        if (!V)
          return std::nullopt;
        Acc = Acc ? *Acc + *V : *V;
      }
      return Acc;
    }
    if (auto *M = dyn_cast<SCEVMulExpr>(S)) {
      std::optional<APInt> Acc;
      for (const SCEV *Op : M->operands()) {
        auto V = mid(Op, Depth + 1);
        if (!V)
          return std::nullopt;
        Acc = Acc ? *Acc * *V : *V;
      }
      return Acc;
    }
    if (auto *X = dyn_cast<SCEVMinMaxExpr>(S)) {
      std::optional<APInt> Acc;
      for (const SCEV *Op : X->operands()) {
        auto V = mid(Op, Depth + 1);
        if (!V)
          return std::nullopt;
        if (!Acc) { Acc = *V; continue; }
        switch (X->getSCEVType()) {
        case scSMaxExpr: if (V->sgt(*Acc)) Acc = *V; break;
        case scSMinExpr: if (V->slt(*Acc)) Acc = *V; break;
        case scUMaxExpr: if (V->ugt(*Acc)) Acc = *V; break;
        default: if (V->ult(*Acc)) Acc = *V; break;
        }
      }
      return Acc;
    }
    if (auto *X = dyn_cast<SCEVSignExtendExpr>(S)) {
      auto V = mid(X->getOperand(), Depth + 1);
      return V ? std::optional<APInt>(V->sext(SE.getTypeSizeInBits(X->getType()))) : std::nullopt;
    }
    if (auto *X = dyn_cast<SCEVZeroExtendExpr>(S)) {
      auto V = mid(X->getOperand(), Depth + 1);
      return V ? std::optional<APInt>(V->zext(SE.getTypeSizeInBits(X->getType()))) : std::nullopt;
    }
    if (auto *X = dyn_cast<SCEVTruncateExpr>(S)) {
      auto V = mid(X->getOperand(), Depth + 1);
      return V ? std::optional<APInt>(V->trunc(SE.getTypeSizeInBits(X->getType()))) : std::nullopt;
    }
    return std::nullopt;
  }

  // value of S with chosen iteration indices for some loops (others at their midpoint)
  DenseMap<const Loop *, uint64_t> *At = nullptr;
  std::optional<APInt> evalAt(const SCEV *S, DenseMap<const Loop *, uint64_t> &Idx) {
    At = &Idx;
    auto R = mid(S);
    At = nullptr;
    return R;
  }

  // fraction of the iterations of L and its enclosing loops (constant trip counts; a grid of at most 16 points per
  // loop, 3 loops deep) at which every leaf's guard holds; std::nullopt if not countable
  std::optional<double> guardFraction(const Loop *L, ArrayRef<Leaf> Leaves) {
    SmallVector<const Loop *, 4> Chain;
    for (const Loop *P = L; P; P = P->getParentLoop())
      Chain.push_back(P);
    if (Chain.size() > 3)
      Chain.resize(3);
    SmallVector<SmallVector<uint64_t, 16>, 4> Pts;
    for (const Loop *P : Chain) {
      uint64_t T = chooseTrips(P);
      if (!T) {
        if (BVTrace)
          errs() << "    fraction: no constant trip count for " << P->getHeader()->getName() << " (btc "
                 << *SE.getBackedgeTakenCount(P) << ")\n";
        return std::nullopt;
      }
      SmallVector<uint64_t, 16> V;
      uint64_t N = std::min<uint64_t>(T, 16);
      for (uint64_t K = 0; K < N; ++K)
        V.push_back(N == T ? K : K * (T - 1) / (N - 1));
      Pts.push_back(V);
    }
    uint64_t Tot = 0, Hit = 0;
    DenseMap<const Loop *, uint64_t> Idx;
    std::function<bool(unsigned)> Rec = [&](unsigned D) -> bool {
      if (D == Chain.size()) {
        ++Tot;
        bool All = true;
        for (const Leaf &Lf : Leaves) {
          if (Lf.Interval) {
            auto Lo = evalAt(Lf.XLo, Idx), Hi = evalAt(Lf.XHi, Idx);
            if (!Lo || !Hi) return false;
            bool In = Lo->sge(Lf.IA) && Hi->sle(Lf.IB), Out = Hi->slt(Lf.IA) || Lo->sgt(Lf.IB);
            All &= Lf.VIn ? In : Out;
          } else {
            auto Lo = evalAt(Lf.Lo, Idx), Hi = evalAt(Lf.Hi, Idx), O = evalAt(Lf.Other, Idx);
            if (!Lo || !Hi || !O) return false;
            CmpInst::Predicate P = Lf.Cmp->getPredicate();
            bool A = Lf.VaryLHS ? evalPred(P, *Lo, *O) : evalPred(P, *O, *Lo);
            bool B = Lf.VaryLHS ? evalPred(P, *Hi, *O) : evalPred(P, *O, *Hi);
            All &= (A == Lf.V) && (B == Lf.V);
          }
        }
        Hit += All;
        return true;
      }
      for (uint64_t K : Pts[D]) {
        Idx[Chain[D]] = K;
        if (!Rec(D + 1))
          return false;
      }
      return true;
    };
    if (!Rec(0) || !Tot)
      return std::nullopt;
    return double(Hit) / double(Tot);
  }

  static bool evalPred(CmpInst::Predicate P, const APInt &A, const APInt &B) {
    return ICmpInst::compare(A, B, P);
  }

  // executions of block BB per iteration of L (product of constant trip counts of the loops between; 2 if unknown)
  uint64_t execs(BasicBlock *BB, const Loop *L) {
    uint64_t N = 1;
    for (Loop *M = LI.getLoopFor(BB); M && M != L; M = M->getParentLoop()) {
      uint64_t T = constTrips(M);
      N = std::min<uint64_t>(N * (T ? T : 2), 1u << 20);
    }
    return N;
  }

  // a leaf icmp: one side invariant during the inner iterations, the other affine with a known range;
  // V from the midpoint; the guard needs the varying side's extreme on the right side of the other
  bool analyseLeaf(ICmpInst *C, const Loop *L, Leaf &Out) {
    auto No = [&](const char *Why) { if (BVTrace) { errs() << "  apara-border reject " << L->getHeader()->getName() << ": " << Why << " : "; C->print(errs()); errs() << "\n"; } return false; };
    if (!C->getOperand(0)->getType()->isIntegerTy() || !SE.isSCEVable(C->getOperand(0)->getType()))
      return No("not integer");
    if (C->isEquality()) {
      // x == K / x != K (LLVM turns `x - 1 >= 0` into `x != 0`, `x + 1 < W` into `x != W - 1`): membership of the
      // one-value interval [K, K]
      if (!isa<ConstantInt>(C->getOperand(1)))
        return No("equality with a non-constant");
      return analyseInterval(C, L, Out);
    }
    if (!C->isSigned() && isa<ConstantInt>(C->getOperand(1)))
      return analyseInterval(C, L, Out);
    Loop *CL = LI.getLoopFor(C->getParent());
    const SCEV *A = SE.getSCEVAtScope(C->getOperand(0), CL), *B = SE.getSCEVAtScope(C->getOperand(1), CL);
    bool Sig = C->isSigned();
    Range RA, RB;
    if (!range(A, L, Sig, RA) || !range(B, L, Sig, RB))
      return No("no range");
    bool AVar = RA.Min != RA.Max, BVar = RB.Min != RB.Max;
    if (AVar && BVar)
      return No("both varying");
    if (!AVar && !BVar && SE.isLoopInvariant(A, L) && SE.isLoopInvariant(B, L))
      if (!splitOn())
        return No("invariant in L (unswitching)");        // fixed for the whole loop: not ours
      else
        Out.Invariant = true;                              // -apara-border-split: the row test, once per row
    if (!AVar && !BVar)
      AVar = true;                                         // fixed per L iteration: guard = the compare itself
    // the fixed side and the extremes must be computable at the top of L: no inner-loop values left
    for (const SCEV *X : {RA.Min, RA.Max, RB.Min, RB.Max})
      for (const Loop *K : L->getLoopsInPreorder())
        if (K != L && !SE.isLoopInvariant(X, K))
          return No("extreme uses inner value");
    // V at the midpoint of all counters
    auto MA = mid(A), MB = mid(B);
    if (!MA || !MB)
      return No("no midpoint");
    bool V = evalPred(C->getPredicate(), *MA, *MB);
    Out.Cmp = C;
    Out.V = V;
    Out.VaryLHS = AVar;
    Out.Lo = AVar ? RA.Min : RB.Min;
    Out.Hi = AVar ? RA.Max : RB.Max;
    Out.Other = AVar ? B : A;
    // the guard must also hold at the midpoint (else it is almost never true at this L)
    auto ML = mid(Out.Lo), MH = mid(Out.Hi), MO = mid(Out.Other);
    if (!ML || !MH || !MO)
      return No("no midpoint for guard");
    CmpInst::Predicate P = C->getPredicate();
    bool Ok = AVar ? (evalPred(P, *ML, *MO) == V && evalPred(P, *MH, *MO) == V)
                   : (evalPred(P, *MO, *ML) == V && evalPred(P, *MO, *MH) == V);
    if (!Ok)
      return No("guard false at midpoint");
    Out.Execs = execs(C->getParent(), L);
    return true;
  }

  // unsigned compare of (X + C1) with a constant C2 -> signed interval membership of X
  bool analyseInterval(ICmpInst *C, const Loop *L, Leaf &Out) {
    auto No = [&](const char *Why) { if (BVTrace) { errs() << "  apara-border reject " << L->getHeader()->getName() << ": interval: " << Why << " : "; C->print(errs()); errs() << "\n"; } return false; };
    unsigned W = C->getOperand(0)->getType()->getIntegerBitWidth();
    APInt C2 = cast<ConstantInt>(C->getOperand(1))->getValue();
    CmpInst::Predicate P = C->getPredicate();
    bool Neg = false;                                  // normalise to  u < C2  (possibly negated)
    Value *Op0 = C->getOperand(0);
    // step 2 (2026-11-26, -apara-border-split): InstCombine writes `x < 2^k` (x unsigned) as `(x & ~(2^k-1)) == 0`
    // (dm001: `(iv & 0xFFFFFFF0) == 0` = column < 16): read it as  x u< 2^k
    if (splitOn() && (P == ICmpInst::ICMP_EQ || P == ICmpInst::ICMP_NE) && C2.isZero())
      if (auto *A = dyn_cast<BinaryOperator>(Op0))
        if (A->getOpcode() == Instruction::And)
          if (auto *M = dyn_cast<ConstantInt>(A->getOperand(1))) {
            // M = ones in bits [k, n): (x & M) == 0  <=>  (x mod 2^n) u< 2^k  <=>  x u< 2^k when x u< 2^n
            const APInt &MV = M->getValue();
            unsigned k = MV.countr_zero(), n = MV.getBitWidth() - MV.countl_zero();
            bool Run = !MV.isZero() && MV.lshr(k).isMask(n - k);
            bool Fits = n == MV.getBitWidth() ||
                        SE.getUnsignedRange(SE.getSCEV(A->getOperand(0))).getUnsignedMax().ult(
                            APInt::getOneBitSet(MV.getBitWidth(), n));
            if (Run && Fits && k > 0) {
              Op0 = A->getOperand(0);
              C2 = APInt::getOneBitSet(MV.getBitWidth(), k);
              P = P == ICmpInst::ICMP_EQ ? ICmpInst::ICMP_ULT : ICmpInst::ICMP_UGE;
            }
          }
    if (P == ICmpInst::ICMP_EQ || P == ICmpInst::ICMP_NE) {
      // X == K  <=>  (X - K) u< 1
      const SCEV *X0 = SE.getSCEV(C->getOperand(0));
      APInt K = C2;
      Range R;
      if (!range(X0, L, /*Sig=*/true, R)) return No("eq: no signed range");
      for (const SCEV *Y : {R.Min, R.Max})
        for (const Loop *Q : L->getLoopsInPreorder())
          if (Q != L && !SE.isLoopInvariant(Y, Q)) return No("eq: extreme uses inner value");
      bool InvL = R.Min == R.Max && SE.isLoopInvariant(X0, L);
      if (InvL && !splitOn()) return No("eq: invariant in L (unswitching)");
      auto MX = mid(X0), ML = mid(R.Min), MH = mid(R.Max);
      if (!MX || !ML || !MH) return No("eq: no midpoint");
      APInt KS = K.sextOrTrunc(MX->getBitWidth());
      bool MidIn = *MX == KS;
      bool AllIn = *ML == KS && *MH == KS, AllOut = MH->slt(KS) || ML->sgt(KS);
      if (MidIn ? !AllIn : !AllOut) return No("eq: guard false at midpoint");
      Out.Cmp = C; Out.Interval = true; Out.TrueInside = (P == ICmpInst::ICMP_EQ); Out.VIn = MidIn;
      Out.V = MidIn == Out.TrueInside; Out.IA = KS; Out.IB = KS; Out.XLo = R.Min; Out.XHi = R.Max;
      Out.Lo = R.Min; Out.Hi = R.Max; Out.Other = R.Min; Out.VaryLHS = true;
      Out.Execs = execs(C->getParent(), L);
      Out.Invariant = InvL;
      return true;
    }
    if (P == ICmpInst::ICMP_ULE) {
      if (C2.isMaxValue()) return No("ule max");
      C2 += 1;
    } else if (P == ICmpInst::ICMP_UGT) {
      if (C2.isMaxValue()) return No("ugt max");
      C2 += 1; Neg = true;
    } else if (P == ICmpInst::ICMP_UGE) {
      Neg = true;
    } else if (P != ICmpInst::ICMP_ULT)
      return No("predicate");
    const SCEV *U = SE.getSCEV(Op0), *X = U;
    APInt C1(W, 0);
    if (auto *A = dyn_cast<SCEVAddExpr>(U))
      if (A->getNumOperands() == 2)
        if (auto *K = dyn_cast<SCEVConstant>(A->getOperand(0))) {
          C1 = K->getAPInt();
          X = A->getOperand(1);
        }
    if (C2.isZero()) return No("empty");
    // true set: X in [S, S + C2 - 1] (mod 2^W), S = -C1
    APInt S = -C1, E = S + (C2 - 1);
    bool TrueInside;
    APInt IA(W, 0), IB(W, 0);
    if (S.sle(E)) {                                    // no signed wrap: true iff X in [S, E]
      TrueInside = true; IA = S; IB = E;
    } else {                                           // wraps: false iff X in [E + 1, S - 1]
      TrueInside = false; IA = E + 1; IB = S - 1;
      if (IA.sgt(IB)) return No("interval");
    }
    if (Neg) TrueInside = !TrueInside;
    Range R;
    if (!range(X, L, /*Sig=*/true, R)) { if (BVTrace) errs() << "    X = " << *X << "\n"; return No("no signed range"); }
    bool InvL = R.Min == R.Max && SE.isLoopInvariant(X, L);
    if (InvL && !splitOn()) return No("invariant in L (unswitching)");
    for (const SCEV *Y : {R.Min, R.Max})
      for (const Loop *K : L->getLoopsInPreorder())
        if (K != L && !SE.isLoopInvariant(Y, K)) return No("extreme uses inner value");
    auto MX = mid(X), ML = mid(R.Min), MH = mid(R.Max);
    if (!MX || !ML || !MH) return No("no midpoint");
    bool MidIn = MX->sge(IA) && MX->sle(IB);
    bool AllIn = ML->sge(IA) && MH->sle(IB), AllOut = MH->slt(IA) || ML->sgt(IB);
    if (MidIn ? !AllIn : !AllOut) return No("guard false at midpoint");
    Out.Cmp = C;
    Out.Interval = true;
    Out.TrueInside = TrueInside;
    Out.VIn = MidIn;
    Out.V = MidIn == TrueInside;
    Out.IA = IA; Out.IB = IB; Out.XLo = R.Min; Out.XHi = R.Max;
    Out.Lo = R.Min; Out.Hi = R.Max; Out.Other = R.Min; Out.VaryLHS = true;
    Out.Execs = execs(C->getParent(), L);
    Out.Invariant = InvL;
    return true;
  }

  void leavesOf(Value *Cond, SmallVectorImpl<ICmpInst *> &Out, int Depth = 0) {
    if (Depth > 8)
      return;
    if (auto *C = dyn_cast<ICmpInst>(Cond)) {
      Out.push_back(C);
      return;
    }
    Value *X, *Y;
    if (match(Cond, m_LogicalAnd(m_Value(X), m_Value(Y))) || match(Cond, m_LogicalOr(m_Value(X), m_Value(Y)))) {
      leavesOf(X, Out, Depth + 1);
      leavesOf(Y, Out, Depth + 1);
    }    else if (splitOn() && match(Cond, m_Not(m_Value(X))))
      leavesOf(X, Out, Depth + 1);
  }

  bool isLoopExit(BasicBlock *BB) {
    for (Loop *M = LI.getLoopFor(BB); M; M = M->getParentLoop())
      if (M->isLoopExiting(BB))
        return true;
    return false;
  }

  // clamps: min / max / saturating subtract decided by a compare; a synthetic icmp placed before the intrinsic
  // stands for the decision (removed again when unused)
  DenseMap<ICmpInst *, IntrinsicInst *> Synth;
  ICmpInst *synthFor(IntrinsicInst *II) {
    CmpInst::Predicate P;
    switch (II->getIntrinsicID()) {
    case Intrinsic::smax: P = ICmpInst::ICMP_SGT; break;
    case Intrinsic::smin: P = ICmpInst::ICMP_SLT; break;
    case Intrinsic::umax: P = ICmpInst::ICMP_UGT; break;
    case Intrinsic::umin: P = ICmpInst::ICMP_ULT; break;
    case Intrinsic::usub_sat: P = ICmpInst::ICMP_UGT; break;
    default: return nullptr;
    }
    if (!II->getType()->isIntegerTy())
      return nullptr;
    auto *C = new ICmpInst(II, P, II->getArgOperand(0), II->getArgOperand(1), "bv.clamp");
    Synth[C] = II;
    return C;
  }
  void dropUnusedSynth() {
    for (auto &KV : Synth)
      if (KV.first->use_empty() && KV.first->getParent())
        KV.first->eraseFromParent();
    Synth.clear();
  }
  // executions of the users of a value leaf (a specialised bound turns those inner loops into constant-trip loops)
  uint64_t valueExecs(Instruction *I, const Loop *L) {
    uint64_t N = 0;
    for (User *U : I->users())
      if (auto *UI = dyn_cast<Instruction>(U))
        if (L->contains(UI->getParent()))
          N += execs(UI->getParent(), L);
    // a value that bounds an inner loop: specialised, the loop gets a constant trip count and its back-edges
    // (one bundle each on APARA) can go; credit midpoint trips x entries per L iteration
    const SCEV *V = SE.getSCEV(I);
    for (const Loop *M : L->getLoopsInPreorder()) {
      if (M == L || !M->getLoopPreheader())
        continue;
      const SCEV *B = SE.getBackedgeTakenCount(M);
      if (isa<SCEVCouldNotCompute>(B) || isa<SCEVConstant>(B) || !SCEVExprContains(B, [&](const SCEV *X) { return X == V; }))
        continue;
      auto MB = mid(B);
      uint64_t T = MB && MB->getActiveBits() < 20 ? MB->getZExtValue() + 1 : 2;
      N += T * execs(M->getLoopPreheader(), L);
    }
    return std::max<uint64_t>(N, 1);
  }

  // qualifying leaves for L
  void collect(Loop *L, SmallVectorImpl<Leaf> &Leaves) {
    SmallPtrSet<ICmpInst *, 16> Seen;
    for (BasicBlock *BB : L->blocks()) {
      SmallVector<Instruction *, 8> Vals;
      for (Instruction &I : *BB)
        if (isa<SelectInst>(I) || isa<IntrinsicInst>(I))
          Vals.push_back(&I);
      for (Instruction *I : Vals) {
        SmallVector<ICmpInst *, 4> Cs;
        if (auto *Sel = dyn_cast<SelectInst>(I)) {
          if (!Sel->getType()->isIntegerTy())
            continue;
          leavesOf(Sel->getCondition(), Cs);
        } else if (ICmpInst *C = synthFor(cast<IntrinsicInst>(I)))
          Cs.push_back(C);
        // a value that bounds an inner loop (its SCEV appears in that loop's trip count) is a clamp
        bool Bounds = false;
        if (SE.isSCEVable(I->getType())) {
          const SCEV *V = SE.getSCEV(I);
          for (const Loop *M : L->getLoopsInPreorder()) {
            const SCEV *B = M == L ? nullptr : SE.getBackedgeTakenCount(M);
            if (B && !isa<SCEVCouldNotCompute>(B) && SCEVExprContains(B, [&](const SCEV *X) { return X == V; }))
              Bounds = true;
          }
          if (!Bounds)                                     // trip count not computable: look at the exit compares
            for (User *U : I->users())
              if (auto *UI = dyn_cast<ICmpInst>(U))
                for (User *UU : UI->users())
                  if (auto *Br = dyn_cast<BranchInst>(UU))
                    if (isLoopExit(Br->getParent()))
                      Bounds = true;
        }
        if (Bounds && !BVClamps)
          continue;
        for (ICmpInst *C : Cs) {
          if (!Seen.insert(C).second || (!L->contains(C->getParent()) && !splitOn()))
            continue;
          Leaf Lf;
          if (analyseLeaf(C, L, Lf)) {
            Lf.Execs = valueExecs(I, L);
            Lf.SplitOnly |= !L->contains(C->getParent());   // narrowed: row / mask leaves pay through inner loops too (m015, dm001)
            Leaves.push_back(Lf);
          }
        }
      }
    }
    DenseMap<ICmpInst *, uint64_t> UseExecs;           // per leaf compare: executions of the branches testing it
    if (BVUserExecs)
      for (BasicBlock *BB : L->blocks()) {
        auto *Br = dyn_cast<BranchInst>(BB->getTerminator());
        if (!Br || !Br->isConditional() || isLoopExit(BB))
          continue;
        SmallVector<ICmpInst *, 4> Cs;
        leavesOf(Br->getCondition(), Cs);
        for (ICmpInst *C : Cs)
          UseExecs[C] = std::min<uint64_t>(UseExecs[C] + execs(BB, L), 1u << 20);
      }
    for (BasicBlock *BB : L->blocks()) {
      auto *Br = dyn_cast<BranchInst>(BB->getTerminator());
      if (!Br || !Br->isConditional() || isLoopExit(BB))
        continue;
      if (BVNoGuardLeaf && Br->getMetadata("apara.border.guard"))
        continue;
      SmallVector<ICmpInst *, 4> Cs;
      leavesOf(Br->getCondition(), Cs);
      for (ICmpInst *C : Cs) {
        if (!Seen.insert(C).second || (!L->contains(C->getParent()) && !splitOn()))
          continue;
        Leaf Lf;
        if (analyseLeaf(C, L, Lf)) {
          Lf.SplitOnly |= !L->contains(C->getParent());
          if (BVUserExecs)
            Lf.Execs = std::max(Lf.Execs, UseExecs.lookup(C));
          Leaves.push_back(Lf);
        }
      }
    }
  }

  unsigned bodySize(Loop *L) {
    unsigned N = 0;
    for (BasicBlock *BB : L->blocks())
      N += BB->size();
    return N;
  }

  bool versionOne(Loop *L, ArrayRef<Leaf> Leaves, DominatorTree &DT) {
    BasicBlock *H = L->getHeader(), *Latch = L->getLoopLatch();
    if (!Latch || Latch == H || !L->getLoopPreheader() || !L->hasDedicatedExits())
      return false;
    auto *LT = dyn_cast<BranchInst>(Latch->getTerminator());
    if (!LT)
      return false;
    {
      SCEVExpander Chk(SE, F.getParent()->getDataLayout(), "bvchk");
      for (const Leaf &Lf : Leaves)
        for (const SCEV *X : {Lf.Lo, Lf.Hi, Lf.Other})
          if (!Chk.isSafeToExpandAt(X, H->getFirstNonPHI()))
            return false;
    }
    // guard values, expanded at the top of H (after its phis)
    BasicBlock *Rest = SplitBlock(H, H->getFirstNonPHI(), &DT, &LI);
    // keep ONE copy of each counter increment (built only from H's phis, loop-invariant values and other such
    // increments): it moves into H, so both copies feed the same value back
    for (bool Moved = true; Moved;) {
      Moved = false;
      for (PHINode &P : H->phis()) {
        auto *I = dyn_cast<Instruction>(P.getIncomingValueForBlock(Latch));
        if (!I || I->getParent() == H || !L->contains(I->getParent()) || I->mayHaveSideEffects() ||
            I->mayReadFromMemory() || isa<PHINode>(I) || !(isa<BinaryOperator>(I) || isa<CastInst>(I) || isa<GetElementPtrInst>(I)))
          continue;
        bool Ok = true;
        for (Value *Op : I->operands()) {
          auto *OI = dyn_cast<Instruction>(Op);
          if (OI && L->contains(OI->getParent()) && OI->getParent() != H)
            Ok = false;
        }
        if (!Ok)
          continue;
        I->moveBefore(H->getTerminator());
        Moved = true;
      }
    }
    // ONE shared latch NL holding the loop's exit test (SCEV computes trip counts only from exits that dominate
    // the latch): the latch's terminator, and its compare when that only uses H / outside values, move into NL
    BasicBlock *NL = SplitBlock(Latch, Latch->getTerminator(), &DT, &LI);
    if (LT->isConditional())
      if (auto *CI = dyn_cast<Instruction>(LT->getCondition()))
        if (CI->getParent() == Latch && CI->hasOneUse()) {
          bool Ok = true;
          for (Value *Op : CI->operands())
            if (auto *OI = dyn_cast<Instruction>(Op))
              if (L->contains(OI->getParent()) && OI->getParent() != H)
                Ok = false;
          if (Ok)
            CI->moveBefore(LT);
        }
    SCEVExpander Exp(SE, F.getParent()->getDataLayout(), "bv");
    Instruction *At = H->getTerminator();
    IRBuilder<> IB(At);
    Value *G = nullptr;
    for (const Leaf &Lf : Leaves) {
      if (Lf.Interval) {
        Value *Lo = Exp.expandCodeFor(Lf.XLo, Lf.XLo->getType(), At), *Hi = Exp.expandCodeFor(Lf.XHi, Lf.XHi->getType(), At);
        Type *T = Lo->getType();
        Value *A = ConstantInt::get(T, Lf.IA.sextOrTrunc(T->getIntegerBitWidth())),
              *Bv = ConstantInt::get(T, Lf.IB.sextOrTrunc(T->getIntegerBitWidth()));
        Value *B;
        if (Lf.VIn && Lf.XLo == Lf.XHi && !(Lf.IB - Lf.IA).isNegative())
          // one value per iteration (the loop's own counter): the standard range-check form (X - lo) u< length,
          // which IRCE recognises and turns into a check-free interior loop (index-set splitting)
          B = IB.CreateICmpULT(IB.CreateSub(Lo, A), ConstantInt::get(T, (Lf.IB - Lf.IA + 1).sextOrTrunc(T->getIntegerBitWidth())));
        else
          B = Lf.VIn ? IB.CreateAnd(IB.CreateICmpSGE(Lo, A), IB.CreateICmpSLE(Hi, Bv))
                     : IB.CreateOr(IB.CreateICmpSLT(Hi, A), IB.CreateICmpSGT(Lo, Bv));
        G = G ? IB.CreateAnd(G, B) : B;
        continue;
      }
      Value *Lo = Exp.expandCodeFor(Lf.Lo, Lf.Lo->getType(), At), *Hi = Exp.expandCodeFor(Lf.Hi, Lf.Hi->getType(), At);
      Value *O = Exp.expandCodeFor(Lf.Other, Lf.Other->getType(), At);
      CmpInst::Predicate P = Lf.Cmp->getPredicate();
      Value *C1 = Lf.VaryLHS ? IB.CreateICmp(P, Lo, O) : IB.CreateICmp(P, O, Lo);
      Value *C2 = Lf.VaryLHS ? IB.CreateICmp(P, Hi, O) : IB.CreateICmp(P, O, Hi);
      if (!Lf.V) {
        C1 = IB.CreateNot(C1);
        C2 = IB.CreateNot(C2);
      }
      Value *B = IB.CreateAnd(C1, C2);
      G = G ? IB.CreateAnd(G, B) : B;
    }
    // region = every block of L except H and NL; clone it
    SmallVector<BasicBlock *, 32> Orig, New;
    SmallPtrSet<BasicBlock *, 32> InRegion;
    for (BasicBlock *BB : L->blocks())
      if (BB != H && BB != NL) {
        Orig.push_back(BB);
        InRegion.insert(BB);
      }
    SmallVector<BasicBlock *, 4> NLPreds(predecessors(NL));   // before cloning: the original preds only
    for (BasicBlock *Pr : NLPreds)
      if (!InRegion.count(Pr))
        return false;                                      // (cannot happen: NL was just split off the latch)
    ValueToValueMapTy VM;
    for (BasicBlock *BB : Orig) {
      BasicBlock *NB = CloneBasicBlock(BB, VM, ".bvfast", &F);
      VM[BB] = NB;
      New.push_back(NB);
    }
    remapInstructionsInBlocks(New, VM);
    // values made in the region and used at NL / beyond it (NL itself, H's phis, exits leaving from NL) are merged
    // by a phi in NL: [original, from region preds] [clone, from cloned preds]
    SmallVector<BasicBlock *, 4> Exits;
    L->getUniqueExitBlocks(Exits);
    SmallPtrSet<BasicBlock *, 4> ExitSet(Exits.begin(), Exits.end());
    for (BasicBlock *BB : Orig)
      for (Instruction &I : *BB) {
        PHINode *PN = nullptr;
        SmallVector<Use *, 8> ToFix;
        for (Use &U : I.uses()) {
          auto *UI = cast<Instruction>(U.getUser());
          BasicBlock *UB = UI->getParent();
          if (auto *UP = dyn_cast<PHINode>(UI))
            UB = UP->getIncomingBlock(U);                 // a phi use happens at the incoming edge
          if (UB == NL || (UI->getParent() == H && UB == NL))
            ToFix.push_back(&U);
        }
        if (ToFix.empty())
          continue;
        PN = PHINode::Create(I.getType(), NLPreds.size() * 2, I.getName() + ".bvm", &NL->front());
        for (BasicBlock *Pr : NLPreds) {
          if (!InRegion.count(Pr)) {
            if (BVTrace)
              errs() << "apara-border: NL pred " << Pr->getName() << " not in region (H " << H->getName() << ", latch "
                     << Latch->getName() << ", NL " << NL->getName() << ", preds " << NLPreds.size() << ")\n";
            return false;
          }
          PN->addIncoming(&I, Pr);
          PN->addIncoming(VM[&I], cast<BasicBlock>(VM[Pr]));
        }
        for (Use *U : ToFix)
          U->set(PN);
      }
    // exit blocks reached from the region (not via NL): the cloned exiting blocks are new predecessors
    for (BasicBlock *X : Exits)
      for (PHINode &P : X->phis())
        for (unsigned K = 0, E = P.getNumIncomingValues(); K < E; ++K) {
          BasicBlock *From = P.getIncomingBlock(K);
          if (!InRegion.count(From))
            continue;
          Value *In = P.getIncomingValue(K);
          auto It = VM.find(In);
          P.addIncoming(It != VM.end() ? (Value *)It->second : In, cast<BasicBlock>(VM[From]));
        }
    // the original (slow) copy runs only when the guard fails (border iterations): its inner loops are marked and
    // never versioned again (code growth stays linear in the number of versioned loops)
    for (Loop *Sub : L->getLoopsInPreorder())
      if (Sub != L)
        Sub->getHeader()->getTerminator()->setMetadata("apara.border.slow", MDNode::get(F.getContext(), {}));
    // guard
    At->eraseFromParent();
    BranchInst *GB = BranchInst::Create(cast<BasicBlock>(VM[Rest]), Rest, G, H);
    GB->setMetadata("apara.border.guard", MDNode::get(F.getContext(), {}));
    if (splitOn())
      GB->setMetadata("apara.border.split", MDNode::get(F.getContext(), {}));
    // branch weights from the counted guard fraction (interior vs border iterations): the probability IRCE /
    // block placement need; no profile involved
    {
      uint32_t T = std::max<uint32_t>(1, uint32_t(CurFrac * 1000)), E = std::max<uint32_t>(1, uint32_t((1 - CurFrac) * 1000));
      GB->setMetadata(LLVMContext::MD_prof, MDBuilder(F.getContext()).createBranchWeights(T, E));
    }
    // specialise the fast copy
    SmallPtrSet<BasicBlock *, 32> FastSet(New.begin(), New.end());
    for (const Leaf &Lf : Leaves) {
      if (!L->contains(Lf.Cmp->getParent()) && !VM.count(Lf.Cmp)) {
        // a row test LICM hoisted out of L (-apara-border-split): the fast copy gets its own copy of the compare,
        // which the specialisation below folds
        Instruction *Cl = Lf.Cmp->clone();
        Cl->insertBefore(cast<BasicBlock>(VM[Rest])->getFirstNonPHI());
        SmallVector<Use *, 8> Us;
        for (Use &U : Lf.Cmp->uses())
          if (auto *UI = dyn_cast<Instruction>(U.getUser()))
            if (FastSet.count(UI->getParent()) && UI != Cl)
              Us.push_back(&U);
        for (Use *U : Us)
          U->set(Cl);
        VM[Lf.Cmp] = Cl;
      }
      auto It = VM.find(Lf.Cmp);
      if (It == VM.end())
        continue;
      auto *FC = cast<Instruction>(It->second);
      // fold the users at once (select true / false, and / or with a constant, ...): the bounds of the fast copy's
      // inner loops must already be constants when SCEV / the unroller look at them
      replaceAndRecursivelySimplify(FC, ConstantInt::getBool(F.getContext(), Lf.V));
      auto SI = Synth.find(Lf.Cmp);
      if (SI != Synth.end()) {                         // the clone of the clamp takes the proven operand
        auto *FI = cast<IntrinsicInst>(VM[SI->second]);
        Value *R;
        if (FI->getIntrinsicID() == Intrinsic::usub_sat)
          R = Lf.V ? (Value *)BinaryOperator::CreateNUWSub(FI->getArgOperand(0), FI->getArgOperand(1), "bv.sub", FI)
                   : ConstantInt::get(FI->getType(), 0);
        else
          R = FI->getArgOperand(Lf.V ? 0 : 1);
        replaceAndRecursivelySimplify(FI, R);
      }
    }
    return true;
  }

  unsigned Grown = 0;
  double CurFrac = 1.0;
  // one transformation per call (analyses are recomputed by the caller)
  // ---- Row split (-apara-border-split, 2026-11-25) --------------------------------------------------------------
  // Owner study 013 (handwrite/recheck_20261125/TRACE_FINDINGS.md row 6): the guard of a versioned pixel loop is
  // tested on EVERY pixel, so the loop keeps a branch per iteration and the vectoriser sees a masked body (APARA has no
  // masked load: cost 3,000,000). LLVM's IRCE would split the loop, but (1) it accepts a check only when it holds with
  // probability >= 15/16 (a Java bounds-check heuristic; a 20-wide image with a 3x3 filter has 18/20 = 0.90 interior),
  // (2) it parses only `(x - lo) u< len` checks that leave the loop. Here the guard is ours: a tree of and / or / not
  // over compares, each either (a) an affine function of THIS loop's counter against a constant, or (b) a compare of
  // values fixed for the whole loop (outer counters: the row test). (a) gives the exact set of counter values where
  // the guard holds -- one interval [Lo, Hi]; (b) is computed once in the preheader (Inv). LLVM's LoopConstrainer
  // (Utils/LoopConstrainer.h) then runs the loop as pre [start, Lo) / main [Lo, Hi] / post (Hi, end], the main part
  // empty when Inv is false. Main loop: guard = true (proved: counter in [Lo, Hi] and Inv); pre / post: guard =
  // false (always correct: the slow copy is the original body). Result: the interior loop has no test at all.
  struct ISet {
    __int128 Lo, Hi;                                     // inclusive; empty when Lo > Hi
    bool Comp = false;                                   // complement of [Lo, Hi]
  };
  static constexpr __int128 Inf = (__int128)1 << 80;

  // the set of counter values I in [IMin, IMax] where icmp/and/or/not V (xor Neg) holds; std::nullopt: not ours
  std::optional<ISet> counterSet(Value *V, bool Neg, const Loop *L, const SCEVAddRecExpr *IV, __int128 IMin,
                                 __int128 IMax, int Depth = 0) {
    if (Depth > 12)
      return std::nullopt;
    auto Clip = [&](ISet S) -> std::optional<ISet> {     // to the counter's own range: a plain interval
      if (!S.Comp)
        return ISet{std::max(S.Lo, IMin), std::min(S.Hi, IMax)};
      if (S.Lo > S.Hi || S.Hi < IMin || S.Lo > IMax)
        return ISet{IMin, IMax};
      if (S.Lo <= IMin)
        return ISet{std::max(S.Hi + 1, IMin), IMax};
      if (S.Hi >= IMax)
        return ISet{IMin, std::min(S.Lo - 1, IMax)};
      return std::nullopt;                               // a hole in the middle: two intervals
    };
    auto Meet = [](ISet A, ISet B) { return ISet{std::max(A.Lo, B.Lo), std::min(A.Hi, B.Hi)}; };
    auto Join = [](ISet A, ISet B) -> std::optional<ISet> {
      if (A.Lo > A.Hi) return B;
      if (B.Lo > B.Hi) return A;
      if (A.Hi + 1 < B.Lo || B.Hi + 1 < A.Lo) return std::nullopt;
      return ISet{std::min(A.Lo, B.Lo), std::max(A.Hi, B.Hi)};
    };
    Value *X, *Y;
    if (match(V, m_Not(m_Value(X))))
      return counterSet(X, !Neg, L, IV, IMin, IMax, Depth + 1);
    bool IsAnd = match(V, m_LogicalAnd(m_Value(X), m_Value(Y)));
    bool IsOr = !IsAnd && match(V, m_LogicalOr(m_Value(X), m_Value(Y)));
    if (IsAnd || IsOr) {
      auto A = counterSet(X, Neg, L, IV, IMin, IMax, Depth + 1), B = counterSet(Y, Neg, L, IV, IMin, IMax, Depth + 1);
      if (!A || !B)
        return std::nullopt;
      return (IsAnd != Neg) ? std::optional<ISet>(Meet(*A, *B)) : Join(*A, *B);   // De Morgan under Neg
    }
    auto *C = dyn_cast<ICmpInst>(V);
    if (!C || !C->getOperand(0)->getType()->isIntegerTy() || !SE.isSCEVable(C->getOperand(0)->getType()))
      return std::nullopt;
    CmpInst::Predicate P = Neg ? C->getInversePredicate() : C->getPredicate();
    const SCEV *A = SE.getSCEV(C->getOperand(0)), *B = SE.getSCEV(C->getOperand(1));
    if (!isa<SCEVConstant>(B) && isa<SCEVConstant>(A)) {
      std::swap(A, B);
      P = CmpInst::getSwappedPredicate(P);
    }
    auto *K = dyn_cast<SCEVConstant>(B);
    auto *AR = dyn_cast<SCEVAddRecExpr>(A);
    if (!K || !AR || AR->getLoop() != L || !AR->isAffine())
      return std::nullopt;
    // step 2 (2026-11-26): a compare on a NARROWER copy of the counter (IndVarSimplify widened the counter, the test
    // stayed on trunc): exact when every counter value fits the narrow type signed (then trunc is the identity)
    const SCEVAddRecExpr *IVc = IV;
    if (AR->getType() != IV->getType()) {
      unsigned NW = SE.getTypeSizeInBits(AR->getType()), WW = SE.getTypeSizeInBits(IV->getType());
      if (NW >= WW || IMin < -((__int128)1 << (NW - 1)) || IMax >= ((__int128)1 << (NW - 1)))
        return std::nullopt;
      IVc = dyn_cast<SCEVAddRecExpr>(SE.getTruncateExpr(IV, AR->getType()));
      if (!IVc || IVc->getLoop() != L)
        return std::nullopt;
    }
    // A = M * I + D,  M = +-1
    const SCEV *SA = AR->getStepRecurrence(SE), *SI = IVc->getStepRecurrence(SE);
    int M = SA == SI ? 1 : SA == SE.getNegativeSCEV(SI) ? -1 : 0;
    if (!M)
      return std::nullopt;
    auto *D = dyn_cast<SCEVConstant>(M == 1 ? SE.getMinusSCEV(AR, IVc) : SE.getAddExpr(AR, IVc));
    if (!D)
      return std::nullopt;
    // A must not wrap on the loop's iterations (then M * I + D is exact in integers)
    if (!AR->hasNoSignedWrap() && !provenNoWrap(AR, /*Sig=*/true))
      return std::nullopt;
    __int128 Kv = K->getAPInt().getSExtValue(), Dv = D->getAPInt().getSExtValue();
    ISet S;                                              // set of A values
    switch (P) {
    case ICmpInst::ICMP_SLT: S = {-Inf, Kv - 1}; break;
    case ICmpInst::ICMP_SLE: S = {-Inf, Kv}; break;
    case ICmpInst::ICMP_SGT: S = {Kv + 1, Inf}; break;
    case ICmpInst::ICMP_SGE: S = {Kv, Inf}; break;
    case ICmpInst::ICMP_EQ: S = {Kv, Kv}; break;
    case ICmpInst::ICMP_NE: S = {Kv, Kv, true}; break;
    case ICmpInst::ICMP_ULT: case ICmpInst::ICMP_ULE: case ICmpInst::ICMP_UGT: case ICmpInst::ICMP_UGE: {
      if (K->getAPInt().isNegative())                    // above the signed maximum: not an interval of signed A
        return std::nullopt;
      __int128 Top = (P == ICmpInst::ICMP_ULT || P == ICmpInst::ICMP_UGE) ? Kv - 1 : Kv;
      S = {0, Top, P == ICmpInst::ICMP_UGT || P == ICmpInst::ICMP_UGE};   // A u< K  <=>  0 <= A <= K - 1
      break;
    }
    default:
      return std::nullopt;
    }
    // to the counter: I = (A - D) / M
    ISet R = S;
    if (M == 1) {
      R.Lo = S.Lo == -Inf ? -Inf : S.Lo - Dv;
      R.Hi = S.Hi == Inf ? Inf : S.Hi - Dv;
    } else {
      R.Lo = S.Hi == Inf ? -Inf : Dv - S.Hi;
      R.Hi = S.Lo == -Inf ? Inf : Dv - S.Lo;
    }
    return Clip(R);
  }

  // the loop-invariant part of the guard, rebuilt at At; nullptr: not invariant / not rebuildable
  Value *rebuildInvariant(Value *V, const Loop *L, SCEVExpander &Exp, Instruction *At, int Depth = 0) {
    if (Depth > 12)
      return nullptr;
    IRBuilder<> IB(At);
    Value *X, *Y;
    if (match(V, m_Not(m_Value(X)))) {
      Value *R = rebuildInvariant(X, L, Exp, At, Depth + 1);
      return R ? IB.CreateNot(R) : nullptr;
    }
    bool IsAnd = match(V, m_LogicalAnd(m_Value(X), m_Value(Y)));
    if (IsAnd || match(V, m_LogicalOr(m_Value(X), m_Value(Y)))) {
      Value *A = rebuildInvariant(X, L, Exp, At, Depth + 1), *B = A ? rebuildInvariant(Y, L, Exp, At, Depth + 1) : nullptr;
      if (!A || !B)
        return nullptr;
      return IsAnd ? IB.CreateAnd(A, B) : IB.CreateOr(A, B);
    }
    auto *C = dyn_cast<ICmpInst>(V);
    if (!C || !SE.isSCEVable(C->getOperand(0)->getType()))
      return nullptr;
    const SCEV *A = SE.getSCEV(C->getOperand(0)), *B = SE.getSCEV(C->getOperand(1));
    if (!SE.isLoopInvariant(A, L) || !SE.isLoopInvariant(B, L) || !Exp.isSafeToExpandAt(A, At) ||
        !Exp.isSafeToExpandAt(B, At))
      return nullptr;
    Value *EA = Exp.expandCodeFor(A, C->getOperand(0)->getType(), At);
    Value *EB = Exp.expandCodeFor(B, C->getOperand(1)->getType(), At);
    return IB.CreateICmp(C->getPredicate(), EA, EB);
  }

  // conjuncts of the guard (top-level and-tree)
  void conjuncts(Value *V, SmallVectorImpl<Value *> &Out, int Depth = 0) {
    Value *X, *Y;
    if (Depth < 12 && match(V, m_LogicalAnd(m_Value(X), m_Value(Y)))) {
      conjuncts(X, Out, Depth + 1);
      conjuncts(Y, Out, Depth + 1);
      return;
    }
    Out.push_back(V);
  }

  // step 2b (2026-11-26, with -apara-border-version-symbolic): a conjunct whose bound is a RUN-TIME value
  // (`x < w - 1`, w read from memory): lower / upper bounds on the counter I as SCEV expressions. Only the forms
  // that are an exact conjunction of half-lines (signed compares, unsigned `y u< b` with b >= 0); the bound
  // arithmetic must not overflow (every value involved within +-2^(W-3)); anything else is not taken.
  bool counterBounds(Value *V, bool Neg, const Loop *L, const SCEVAddRecExpr *IV, SmallVectorImpl<const SCEV *> &Lo,
                     SmallVectorImpl<const SCEV *> &Hi, int Depth = 0) {
    if (Depth > 12)
      return false;
    Value *X, *Y;
    if (match(V, m_Not(m_Value(X))))
      return counterBounds(X, !Neg, L, IV, Lo, Hi, Depth + 1);
    if (!Neg && match(V, m_LogicalAnd(m_Value(X), m_Value(Y))))
      return counterBounds(X, false, L, IV, Lo, Hi, Depth + 1) && counterBounds(Y, false, L, IV, Lo, Hi, Depth + 1);
    if (Neg && match(V, m_LogicalOr(m_Value(X), m_Value(Y))))
      return counterBounds(X, true, L, IV, Lo, Hi, Depth + 1) && counterBounds(Y, true, L, IV, Lo, Hi, Depth + 1);
    auto *C = dyn_cast<ICmpInst>(V);
    if (!C || !C->getOperand(0)->getType()->isIntegerTy() || !SE.isSCEVable(C->getOperand(0)->getType()))
      return false;
    CmpInst::Predicate P = Neg ? C->getInversePredicate() : C->getPredicate();
    const SCEV *A = SE.getSCEV(C->getOperand(0)), *B = SE.getSCEV(C->getOperand(1));
    if (SE.isLoopInvariant(A, L) && !SE.isLoopInvariant(B, L)) {
      std::swap(A, B);
      P = CmpInst::getSwappedPredicate(P);
    }
    auto *AR = dyn_cast<SCEVAddRecExpr>(A);
    if (!SE.isLoopInvariant(B, L) || !AR || AR->getLoop() != L || !AR->isAffine() || AR->getType() != IV->getType())
      return false;
    const SCEV *SA = AR->getStepRecurrence(SE), *SI = IV->getStepRecurrence(SE);
    int M = SA == SI ? 1 : SA == SE.getNegativeSCEV(SI) ? -1 : 0;
    if (!M)
      return false;
    const SCEV *D = M == 1 ? SE.getMinusSCEV(AR, IV) : SE.getAddExpr(AR, IV);
    if (!SE.isLoopInvariant(D, L) || (!AR->hasNoSignedWrap() && !provenNoWrap(AR, /*Sig=*/true)))
      return false;
    unsigned W = SE.getTypeSizeInBits(B->getType());
    APInt Lim = APInt::getOneBitSet(W, W - 3);
    auto Small = [&](const SCEV *S) {
      ConstantRange R = SE.getSignedRange(S);
      return !R.isFullSet() && !R.isSignWrappedSet() && R.getSignedMin().sge(-Lim) && R.getSignedMax().sle(Lim);
    };
    if (!Small(B) || !Small(D))
      return false;
    const SCEV *One = SE.getOne(B->getType());
    const SCEV *YLo = nullptr, *YHi = nullptr;          // bounds on Y = M*I + D (inclusive)
    switch (P) {
    case ICmpInst::ICMP_SLT: YHi = SE.getMinusSCEV(B, One); break;
    case ICmpInst::ICMP_SLE: YHi = B; break;
    case ICmpInst::ICMP_SGT: YLo = SE.getAddExpr(B, One); break;
    case ICmpInst::ICMP_SGE: YLo = B; break;
    case ICmpInst::ICMP_ULT:
    case ICmpInst::ICMP_ULE:
      if (!SE.isKnownNonNegative(B))
        return false;
      YLo = SE.getZero(B->getType());
      YHi = P == ICmpInst::ICMP_ULT ? SE.getMinusSCEV(B, One) : B;
      break;
    default:
      return false;
    }
    if (YHi)
      (M == 1 ? Hi : Lo).push_back(M == 1 ? SE.getMinusSCEV(YHi, D) : SE.getMinusSCEV(D, YHi));
    if (YLo)
      (M == 1 ? Lo : Hi).push_back(M == 1 ? SE.getMinusSCEV(YLo, D) : SE.getMinusSCEV(D, YLo));
    return true;
  }

  // can splitLoop() handle L once versioned? (LLVM's loop structure accepted; every leaf one value per iteration of
  // L's own counter, or fixed for the whole loop)
  // step 2b (2026-11-26): LLVM's LoopConstrainer refuses a run-time loop bound it cannot prove far from the type's
  // end ("Unsafe loop bounds": isSafeIncreasingBound / isSafeDecreasingBound accept only conditions that guard the
  // loop entry). p013's `x < w` with w read from a global has no such fact. Here: one test before the loop,
  // `B s< TMAX - |step|` (increasing) / `B s> TMIN + |step|` (decreasing); true -> the loop (now provably safe,
  // split later); false -> an untouched copy of the original loop (marked slow, never versioned again).
  bool guardBound(Loop *L, DominatorTree &DT) {
    BasicBlock *PH = L->getLoopPreheader();
    if (!PH || !L->getLoopLatch() || !L->hasDedicatedExits() || !L->isLCSSAForm(DT) || !PH->phis().empty() ||
        LastFacts.empty())
      return false;
    for (Instruction &I : *PH)                         // a preheader value used after the loop would lose dominance
      for (User *U : I.users())
        if (auto *UI = dyn_cast<Instruction>(U))
          if (UI->getParent() != PH && !L->contains(UI->getParent()))
            return false;
    // the guard computes EXACTLY the conditions LoopConstrainer could not prove (same SCEVs, same predicates), from
    // values that exist before the preheader
    BasicBlock *IDomBB = DT.getNode(PH)->getIDom()->getBlock();
    SCEVExpander Chk(SE, F.getParent()->getDataLayout(), "bvguardchk");
    for (const LoopStructure::EntryFact &E : LastFacts)
      for (const SCEV *X : {E.LHS, E.RHS})
        if (!Chk.isSafeToExpandAt(X, IDomBB->getTerminator()) ||
            SCEVExprContains(X, [&](const SCEV *S) {
              auto *U = dyn_cast<SCEVUnknown>(S);
              auto *I = U ? dyn_cast<Instruction>(U->getValue()) : nullptr;
              return I && (I->getParent() == PH || L->contains(I));
            }))
          return false;
    BasicBlock *G = BasicBlock::Create(F.getContext(), PH->getName() + ".bvguard", &F, PH);
    for (BasicBlock *P : SmallVector<BasicBlock *, 4>(predecessors(PH)))
      P->getTerminator()->replaceUsesOfWith(PH, G);
    DT.addNewBlock(G, IDomBB);                         // the clone routine needs G in the dominator tree
    DT.changeImmediateDominator(PH, G);
    ValueToValueMapTy VM;
    SmallVector<BasicBlock *, 16> NB;
    Loop *NL = cloneLoopWithPreheader(PH, G, L, VM, ".bvbound", &LI, &DT, NB);
    remapInstructionsInBlocks(NB, VM);
    BasicBlock *NPH = NL->getLoopPreheader();
    BranchInst *GB = BranchInst::Create(PH, NPH, ConstantInt::getTrue(F.getContext()), G);
    SCEVExpander Exp(SE, F.getParent()->getDataLayout(), "bvguard");
    IRBuilder<> IB(GB);
    Value *Ok = nullptr;
    for (const LoopStructure::EntryFact &E : LastFacts) {
      Value *A = Exp.expandCodeFor(E.LHS, E.LHS->getType(), GB), *B = Exp.expandCodeFor(E.RHS, E.RHS->getType(), GB);
      Value *C = IB.CreateICmp((ICmpInst::Predicate)E.Pred, A, B, "bv.entryok");
      Ok = Ok ? IB.CreateAnd(Ok, C) : C;
    }
    GB->setCondition(Ok);
    GB->setMetadata("apara.border.boundguard", MDNode::get(F.getContext(), {}));
    // exit blocks: the cloned exiting blocks are new predecessors
    SmallVector<BasicBlock *, 4> Exits;
    L->getUniqueExitBlocks(Exits);
    for (BasicBlock *X : Exits)
      for (PHINode &P : X->phis())
        for (unsigned K = 0, E = P.getNumIncomingValues(); K < E; ++K) {
          BasicBlock *From = P.getIncomingBlock(K);
          if (!L->contains(From))
            continue;
          Value *In = P.getIncomingValue(K);
          auto It = VM.find(In);
          P.addIncoming(It != VM.end() ? (Value *)It->second : In, cast<BasicBlock>(VM[From]));
        }
    for (BasicBlock *BB : NB)
      if (Loop *Lp = LI.getLoopFor(BB))
        if (Lp->getHeader() == BB)
          BB->getTerminator()->setMetadata("apara.border.slow", MDNode::get(F.getContext(), {}));
    DT.recalculate(F);
    if (BVTrace) {
      errs() << "apara-border " << F.getName() << " loop " << L->getHeader()->getName() << ": entry guarded ("
             << LastFacts.size() << " conditions the splitter needs), copy for the rest\n";
      if (verifyFunction(F, &errs()))
        errs() << "apara-border: BROKEN IR after the bound guard of " << L->getHeader()->getName() << "\n";
    }
    return true;
  }

  std::string LastFeasibleWhy;
  SmallVector<LoopStructure::EntryFact, 2> LastFacts;    // entry conditions the splitter could not prove
  bool splitFeasible(Loop *L, ArrayRef<Leaf> Leaves, bool ReadCheck = false) {
    const char *Fail = nullptr;
    auto Why = [&](const Twine &W) {
      LastFeasibleWhy = W.str();
      if (BVTrace)
        errs() << "apara-border feasible " << L->getHeader()->getName() << ": no (" << W << ")\n";
      return false;
    };
    // fix C (2026-11-27): the R1 IMEM guard recompiles a program whose image did not fit; from level 1 on no split
    // (its pre / main / post copies are code growth no other guard level removes: g030 4,240-4,536 words at every
    // level). Programs that fit never see a guard level, so their code is unchanged by this rule.
    if (APARAImemGuard >= 1 && !BVNoImemOff)
      return Why("IMEM guard level");
    LoopStructure::LastUnsafeEntryFacts.clear();
    auto LS = LoopStructure::parseLoopStructure(SE, *L, /*AllowUnsignedLatchCond=*/true, Fail);
    if (!LS) {
      LastFacts.assign(LoopStructure::LastUnsafeEntryFacts.begin(), LoopStructure::LastUnsafeEntryFacts.end());
      return Why(Fail ? Fail : "loop structure");
    }
    auto *IV = dyn_cast<SCEVAddRecExpr>(SE.getMinusSCEV(SE.getSCEV(LS->IndVarBase), SE.getSCEV(LS->IndVarStep)));
    if (!IV || !IV->isAffine() || IV->getLoop() != L)
      return Why("counter");
    for (const Leaf &Lf : Leaves) {
      if (Lf.Invariant)
        continue;
      const SCEV *X = Lf.Interval ? Lf.XLo : Lf.Lo, *Y = Lf.Interval ? Lf.XHi : Lf.Hi;
      if (X != Y)
        return Why("a test varies inside an inner loop");
      auto *AR = dyn_cast<SCEVAddRecExpr>(X);
      if (!AR || AR->getLoop() != L || !AR->isAffine())
        return Why("a test is not on this loop's counter");
      if (!Lf.Interval && !SE.isLoopInvariant(Lf.Other, L))
        return Why("a bound changes inside the loop");
    }
    if (ReadCheck) {
      // fix B (2026-11-27): the split's reader (counterSet) needs every test on the counter in the form
      // +-I + constant (same step as the counter, or its negation; a narrower copy allowed): m021's `2i+1 in [0,14]`
      // passed the shape checks above, then splitLoop said "no compare on the own counter". (A first version
      // re-parsed the raw compare and refused m015's split, which works on the synthesised guard: x0.612 lost.)
      const SCEV *SI = IV->getStepRecurrence(SE);
      for (const Leaf &Lf : Leaves) {
        if (Lf.Invariant)
          continue;
        auto *AR = dyn_cast<SCEVAddRecExpr>(Lf.Interval ? Lf.XLo : Lf.Lo);
        if (!AR)
          return Why("the split cannot read a test on the counter");
        const SCEV *SA = AR->getStepRecurrence(SE), *SIc = SI;
        if (SA->getType() != SI->getType()) {
          if (SE.getTypeSizeInBits(SA->getType()) > SE.getTypeSizeInBits(SI->getType()))
            return Why("the split cannot read a test on the counter");
          SIc = SE.getTruncateExpr(SI, SA->getType());
        }
        if (SA != SIc && SA != SE.getNegativeSCEV(SIc))
          return Why("the split cannot read a test on the counter (step differs from the counter's)");
      }
    }
    return true;
  }

  bool splitLoop(Loop *L, BranchInst *GB, DominatorTree &DT) {
    auto No = [&](const Twine &Why) {
      if (BVTrace)
        errs() << "apara-border split " << F.getName() << " " << L->getHeader()->getName() << ": no (" << Why << ")\n";
      return false;
    };
    if (!GB->isConditional() || isa<Constant>(GB->getCondition()))
      return No("guard already folded");
    if (APARAImemGuard >= 1 && !BVNoImemOff)
      return No("IMEM guard level");                     // fix C, see splitFeasible
    unsigned Size = bodySize(L);
    if (Grown + 2 * Size > APARAFacts::ImemWords / 4)
      return No("size");
    const char *Fail = nullptr;
    std::optional<LoopStructure> LS = LoopStructure::parseLoopStructure(SE, *L, /*AllowUnsignedLatchCond=*/true, Fail);
    if (!LS)
      return No(Fail ? Fail : "loop structure");
    auto *IV = dyn_cast<SCEVAddRecExpr>(SE.getMinusSCEV(SE.getSCEV(LS->IndVarBase), SE.getSCEV(LS->IndVarStep)));
    if (!IV || !IV->isAffine() || IV->getLoop() != L)
      return No("counter");
    auto *IT = cast<IntegerType>(IV->getType());
    if (IT->getBitWidth() > 64 || IT->getBitWidth() < LS->ExitCountTy->getBitWidth())
      return No("counter type");
    ConstantRange CR = SE.getSignedRange(IV);
    bool RangeKnown = !(CR.isFullSet() || CR.isSignWrappedSet());
    if (!RangeKnown && !BVSymbolic)
      return No("counter range unknown");
    __int128 TMax = APInt::getSignedMaxValue(IT->getBitWidth()).getSExtValue();
    __int128 IMin = RangeKnown ? (__int128)CR.getSignedMin().getSExtValue() : -TMax - 1;
    __int128 IMax = RangeKnown ? (__int128)CR.getSignedMax().getSExtValue() : TMax - 1;
    if (RangeKnown && IMax >= TMax)
      return No("counter reaches the type maximum");
    BasicBlock *PH = L->getLoopPreheader();
    Instruction *At = PH->getTerminator();
    SCEVExpander Exp(SE, F.getParent()->getDataLayout(), "bvsplit");
    SmallVector<Value *, 8> Parts;
    conjuncts(GB->getCondition(), Parts);
    ISet R{IMin, IMax};
    bool AnyCounter = false;
    SmallVector<Value *, 4> InvParts;
    SmallVector<const SCEV *, 4> SLo, SHi;               // run-time bounds (step 2b)
    for (Value *Pt : Parts) {
      if (RangeKnown)
        if (auto S = counterSet(Pt, false, L, IV, IMin, IMax)) {
          R = ISet{std::max(R.Lo, S->Lo), std::min(R.Hi, S->Hi)};
          AnyCounter = true;
          continue;
        }
      if (BVSymbolic) {
        SmallVector<const SCEV *, 2> L1, H1;
        if (counterBounds(Pt, false, L, IV, L1, H1)) {
          SLo.append(L1.begin(), L1.end());
          SHi.append(H1.begin(), H1.end());
          AnyCounter = true;
          continue;
        }
      }
      InvParts.push_back(Pt);
    }
    if (!AnyCounter)
      return No("no compare on the own counter");
    if (R.Lo > R.Hi)
      return No("guard never holds");
    if (!LS->IsSignedPredicate && R.Lo < 0)
      return No("unsigned latch with a negative bound");
    // the invariant part, once in the preheader (after checking every part rebuilds; dead code otherwise)
    Value *Inv = nullptr;
    for (Value *Pt : InvParts) {
      Value *B = rebuildInvariant(Pt, L, Exp, At);
      if (!B)
        return No("guard part neither on the counter nor fixed for the loop");
      Inv = Inv ? IRBuilder<>(At).CreateAnd(Inv, B) : B;
    }
    // sub-ranges as IRCE's calculateSubRanges (InductiveRangeCheckElimination.cpp), for the range [Lo, Hi + 1)
    bool Sig = LS->IsSignedPredicate, Inc = LS->IndVarIncreasing;
    const SCEV *Start = Sig ? SE.getNoopOrSignExtend(SE.getSCEV(LS->IndVarStart), IT) : SE.getNoopOrZeroExtend(SE.getSCEV(LS->IndVarStart), IT);
    const SCEV *End = Sig ? SE.getNoopOrSignExtend(SE.getSCEV(LS->LoopExitAt), IT) : SE.getNoopOrZeroExtend(SE.getSCEV(LS->LoopExitAt), IT);
    const SCEV *One = SE.getOne(IT);
    const SCEV *Smallest = Inc ? Start : SE.getAddExpr(End, One);
    const SCEV *Greatest = Inc ? End : SE.getAddExpr(Start, One);
    const SCEV *GreatestSeen = Inc ? SE.getMinusSCEV(End, One) : Start;
    auto Clamp = [&](const SCEV *S) {
      return Sig ? SE.getSMaxExpr(Smallest, SE.getSMinExpr(Greatest, S)) : SE.getUMaxExpr(Smallest, SE.getUMinExpr(Greatest, S));
    };
    const SCEV *Begin = SE.getConstant(IT, (uint64_t)(int64_t)R.Lo, true);
    const SCEV *EndR = SE.getConstant(IT, (uint64_t)(int64_t)(R.Hi + 1), true);
    if (!SLo.empty()) {
      SLo.push_back(Begin);
      Begin = SE.getSMaxExpr(SLo);
    }
    if (!SHi.empty()) {
      SmallVector<const SCEV *, 4> E1;
      for (const SCEV *X : SHi)
        E1.push_back(SE.getAddExpr(X, One));
      E1.push_back(EndR);
      EndR = SE.getSMinExpr(E1);
    }
    if (!LS->IsSignedPredicate && !SLo.empty() && !SE.isKnownNonNegative(Begin))
      return No("unsigned latch with a possibly negative run-time bound");
    LoopConstrainer::SubRanges SR;
    if (!SE.isKnownPredicate(Sig ? ICmpInst::ICMP_SLE : ICmpInst::ICMP_ULE, Begin, Smallest) || (Inv && !Inc))
      SR.LowLimit = Clamp(Begin);
    if (!SE.isKnownPredicate(Sig ? ICmpInst::ICMP_SLT : ICmpInst::ICMP_ULT, GreatestSeen, EndR) || (Inv && Inc))
      SR.HighLimit = Clamp(EndR);
    if (!SR.LowLimit && !SR.HighLimit && !Inv) {
      GB->setCondition(ConstantInt::getTrue(F.getContext()));      // the guard holds on every iteration
      if (BVTrace)
        errs() << "apara-border split " << F.getName() << " " << L->getHeader()->getName() << ": guard always true\n";
      return true;
    }
    if (Inv) {
      // Inv false: empty main range (its two limits equal)
      IRBuilder<> IB(At);
      const SCEV *LoS = SR.LowLimit ? *SR.LowLimit : Smallest, *HiS = SR.HighLimit ? *SR.HighLimit : Greatest;
      if (!Exp.isSafeToExpandAt(LoS, At) || !Exp.isSafeToExpandAt(HiS, At))
        return No("limits not expandable");
      Value *LoV = Exp.expandCodeFor(LoS, IT, At), *HiV = Exp.expandCodeFor(HiS, IT, At);
      if (Inc)
        SR.HighLimit = SE.getSCEV(IB.CreateSelect(Inv, HiV, LoV, "bvsplit.hi"));
      else
        SR.LowLimit = SE.getSCEV(IB.CreateSelect(Inv, LoV, HiV, "bvsplit.lo"));
    }
    MDNode *Tag = MDNode::get(F.getContext(), {});
    GB->setMetadata("apara.border.splitmain", Tag);
    LoopConstrainer LC(*L, LI, [](Loop *, bool) {}, *LS, SE, DT, IT, SR);
    if (!LC.run()) {
      GB->setMetadata("apara.border.splitmain", nullptr);
      return No("LoopConstrainer refused");
    }
    // the main loop's new exit test comes as `br (not (iv u< limit))`: SCEV cannot count that loop (LLVM's pipeline
    // runs InstCombine after IRCE; nothing does here before the vectoriser) -> branch on the compare itself
    if (BasicBlock *ML = L->getLoopLatch())
      if (auto *LB = dyn_cast<BranchInst>(ML->getTerminator())) {
        Value *X;
        if (LB->isConditional() && match(LB->getCondition(), m_Not(m_Value(X)))) {
          Instruction *NotI = dyn_cast<Instruction>(LB->getCondition());
          LB->setCondition(X);
          LB->swapSuccessors();
          if (NotI && NotI->use_empty())
            NotI->eraseFromParent();
        }
      }
    // fix A (2026-11-27): the main loop runs only when every invariant part of the guard holds (its range is empty
    // otherwise -- the same fact that lets the guard itself become `true` below). Any OTHER test in the main loop that
    // these facts decide is folded too: the versioned body can still carry a row test in a branch of its own
    // (g029 box filter / x011 Jacobi: `y == 0 || y == H - 1` stayed in the interior column loop and SimplifyCFG made
    // it a switch tested twice per pixel: x1.112 / x1.069 slower). Decided with LLVM's isImpliedCondition plus
    // three-valued and / or / not; pre / post loops are untouched (their copies of the guard become `false`).
    unsigned Folded = 0;
    if (!InvParts.empty() && !BVNoFactFold) {
      const DataLayout &DL = F.getParent()->getDataLayout();
      // what a TRUE fact P says about C: and -> either side may decide; or -> both sides must agree (case split:
      // `y < 0 || y > 0` decides `y == 0` false because each side does)
      std::function<std::optional<bool>(Value *, Value *, int)> Implied = [&](Value *P, Value *C, int D) -> std::optional<bool> {
        if (P == C)
          return true;
        Value *X, *Y;
        if (D < 6 && match(P, m_LogicalAnd(m_Value(X), m_Value(Y)))) {
          if (auto R = Implied(X, C, D + 1)) return R;
          return Implied(Y, C, D + 1);
        }
        if (D < 6 && match(P, m_LogicalOr(m_Value(X), m_Value(Y)))) {
          auto A = Implied(X, C, D + 1);
          if (!A) return std::nullopt;
          auto B = Implied(Y, C, D + 1);
          if (B && *A == *B) return A;
          return std::nullopt;
        }
        return isImpliedCondition(P, C, DL, /*LHSIsTrue=*/true);
      };
      std::function<std::optional<bool>(Value *, int)> Decide = [&](Value *C, int D) -> std::optional<bool> {
        if (auto *CI = dyn_cast<ConstantInt>(C))
          return CI->isOne();
        if (D > 8)
          return std::nullopt;
        for (Value *Pt : InvParts)
          if (auto R = Implied(Pt, C, 0))
            return *R;
        Value *X, *Y;
        if (match(C, m_Not(m_Value(X)))) {
          if (auto R = Decide(X, D + 1))
            return !*R;
          return std::nullopt;
        }
        if (match(C, m_LogicalOr(m_Value(X), m_Value(Y)))) {
          auto A = Decide(X, D + 1), B = Decide(Y, D + 1);
          if ((A && *A) || (B && *B))
            return true;
          if (A && B)
            return false;
          return std::nullopt;
        }
        if (match(C, m_LogicalAnd(m_Value(X), m_Value(Y)))) {
          auto A = Decide(X, D + 1), B = Decide(Y, D + 1);
          if ((A && !*A) || (B && !*B))
            return false;
          if (A && B)
            return true;
          return std::nullopt;
        }
        return std::nullopt;
      };
      for (BasicBlock *BB : L->blocks())
        if (auto *Br = dyn_cast<BranchInst>(BB->getTerminator()))
          if (Br->isConditional() && Br != GB && !isa<Constant>(Br->getCondition()) &&
              !Br->getMetadata("apara.border.splitmain") && (!L->getLoopLatch() || Br != L->getLoopLatch()->getTerminator()))
            if (auto R = Decide(Br->getCondition(), 0)) {
              Br->setCondition(ConstantInt::getBool(F.getContext(), *R));   // dead compares: swept below
              ++Folded;
            } else if (BVTrace) {
              errs() << "    split facts: undecided in " << BB->getName() << ": " << *Br->getCondition() << "\n";
            }
      if (BVTrace)
        for (Value *Pt : InvParts)
        {
          errs() << "    split facts: fixed part " << *Pt << "\n";
          if (auto *PI = dyn_cast<Instruction>(Pt))
            for (Value *O : PI->operands())
              if (auto *OI = dyn_cast<Instruction>(O)) {
                errs() << "        op " << *OI << "\n";
                for (Value *O2 : OI->operands())
                  if (isa<Instruction>(O2)) errs() << "          op " << *O2 << "\n";
              }
        }
    }
    unsigned Main = 0, Side = 0;
    for (BasicBlock &BB : F)
      if (auto *Br = dyn_cast<BranchInst>(BB.getTerminator()))
        if (Br->getMetadata("apara.border.splitmain")) {
          Br->setMetadata("apara.border.splitmain", nullptr);
          Value *Old = Br->getCondition();
          if (Br == GB) {
            Br->setCondition(ConstantInt::getTrue(F.getContext()));
            ++Main;
          } else {
            Br->setCondition(ConstantInt::getFalse(F.getContext()));
            ++Side;
          }
          // the guard's compares are dead now: remove them (the vectoriser prices dead instructions too)
          RecursivelyDeleteTriviallyDeadInstructions(Old);
        }
    // LoopConstrainer replaced the latch test: the old exit compare is dead in every copy
    {
      SmallVector<WeakTrackingVH, 16> Dead;               // weak handles: a recursive delete may free a later entry
      for (BasicBlock *BB : L->blocks())
        for (Instruction &I : *BB)
          if (isInstructionTriviallyDead(&I))
            Dead.push_back(&I);
      RecursivelyDeleteTriviallyDeadInstructionsPermissive(Dead);
    }
    Grown += 2 * Size;
    if (BVTrace)
      errs() << "apara-border split " << F.getName() << " " << L->getHeader()->getName() << ": interior counter ["
             << (long long)R.Lo << ", " << (long long)R.Hi << "] of [" << (long long)IMin << ", " << (long long)IMax
             << "]" << (Inv ? " when the fixed part holds" : "") << ", main " << Main << " border copies " << Side
             << " facts folded " << Folded << "\n";
    return true;
  }

  bool runOnce(DominatorTree &DT) {
    if (splitOn())
      for (Loop *L : LI.getLoopsInPreorder())
        if (auto *GB = dyn_cast<BranchInst>(L->getHeader()->getTerminator()))
          if (GB->getMetadata("apara.border.split")) {
            GB->setMetadata("apara.border.split", nullptr);           // one try per versioned loop
            if (splitLoop(L, GB, DT))
              return true;
          }
    if (BVBestFirst) {                                   // scan: score every candidate, change nothing
      Scan = true; Best = nullptr; BestScore = 0;
      scanOrVersion(DT);
      Scan = false;
      if (!Best)
        return false;
      Only = Best;
    }
    return scanOrVersion(DT);
  }

  bool Scan = false;
  Loop *Best = nullptr, *Only = nullptr;
  double BestScore = 0;

  bool scanOrVersion(DominatorTree &DT) {
    for (Loop *Top : LI.getTopLevelLoops())
      for (Loop *L : Top->getLoopsInPreorder()) {            // outermost first
        if (Only && L != Only)
          continue;
        auto *T = dyn_cast<BranchInst>(L->getHeader()->getTerminator());
        if (T && T->getMetadata("apara.border.guard"))
          continue;
        if (L->getHeader()->getTerminator()->getMetadata("apara.border.slow"))
          continue;
        // loops inside an already versioned loop (both copies) are candidates too: an outer guard proves the row
        // checks, an inner one the column checks
        if (L->getSubLoops().empty() && L->getNumBlocks() < 3)
          continue;
        SmallVector<Leaf, 8> Leaves;
        collect(L, Leaves);
        // row tests alone are unswitching's business: they join the guard only next to a test on this loop's values
        if (llvm::all_of(Leaves, [](const Leaf &Lf) { return Lf.Invariant; }))
          Leaves.clear();
        if (Leaves.empty()) {
          dropUnusedSynth();
          continue;
        }
        // fix B (2026-11-27): leaves accepted only because the split is on (fixed for L, mask form, compare outside
        // L) pay only when the split follows; when it cannot, they are dropped and the loop is judged as without
        // -apara-border-split (m021 ceil max-pool: two loops versioned on such leaves, both splits refused: x1.052)
        if (splitOn() && !BVNoInvKeep && llvm::any_of(Leaves, [](const Leaf &Lf) { return Lf.SplitOnly; }) &&
            !splitFeasible(L, Leaves, /*ReadCheck=*/true)) {
          if (BVTrace)
            errs() << "apara-border " << F.getName() << " loop " << L->getHeader()->getName()
                   << ": no split possible -> split-only leaves dropped\n";
          llvm::erase_if(Leaves, [](const Leaf &Lf) { return Lf.SplitOnly; });
          if (llvm::all_of(Leaves, [](const Leaf &Lf) { return Lf.Invariant; }))
            Leaves.clear();
          if (Leaves.empty()) {
            dropUnusedSynth();
            continue;
          }
        }
        uint64_t Removed = 0;
        for (const Leaf &Lf : Leaves)
          Removed += Lf.Execs;
        uint64_t GuardBundles = (4 * Leaves.size() + 1 + 7) / 8 + 1;
        unsigned Size = bodySize(L);
        // the fraction of iterations whose guard holds (countable: constant trip counts) weighs the saving
        double Frac = 1.0;
        if (auto Fr = guardFraction(L, Leaves))
          Frac = *Fr;
        if (BVTrace)
          for (const Leaf &Lf : Leaves) {
            errs() << "    leaf " << (Lf.Interval ? "interval" : "cmp") << " V=" << Lf.V << " lo=" << *Lf.Lo << " hi=" << *Lf.Hi;
            if (Lf.Interval) errs() << " [" << Lf.IA.getSExtValue() << "," << Lf.IB.getSExtValue() << "] VIn=" << Lf.VIn;
            errs() << "\n";
          }
        // step 2b fix (2026-11-26): with run-time sizes a per-ITERATION guard costs more than it saves (measured:
        // p013 +18 %, dx000 +48 %); such a loop is versioned only when the split (pre / check-free / post loops) is
        // possible -- checked here, before anything changes
        bool SymLeaf = false;
        for (const Leaf &Lf : Leaves)
          for (const SCEV *X : {Lf.Lo, Lf.Hi, Lf.Other, Lf.XLo, Lf.XHi})
            if (X && SCEVExprContains(X, [](const SCEV *S) { return isa<SCEVUnknown>(S); }))
              SymLeaf = true;                          // involves a value known only at run time
        bool SymBlocked = splitOn() && BVSymbolic && SymLeaf && !splitFeasible(L, Leaves);
        // a loop that LLVM will fully unroll (constant trips x body within APARA's full-unroll threshold) gets its
        // checks folded per copy anyway; a versioned body would only block that
        uint64_t LT = constTrips(L);
        bool FullyUnrolled = LT && LT * Size <= APARAUnrollThreshold;
        // size: one clone may take at most 1/8 of IMEM (4096 words); all clones of a function at most 1/4
        bool Take = !FullyUnrolled && Frac * double(Removed) > double(GuardBundles) && Size <= APARAFacts::ImemWords / 8 &&
                    Grown + Size <= APARAFacts::ImemWords / 4;
        if (Scan) {
          // SymBlocked loops may still win through a bound guard: score them as taken
          if (Take && (!SymBlocked || (BVBoundGuard && StringRef(LastFeasibleWhy).contains("Unsafe")))) {
            double It = double(execs(L->getHeader(), nullptr));
            double Score = It * (Frac * double(Removed) - double(GuardBundles));
            if (BVTrace)
              errs() << "apara-border " << F.getName() << " loop " << L->getHeader()->getName() << ": score " << Score << "\n";
            if (Score > BestScore) { BestScore = Score; Best = L; }
          }
          dropUnusedSynth();
          continue;
        }
        if (BVBoundGuard && SymBlocked && Take && StringRef(LastFeasibleWhy).contains("Unsafe") &&
            !(L->getLoopPreheader() && L->getLoopPreheader()->getSinglePredecessor() &&
              L->getLoopPreheader()->getSinglePredecessor()->getTerminator()->getMetadata("apara.border.boundguard")) &&
            Grown + Size <= APARAFacts::ImemWords / 4) {
          if (guardBound(L, DT)) {
            Grown += Size;
            return true;                               // next round: the bound is guarded, the split can go
          }
        }
        if (SymBlocked) {
          if (BVTrace && Take)
            errs() << "apara-border " << F.getName() << " loop " << L->getHeader()->getName()
                   << ": run-time bounds and no split possible -> keep\n";
          Take = false;
        }
        if (BVTrace)
          errs() << "apara-border " << F.getName() << " loop " << L->getHeader()->getName() << ": leaves "
                 << Leaves.size() << " removed/iter " << Removed << " guard " << GuardBundles << " size " << Size
                 << " fraction " << Frac << (FullyUnrolled ? " fully-unrolled" : "")
                 << " -> " << (Take ? "version" : "keep") << "\n";
        if (!Take) {
          dropUnusedSynth();
          continue;
        }
        CurFrac = Frac;
        std::string HName = L->getHeader()->getName().str();
        bool Ok = versionOne(L, Leaves, DT);
        if (BVTrace && verifyFunction(F, &errs()))
          errs() << "apara-border: BROKEN IR after versioning " << HName << " (ok=" << Ok << ")\n";
        dropUnusedSynth();
        if (Ok)
          Grown += Size;
        return Ok;
      }
    return false;
  }
};
} // namespace

PreservedAnalyses APARABorderVersionPass::run(Function &F, FunctionAnalysisManager &FAM) {
  if (!APARABorderVersion || F.isDeclaration())
    return PreservedAnalyses::all();
  bool Changed = false;
  unsigned Grown = 0;
  for (int Round = 0; Round < (splitOn() ? 32 : 16); ++Round) {
    auto &DT = FAM.getResult<DominatorTreeAnalysis>(F);
    auto &LI = FAM.getResult<LoopAnalysis>(F);
    auto &SE = FAM.getResult<ScalarEvolutionAnalysis>(F);
    auto &AC = FAM.getResult<AssumptionAnalysis>(F);
    bool Formed = false;
    for (Loop *L : LI.getLoopsInPreorder()) {
      Formed |= simplifyLoop(L, &DT, &LI, &SE, &AC, nullptr, false);
    }
    for (Loop *L : LI)
      Formed |= formLCSSARecursively(*L, DT, &LI, &SE);
    Versioner V(F, LI, SE);
    V.Grown = Grown;
    bool Did = V.runOnce(DT);
    Grown = V.Grown;
    if (!Did && !Formed)
      break;
    Changed = true;
    FAM.invalidate(F, PreservedAnalyses::none());
    if (!Did)
      break;
  }
  return Changed ? PreservedAnalyses::none() : PreservedAnalyses::all();
}
