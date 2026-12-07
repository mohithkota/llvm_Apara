//===-- APARALoopReverse.cpp - run order-free down-counting loops forwards --===//
// EXPERIMENT (2026-11-25, opt-in -apara-loop-reverse). A loop that counts DOWN and reads arrays (`for (q = c-1; q >= 0;
// q--) a += x[q] * w[q]`) cannot be vectorised on APARA: reversed vector accesses need a lane-reversing shuffle,
// which APARA does not have, so LLVM keeps it scalar (058: the hottest loop, 3 scalar loads per term). When the
// iteration ORDER does not matter, the body can use the mirrored index i' = (2S - n) - i (S = start, n = backedge-taken
// count): the same iterations in increasing order, i.e. forward consecutive accesses.
// Order does not matter (all proven from the IR):
//  * no stores, calls, volatile / atomic accesses in the loop (only loads and arithmetic);
//  * every header phi is the counter {S,+,-1} or an integer reduction (RecurrenceDescriptor: add / mul / and / or / xor /
//    min / max -- commutative and associative on integers), no floating-point reduction with strict order;
//  * nothing else computed in the loop is used after it (only the reductions' results leave).
// Loop control is unchanged; uses of the counter inside the body become uses of i'. Literature: loop reversal
// (Wolfe; Allen & Kennedy), legal here because the only loop-carried dependences are reductions.
#include "APARA.h"
#include "APARAVaStart.h"
#include "llvm/Analysis/IVDescriptors.h"
#include "llvm/Analysis/LoopInfo.h"
#include "llvm/Analysis/ScalarEvolution.h"
#include "llvm/Analysis/ScalarEvolutionExpressions.h"
#include "llvm/IR/Dominators.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/IntrinsicInst.h"
#include "llvm/Support/CommandLine.h"
#include "llvm/Support/raw_ostream.h"
#include "llvm/Transforms/Utils/ScalarEvolutionExpander.h"
using namespace llvm;

cl::opt<bool> llvm::APARALoopReverse("apara-loop-reverse", cl::init(false),
    cl::desc("APARA experiment: order-free down-counting loops read their arrays in increasing order "
             "(APARALoopReverse.cpp)"));
static cl::opt<bool> LRFixInc("apara-loop-reverse-fix-inc", cl::init(false), cl::Hidden,
    cl::desc("APARA fix 2026-12-05: in-body uses of the counter update also take the mirrored index"));
static cl::opt<bool> LRIncOnly("apara-loop-reverse-inc-only", cl::init(false), cl::Hidden,
    cl::desc("APARA experiment: also reverse loops whose body uses only the counter update (needs its own gate)"));
static cl::opt<bool> LRScev("apara-loop-reverse-scev", cl::init(true), cl::Hidden,
    cl::desc("APARA fix v4 2026-12-05: mirror EVERY in-loop value that is an affine recurrence of the loop ({a,+,b}: the "
             "counter, its update, j-2, 2*j, casts, addresses) by evaluating it at the mirrored iteration n-k (SCEV)"));
static cl::opt<bool> LRAnyStep("apara-loop-reverse-any-step", cl::init(false), cl::Hidden,
    cl::desc("APARA experiment (with -apara-loop-reverse-scev): also counters with constant step -2, -3, ..."));
static cl::opt<bool> LRTrace("apara-loop-reverse-trace", cl::init(false), cl::desc("APARA: print decisions"));

PreservedAnalyses APARALoopReversePass::run(Function &F, FunctionAnalysisManager &FAM) {
  if (!APARALoopReverse || F.isDeclaration())
    return PreservedAnalyses::all();
  auto &LI = FAM.getResult<LoopAnalysis>(F);
  auto &SE = FAM.getResult<ScalarEvolutionAnalysis>(F);
  const DataLayout &DL = F.getParent()->getDataLayout();
  bool Changed = false;
  for (Loop *L : LI.getLoopsInPreorder()) {
    if (!L->isInnermost() || !L->getLoopLatch() || !L->getLoopPreheader() || !L->getExitBlock())
      continue;
    auto No = [&](const char *W) { if (LRTrace) errs() << "apara-loop-reverse " << F.getName() << " " << L->getHeader()->getName() << ": " << W << "\n"; };
    bool Ok = true;
    for (BasicBlock *BB : L->blocks())
      for (Instruction &I : *BB) {
        if (isa<StoreInst>(I) || (isa<CallBase>(I) && !isa<DbgInfoIntrinsic>(I)) || I.isAtomic()) Ok = false;
        if (auto *Ld = dyn_cast<LoadInst>(&I)) if (Ld->isVolatile()) Ok = false;
      }
    if (!Ok) continue;
    PHINode *IV = nullptr; const SCEVAddRecExpr *AR = nullptr;
    SmallPtrSet<Instruction *, 8> Red;            // reduction phis and their loop-exit values
    for (PHINode &P : L->getHeader()->phis()) {
      const SCEV *S = SE.isSCEVable(P.getType()) ? SE.getSCEV(&P) : nullptr;
      auto *A = S ? dyn_cast<SCEVAddRecExpr>(S) : nullptr;
      if (A && A->getLoop() == L && A->isAffine()) {
        auto *St = dyn_cast<SCEVConstant>(A->getStepRecurrence(SE));
        if (St && !IV && (St->getAPInt().isAllOnes() || (LRScev && LRAnyStep && St->getAPInt().isNegative() &&
                                                           !St->getAPInt().isMinSignedValue()))) { IV = &P; AR = A; continue; }
        Ok = false;                                  // a second counter: keep it simple
        continue;
      }
      RecurrenceDescriptor RD;
      if (RecurrenceDescriptor::isReductionPHI(&P, L, RD) && P.getType()->isIntegerTy() && !RD.getExactFPMathInst()) {
        Red.insert(&P);
        Red.insert(RD.getLoopExitInstr());
        continue;
      }
      Ok = false;
    }
    if (!Ok || !IV) { if (IV) No("other loop-carried value"); continue; }
    // only reductions leave the loop
    for (BasicBlock *BB : L->blocks())
      for (Instruction &I : *BB)
        for (User *U : I.users())
          if (auto *UI = dyn_cast<Instruction>(U))
            if (!L->contains(UI->getParent()) && !Red.count(&I)) Ok = false;
    if (!Ok) { No("a non-reduction value is used after the loop"); continue; }
    const SCEV *BTC = SE.getBackedgeTakenCount(L);
    if (isa<SCEVCouldNotCompute>(BTC) || !SE.isLoopInvariant(BTC, L)) { No("no backedge-taken count"); continue; }
    Type *T = IV->getType();
    if (LRScev) {
      // v4: k = (S - IV) / c is the iteration number (c = -step > 0, exact); m = n - k runs the same iterations in
      // increasing order. Every in-loop value O whose SCEV is an affine recurrence {a,+,b} of L is, at iteration k,
      // a + b*k; its mirrored value is a + b*m (evaluateAtIteration). Values only feeding the loop control (the
      // counter update -> latch phi, exit compares) keep the original order; every other consumer of a recurrence
      // value gets the mirrored one. Fires on the same loops as before: the counter itself has a body use (or
      // -apara-loop-reverse-inc-only and its update has one).
      Instruction *IncI = dyn_cast<Instruction>(IV->getIncomingValueForBlock(L->getLoopLatch()));
      auto IsCtl = [&](Instruction *UI) {
        return UI == IncI || (isa<ICmpInst>(UI) && llvm::all_of(UI->users(), [&](User *X) {
                 return isa<BranchInst>(X) && L->isLoopExiting(cast<Instruction>(X)->getParent()); })) ||
               (isa<BranchInst>(UI) && L->isLoopExiting(UI->getParent()));
      };
      auto BodyUse = [&](Value *V) {
        return llvm::any_of(V->users(), [&](User *X) {
          auto *UI = dyn_cast<Instruction>(X);
          return UI && UI != IV && L->contains(UI->getParent()) && !IsCtl(UI);
        });
      };
      if (!BodyUse(IV) && !(LRIncOnly && IncI && BodyUse(IncI))) { No("counter has no body use"); continue; }
      auto IsRec = [&](Value *V) -> const SCEVAddRecExpr * {
        auto *I = dyn_cast<Instruction>(V);
        // integers only: an address (pointer recurrence) is a consumer, its integer index gets the mirrored value --
        // keeps the GEP form LLVM folds best (v4a mirrored the pointers: a07 234 -> 242 ticks)
        if (!I || !L->contains(I->getParent()) || !I->getType()->isIntegerTy()) return nullptr;
        auto *A = dyn_cast<SCEVAddRecExpr>(SE.getSCEV(I));
        return A && A->getLoop() == L && A->isAffine() ? A : nullptr;
      };
      // boundary uses: a recurrence value used by a non-recurrence, non-control instruction (header phis excluded:
      // the counter and the reductions' own cycles)
      SmallVector<std::pair<Use *, const SCEVAddRecExpr *>, 16> BU;
      for (BasicBlock *BB : L->blocks())
        for (Instruction &I : *BB) {
          if ((isa<PHINode>(I) && BB == L->getHeader()) || IsCtl(&I) || IsRec(&I)) continue;
          for (Use &U : I.operands())
            if (const SCEVAddRecExpr *A = IsRec(U.get())) BU.push_back({&U, A});
        }
      if (BU.empty()) { No("counter has no body use"); continue; }
      SCEVExpander Exp(SE, DL, "rev");
      Instruction *Pre = L->getLoopPreheader()->getTerminator();
      const SCEV *N = SE.getTruncateOrZeroExtend(BTC, T), *S0 = AR->getStart();
      if (!Exp.isSafeToExpandAt(N, Pre) || !Exp.isSafeToExpandAt(S0, Pre)) { No("cannot expand"); continue; }
      APInt C = -cast<SCEVConstant>(AR->getStepRecurrence(SE))->getAPInt();
      Instruction *At = &*L->getHeader()->getFirstInsertionPt();
      // Mir = S - c*m = S - c*(n - k) = (2S - c*n) - IV  (c*k = S - IV exactly): one sub per iteration, as before
      const SCEV *BaseS = SE.getMinusSCEV(SE.getMulExpr(SE.getConstant(T, 2), S0), SE.getMulExpr(SE.getConstant(C), N));
      if (!Exp.isSafeToExpandAt(BaseS, Pre)) { No("cannot expand"); continue; }
      Value *BaseV = Exp.expandCodeFor(BaseS, T, Pre);
      Instruction *Mir = BinaryOperator::CreateSub(BaseV, IV, IV->getName() + ".fwd", At);
      Instruction *M = nullptr;   // iteration number m = n - (S - IV)/c, only for values wider than the counter
      auto GetM = [&]() -> const SCEV * {
        if (!M) {
          Value *NV = Exp.expandCodeFor(N, T, Pre), *SV = Exp.expandCodeFor(S0, T, Pre);
          Instruction *K = BinaryOperator::CreateSub(SV, IV, IV->getName() + ".k");
          K->insertAfter(Mir);
          if (!C.isOne()) { auto *D = BinaryOperator::CreateExactUDiv(K, ConstantInt::get(T, C), IV->getName() + ".k"); D->insertAfter(K); K = D; }
          M = BinaryOperator::CreateSub(NV, K, IV->getName() + ".m");
          M->insertAfter(K);
        }
        return SE.getUnknown(M);
      };
      // the mirrored counter Mir = S - c*m; a value O = {a,+,b} with b = r*step is then (a - r*S) + r*Mir, where
      // a - r*S folds to a constant for O = j + const (exact modulo 2^w for O as wide as the counter or narrower;
      // wider O keep a + b*m). v4b used a + b*m everywhere: a separate invariant per value (a07 248 vs 234 ticks).
      const SCEV *MirS = SE.getUnknown(Mir);
      APInt StepS = cast<SCEVConstant>(AR->getStepRecurrence(SE))->getAPInt();
      DenseMap<Value *, Value *> Done;
      for (auto [U, A] : BU) {
        Value *&R = Done[U->get()];
        if (!R) {
          Type *Ty = A->getType();
          Type *ItTy = Ty->isPointerTy() ? DL.getIndexType(Ty) : Ty;
          const SCEV *Ev = nullptr;
          auto *BC = dyn_cast<SCEVConstant>(A->getStepRecurrence(SE));
          if (BC && Ty->isIntegerTy() && Ty->getIntegerBitWidth() <= T->getIntegerBitWidth()) {
            APInt B = BC->getAPInt().sextOrTrunc(T->getIntegerBitWidth());
            if (B.srem(StepS).isZero()) {
              const SCEV *Rr = SE.getConstant(B.sdiv(StepS).trunc(Ty->getIntegerBitWidth()));
              const SCEV *Inv = SE.getMinusSCEV(A->getStart(), SE.getMulExpr(Rr, SE.getTruncateOrNoop(S0, Ty)));
              Ev = SE.getAddExpr(Inv, SE.getMulExpr(Rr, SE.getTruncateOrNoop(MirS, Ty)));
            }
          }
          if (!Ev) Ev = A->evaluateAtIteration(SE.getTruncateOrZeroExtend(GetM(), ItTy), SE);
          R = Exp.expandCodeFor(Ev, Ty, &*std::next((M ? M : Mir)->getIterator()));
        }
        U->set(R);
      }
      if (LRTrace)
        errs() << "apara-loop-reverse " << F.getName() << " " << L->getHeader()->getName() << ": scev " << BU.size()
               << " uses now in increasing order (" << Red.size() / 2 << " reductions, step -" << C << ")\n";
      Changed = true;
      continue;
    }
    // i' = (2S - n) - i  as a SCEV: start S - n, step +1
    const SCEV *Start = AR->getStart(), *N = SE.getTruncateOrZeroExtend(BTC, T);
    const SCEV *Base = SE.getMinusSCEV(SE.getMulExpr(SE.getConstant(T, 2), Start), N);
    Instruction *At = &*L->getHeader()->getFirstInsertionPt();
    SCEVExpander Exp(SE, DL, "rev");
    if (!Exp.isSafeToExpandAt(Base, L->getLoopPreheader()->getTerminator())) { No("cannot expand"); continue; }
    Value *BaseV = Exp.expandCodeFor(Base, T, L->getLoopPreheader()->getTerminator());
    Instruction *Mir = BinaryOperator::CreateSub(BaseV, IV, IV->getName() + ".fwd", At);
    // the counter's own update and the exit test keep using IV; every other in-loop use takes the mirrored index
    Instruction *Inc = dyn_cast<Instruction>(IV->getIncomingValueForBlock(L->getLoopLatch()));
    SmallVector<Use *, 16> Uses;
    for (Use &U : IV->uses()) {
      auto *UI = dyn_cast<Instruction>(U.getUser());
      if (!UI || UI == Mir || UI == Inc || !L->contains(UI->getParent())) continue;
      if (isa<ICmpInst>(UI) && llvm::all_of(UI->users(), [&](User *X) { return isa<BranchInst>(X) && L->isLoopExiting(cast<Instruction>(X)->getParent()); }))
        continue;
      Uses.push_back(&U);
    }
    // 2026-12-05 fix (stepsets/lrevfix_20261205, b01_runtime_trip_data WRONG): the counter's update Inc = IV + step is
    // also used in the body (e.g. `s += x[j - 1] * j; j--` indexes with Inc). Those uses must take the mirrored
    // update Mir + step, else the body pairs mirrored and un-mirrored iterations. The latch phi and the exit test keep Inc.
    SmallVector<Use *, 8> IncUses;
    if (Inc && LRFixInc) {
      if (auto *BO = dyn_cast<BinaryOperator>(Inc); BO && BO->getOpcode() == Instruction::Add &&
                                                    (BO->getOperand(0) == IV || BO->getOperand(1) == IV)) {
        for (Use &U : Inc->uses()) {
          auto *UI = dyn_cast<Instruction>(U.getUser());
          if (!UI || UI == IV || !L->contains(UI->getParent())) continue;
          if (isa<ICmpInst>(UI) && llvm::all_of(UI->users(), [&](User *X) { return isa<BranchInst>(X) && L->isLoopExiting(cast<Instruction>(X)->getParent()); }))
            continue;
          IncUses.push_back(&U);
        }
      } else if (llvm::any_of(Inc->users(), [&](User *X) {
                   auto *UI = dyn_cast<Instruction>(X);
                   return UI && UI != IV && L->contains(UI->getParent()) && !isa<ICmpInst>(UI);
                 })) {
        Mir->eraseFromParent(); No("counter update of unknown form used in the body"); continue;
      }
    }
    // The fix only corrects loops that were already reversed (counter used in the body); loops using only the update
    // were skipped before and stay skipped unless the separate experiment -apara-loop-reverse-inc-only is on.
    if (Uses.empty() && (IncUses.empty() || !LRIncOnly)) { Mir->eraseFromParent(); No("counter has no body use"); continue; }
    for (Use *U : Uses) U->set(Mir);
    if (!IncUses.empty()) {
      Value *Step = cast<BinaryOperator>(Inc)->getOperand(cast<BinaryOperator>(Inc)->getOperand(0) == IV ? 1 : 0);
      Instruction *MirInc = BinaryOperator::CreateAdd(Mir, Step, Inc->getName() + ".fwd");
      MirInc->insertAfter(Mir);
      for (Use *U : IncUses) U->set(MirInc);
    }
    if (LRTrace)
      errs() << "apara-loop-reverse " << F.getName() << " " << L->getHeader()->getName() << ": " << Uses.size()
             << " uses now in increasing order (" << Red.size() / 2 << " reductions)\n";
    Changed = true;
  }
  return Changed ? PreservedAnalyses::none() : PreservedAnalyses::all();
}
