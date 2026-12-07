//===-- APARAJamPlan.cpp - unroll-and-jam before the vectoriser, count from the APARA model ===//
// EXPERIMENT (2026-11-25, opt-in -apara-jam-plan). Hand-gap study item 1 (handwrite/HANDWRITTEN_STUDY_AND_DECISIONS.md):
// in a nest  for p { a = 0; for q { a += f(x[p], w1[q], w2[q], ...) } out[p] = a }  every inner iteration loads the
// w[q] values again for each p. On APARA (8 slots, 4 memory lanes) such an inner loop is bound by the memory lanes
// (058: 3 loads, 4 ALU operations per term -> 0.75 bundles per term). Running F outer iterations side by side in the
// inner loop (unroll-and-jam) loads each w[q] once for the F copies. LLVM's own unroll-and-jam runs AFTER the
// vectoriser (it then sees the vectorised inner loop and its size threshold refuses), and forcing it there was worse
// (measured 2026-11-24/25: x4 +24 % whole program). Emulated by hand at THIS point (jam p by 2 in the C source):
// 058 whole program 17,856 -> 13,751 ticks; jam by 4 / 8 worse (spills: the vectoriser interleaves every copy).
//
// Model (per original inner iteration, F copies jammed):
//   inner instructions are SHARED (computed once for all copies: they do not depend on the outer iteration, e.g. the
//   w[q] loads and their address arithmetic) or PER-COPY (depend on a value of the outer iteration or on a per-copy
//   value; stores are per-copy). Loop control (the inner counter and its exit test) is left out: the vectoriser's
//   interleaving amortises it anyway.
//   T(F) = max((F Np + Ns) / 8, (F Mp + Ms) / 4, F Dp + Ds) / F      (N = ALU, M = memory, D = divides)
//   F doubles from 1 while each doubling lowers T by >= 10 % (code size, registers: measured 058 x4 no better than x2).
//   registers: F x 2 x (per-copy phis + per-copy outer inputs) + address streams <= 28 (x 2: the vectoriser
//   usually interleaves each copy once more); no remainder: F divides the outer trip multiple.
// Legality is LLVM's (isSafeToUnrollAndJam: dependence analysis on every pair of memory accesses); the transformation
// is LLVM's UnrollAndJamLoop. No pragma-like hint is written, so no LLVM safety rule is skipped.
// Literature: unroll-and-jam / register tiling (Allen & Kocke 1972; Callahan, Carr & Kennedy 1990 "Improving register
// allocation for subscripted variables"; Carr & Kennedy 1994 balance model -- the T(F) above is their machine-balance
// test with APARA's slots and memory lanes).
#include "APARA.h"
#include "APARAVaStart.h"
#include "llvm/Analysis/AliasAnalysis.h"
#include "llvm/Analysis/AssumptionCache.h"
#include "llvm/Analysis/DependenceAnalysis.h"
#include "llvm/Analysis/IVDescriptors.h"
#include "llvm/Analysis/LoopInfo.h"
#include "llvm/Analysis/OptimizationRemarkEmitter.h"
#include "llvm/Analysis/ScalarEvolution.h"
#include "llvm/Analysis/ScalarEvolutionExpressions.h"
#include "llvm/Analysis/TargetTransformInfo.h"
#include "llvm/Analysis/ValueTracking.h"
#include "llvm/IR/Dominators.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/IntrinsicInst.h"
#include "llvm/Support/CommandLine.h"
#include "llvm/Support/raw_ostream.h"
#include "llvm/Transforms/Utils/LCSSA.h"
#include "llvm/Transforms/Utils/Local.h"
#include "llvm/Transforms/Utils/LoopSimplify.h"
#include "llvm/Transforms/Utils/LoopUtils.h"
#include "llvm/Transforms/Utils/UnrollLoop.h"
using namespace llvm;

cl::opt<bool> llvm::APARAJamPlan("apara-jam-plan", cl::init(false),
    cl::desc("APARA experiment: unroll-and-jam 2-deep nests before the vectoriser when values loaded in the inner "
             "loop can be shared by several outer iterations (APARA machine-balance model, APARAJamPlan.cpp)"));
static cl::opt<bool> JPTrace("apara-jam-plan-trace", cl::init(false), cl::desc("APARA: print every decision"));
static cl::opt<bool> JPFullFix("apara-jam-plan-full-fix", cl::init(true),
    cl::desc("APARA: when the jam fully unrolls the outer loop (TC == F), do not touch the deleted loop (HIL B-LI)"));
static cl::opt<bool> JPForward("apara-jam-plan-forward", cl::init(false),
    cl::desc("APARA: after the jam, merge the copies' counters and forward stores to loads of the same location "
             "(measured 2026-11-25: worse -- gemm x0.448 -> x0.753, syr2k x0.750 -> x1.22; kept off)"));
static cl::opt<bool> JPMerge("apara-jam-plan-merge", cl::init(true),
    cl::desc("APARA: after the jam, merge the copies' equal counters, address arithmetic and identical loads"));
static cl::opt<unsigned> JPForce("apara-jam-plan-force", cl::init(0),
    cl::desc("APARA measurement only: jam every candidate nest by this count when legal (no model)"));
static cl::opt<bool> JPLanes("apara-jam-lanes", cl::init(false),
    cl::desc("APARA experiment: jam the outer loop of an inner reduction so that the copies fill the vector lanes "
             "(pixels side by side, the inner loop's values broadcast) and let the SLP vectoriser pack them"));
static cl::opt<unsigned> JPLanesMax("apara-jam-lanes-max", cl::init(16), cl::desc("APARA: largest lanes-mode jam count"));
static cl::opt<unsigned> JPMax("apara-jam-plan-max", cl::init(8), cl::desc("APARA: largest jam count"));

namespace {
struct Counts {
  unsigned Ns = 0, Np = 0, Ms = 0, Mp = 0, Ds = 0, Dp = 0, PerCopyPhis = 0, OuterInputs = 0, Streams = 0, Stores = 0, SharedStores = 0, ChainedStores = 0, CrossCopy = 0, SharedStoreBytes = 0;
  // lanes mode: extends of loaded values (free as typed scalar loads, a $cast per register once vectorised),
  // accumulator width, and whether every per-copy input is a stride-1 load of the outer counter
  unsigned ExtS = 0, ExtP = 0, LaneBits = 0;
  bool OuterContig = true;
};

static bool isDivide(const Instruction &I) {
  if (auto *B = dyn_cast<BinaryOperator>(&I))
    switch (B->getOpcode()) {
    case Instruction::SDiv: case Instruction::UDiv: case Instruction::SRem: case Instruction::URem:
      return true;
    default:
      break;
    }
  return false;
}

// free in APARA code: bitcasts, address arithmetic folded into [r + r] / [r + imm], extensions of a loaded value
// (typed loads extend)
static bool isFree(const Instruction &I) {
  if (isa<BitCastInst>(I) || isa<GetElementPtrInst>(I))
    return true;
  if ((isa<SExtInst>(I) || isa<ZExtInst>(I)) && isa<LoadInst>(I.getOperand(0)))
    return true;
  return false;
}

// Returns false when the nest does not fit the model.
static bool classify(Loop *L, Loop *S, ScalarEvolution &SE, AAResults &AA, Counts &C, std::string &Why) {
  BasicBlock *H = S->getHeader();
  BasicBlock *Latch = S->getLoopLatch();
  // loop control of S: the induction phi(s), their latch updates, the exit compare, the branch
  SmallPtrSet<const Instruction *, 8> Control;
  for (PHINode &P : H->phis()) {
    InductionDescriptor ID;
    if (InductionDescriptor::isInductionPHI(&P, S, &SE, ID)) {
      Control.insert(&P);
      if (auto *U = dyn_cast<Instruction>(P.getIncomingValueForBlock(Latch)))
        Control.insert(U);
    }
  }
  if (auto *BI = dyn_cast<BranchInst>(Latch->getTerminator()))
    if (BI->isConditional())
      if (auto *Cmp = dyn_cast<ICmpInst>(BI->getCondition()))
        if (S->contains(Cmp) && Cmp->hasOneUse())
          Control.insert(Cmp);
  SmallPtrSet<const Instruction *, 32> Per;
  SmallPtrSet<const Value *, 8> Outer;
  bool Grew = true;
  while (Grew) {
    Grew = false;
    for (BasicBlock *B : S->blocks())
      for (Instruction &I : *B) {
        if (Per.count(&I) || Control.count(&I))
          continue;
        bool P = isa<StoreInst>(I);
        for (const Use &U : I.operands()) {
          auto *D = dyn_cast<Instruction>(U.get());
          if (!D)
            continue;
          if (!S->contains(D) && L->contains(D)) {
            P = true;
            Outer.insert(D);
          } else if (Per.count(D))
            P = true;
        }
        if (P) {
          Per.insert(&I);
          Grew = true;
        }
      }
  }
  // the outer loop's own induction must not reach the shared part through a control value (it cannot: Control only
  // holds S's counter, which starts from a value we check here)
  for (const Instruction *I : Control)
    if (auto *P = dyn_cast<PHINode>(I))
      if (auto *St = dyn_cast<Instruction>(P->getIncomingValueForBlock(S->getLoopPreheader())))
        if (L->contains(St)) {
          Why = "inner counter starts from an outer-iteration value (triangular nest)";
          return false;
        }
  SmallPtrSet<const SCEV *, 8> Bases;
  SmallVector<Instruction *, 16> MemOps;
  for (BasicBlock *B : S->blocks())
    for (Instruction &I : *B) {
      if (isa<PHINode>(I)) {
        if (Per.count(&I))
          ++C.PerCopyPhis;
        continue;
      }
      if (isa<BranchInst>(I) || isa<DbgInfoIntrinsic>(I) || I.isLifetimeStartOrEnd() || Control.count(&I))
        continue;
      if (isa<CallBase>(I) && !isa<IntrinsicInst>(I)) {
        Why = "call in the inner loop";
        return false;
      }
      if (I.isVolatile() || I.isAtomic()) {
        Why = "volatile / atomic access";
        return false;
      }
      bool P = Per.count(&I);
      bool Mem = isa<LoadInst>(I) || isa<StoreInst>(I);
      C.Stores += isa<StoreInst>(I);
      if (Mem) {
        MemOps.push_back(&I);
        if (Value *Ptr = getLoadStorePointerOperand(&I))
          Bases.insert(SE.getPointerBase(SE.getSCEV(Ptr)));
      } else if (isDivide(I))
        (P ? C.Dp : C.Ds) += 1;
      else if (!isFree(I))
        (P ? C.Np : C.Ns) += 1;
      else if (isa<SExtInst>(I) || isa<ZExtInst>(I))
        (P ? C.ExtP : C.ExtS) += 1;
    }
  // Memory operations. A load is per-copy when its address is (it depends on the outer iteration). A store whose
  // address does NOT depend on the outer iteration (C[i][j] += ... jammed over k) writes the same location in every
  // copy: after the jam, forwardSameAddress() passes each copy's stored value to the next copy's load and keeps only
  // the last store, so the load and the store are SHARED -- but only when every other access in the inner loop is
  // provably disjoint from that location (or the very same location). Otherwise the copies are chained through
  // memory: the store and its loads are counted per copy (measured 2026-11-25: matmul16 x2.69, gemver x1.68 when they
  // were counted as shared and nothing removed them).
  auto PerPtr = [&](Instruction *I) {
    auto *D = dyn_cast<Instruction>(getLoadStorePointerOperand(I));
    return D && (Per.count(D) || (!S->contains(D) && L->contains(D)));
  };
  SmallPtrSet<Instruction *, 8> PerMem;
  for (Instruction *I : MemOps)
    if (PerPtr(I))
      PerMem.insert(I);
  for (Instruction *St : MemOps) {
    if (!isa<StoreInst>(St) || PerMem.count(St))
      continue;
    MemoryLocation SL = MemoryLocation::get(St);
    bool Clean = cast<StoreInst>(St)->isSimple();
    SmallVector<Instruction *, 4> Same;
    for (Instruction *M : MemOps) {
      if (M == St || !Clean)
        continue;
      AliasResult A = AA.alias(MemoryLocation::get(M), SL);
      if (A == AliasResult::NoAlias)
        continue;
      if (A == AliasResult::MustAlias && getLoadStoreType(M) == getLoadStoreType(St))
        Same.push_back(M);
      else
        Clean = false;
    }
    if (!Clean) {
      PerMem.insert(St);
      for (Instruction *M : Same)
        PerMem.insert(M);
      ++C.ChainedStores;
    } else {
      ++C.SharedStores;
      C.SharedStoreBytes += St->getModule()->getDataLayout().getTypeStoreSize(getLoadStoreType(St)).getFixedValue();
      if (!JPForward)
        PerMem.insert(St);                       // without the forwarding every copy still stores
    }
  }
  for (Instruction *I : MemOps)
    (PerMem.count(I) ? C.Mp : C.Ms) += 1;
  // A per-copy store into an object that another per-copy access may also reach (A[i][j] = A[i][j] + ... jammed over
  // i: copy 0 stores row i, copy 1 loads row i+1): the back end cannot prove the copies disjoint and keeps them in
  // order, so the copies do not overlap (measured 2026-11-25: gemver nest 1,360 -> 5,800 ticks, IPB 5.06 -> 2.41;
  // lu, ludcmp, covariance the same shape).
  for (Instruction *St : MemOps) {
    if (!isa<StoreInst>(St) || !PerMem.count(St))
      continue;
    const Value *O1 = getUnderlyingObject(getLoadStorePointerOperand(St));
    for (Instruction *M : MemOps) {
      if (!PerMem.count(M))
        continue;
      const Value *O2 = getUnderlyingObject(getLoadStorePointerOperand(M));
      if (M == St ? false
                  : (O1 == O2 || AA.alias(MemoryLocation::getBeforeOrAfter(O1),
                                          MemoryLocation::getBeforeOrAfter(O2)) != AliasResult::NoAlias)) {
        ++C.CrossCopy;
        break;
      }
    }
  }
  C.OuterInputs = Outer.size();
  for (PHINode &Ph : H->phis())
    if (Per.count(&Ph)) {
      unsigned B = Ph.getType()->isIntegerTy() ? Ph.getType()->getIntegerBitWidth() : 0;
      C.LaneBits = (!C.LaneBits || C.LaneBits == B) && B ? B : ~0u;
    }
  if (C.LaneBits == ~0u || C.LaneBits > 32)
    C.LaneBits = 0;
  // a per-copy input must be (an extend of) a load whose address steps by its own size with the outer counter:
  // the F copies' inputs are then one contiguous vector load
  for (const Value *V : Outer) {
    const Value *X = V;
    if (auto *E = dyn_cast<CastInst>(X))
      if (isa<SExtInst>(E) || isa<ZExtInst>(E))
        X = E->getOperand(0);
    auto *LdI = dyn_cast<LoadInst>(X);
    if (!LdI || !LdI->isSimple()) {
      C.OuterContig = false;
      continue;
    }
    auto *AR = dyn_cast<SCEVAddRecExpr>(SE.getSCEV(const_cast<Value *>(LdI->getPointerOperand())));
    auto *St = AR ? dyn_cast<SCEVConstant>(AR->getStepRecurrence(SE)) : nullptr;
    uint64_t Sz = LdI->getModule()->getDataLayout().getTypeStoreSize(LdI->getType()).getFixedValue();
    if (!AR || AR->getLoop() != L || !St || St->getAPInt().getSExtValue() != (int64_t)Sz)
      C.OuterContig = false;
  }
  C.Streams = Bases.size();
  return true;
}

// After the jam: in the single-block inner loop, give a load the value of the nearest earlier store to the same
// location (nothing in between may write it), then drop a store that a later store to the same location overwrites
// before anything may read it. Plain store-to-load forwarding and dead-store removal (as GVN / DSE do), limited to
// one straight-line block, decided by alias analysis.
// LLVM's UnrollAndJamLoop keeps one inner counter per copy (iv, iv.1, iv.2 ...: equal values), so each copy computes
// its own address and alias analysis cannot see that C[i][j] of copy 0 and copy 1 is one location. First merge header
// phis that scalar evolution proves equal, then fold identical pure instructions (local CSE), then forward.
static unsigned forwardSameAddress(Loop *S, AAResults &AA, ScalarEvolution &SE, bool Stores) {
  if (S->getNumBlocks() != 1)
    return 0;
  BasicBlock *B = S->getHeader();
  unsigned N = 0;
  SmallVector<Instruction *, 16> Dead;
  // 1. equal counters
  SmallVector<PHINode *, 8> Phis;
  for (PHINode &P : B->phis())
    if (SE.isSCEVable(P.getType()))
      Phis.push_back(&P);
  DenseMap<PHINode *, PHINode *> Rep;
  for (unsigned i = 0; i < Phis.size(); ++i) {
    if (Rep.count(Phis[i]) || !isa<SCEVAddRecExpr>(SE.getSCEV(Phis[i])))
      continue;
    for (unsigned k = i + 1; k < Phis.size(); ++k)
      if (!Rep.count(Phis[k]) && Phis[k]->getType() == Phis[i]->getType() &&
          SE.getSCEV(Phis[k]) == SE.getSCEV(Phis[i]))
        Rep[Phis[k]] = Phis[i];
  }
  if (!Rep.empty()) {
    SE.forgetLoop(S);
    for (auto &KV : Rep) {
      KV.first->replaceAllUsesWith(KV.second);
      KV.first->eraseFromParent();
    }
  }
  // 2. local CSE of pure instructions (address arithmetic of the copies), then drop what became dead
  bool Again = true;
  while (Again) {
    Again = false;
    SmallVector<Instruction *, 32> Seen;
    for (Instruction &I : make_early_inc_range(*B)) {
      if (isa<PHINode>(I) || I.isTerminator() || I.mayReadOrWriteMemory() || I.mayHaveSideEffects())
        continue;
      Instruction *Same = nullptr;
      for (Instruction *J : Seen)
        if (J->isIdenticalTo(&I)) {
          Same = J;
          break;
        }
      if (Same) {
        I.replaceAllUsesWith(Same);
        I.eraseFromParent();
        Again = true;
      } else
        Seen.push_back(&I);
    }
  }
  for (Instruction &I : make_early_inc_range(reverse(*B)))
    if (!I.isTerminator() && isInstructionTriviallyDead(&I))
      I.eraseFromParent();
  // dead increments of the merged counters (they only fed the erased phis)
  for (Instruction &I : make_early_inc_range(reverse(*B)))
    if (!I.isTerminator() && isInstructionTriviallyDead(&I))
      I.eraseFromParent();
  // 3. identical loads (same pointer value, same type) with no store in between that may write the location: the
  // copies read the same w[q] -- keep the first (this is the sharing the model counts; GVN ran before this pass)
  {
    SmallVector<LoadInst *, 16> Seen;
    for (Instruction &I : make_early_inc_range(*B)) {
      if (I.mayWriteToMemory()) {
        // a store / call ends sharing for what it may write
        MemoryLocation SL = isa<StoreInst>(I) ? MemoryLocation::get(cast<StoreInst>(&I)) : MemoryLocation();
        Seen.erase(std::remove_if(Seen.begin(), Seen.end(), [&](LoadInst *L) {
                     return !isa<StoreInst>(I) || AA.alias(MemoryLocation::get(L), SL) != AliasResult::NoAlias;
                   }), Seen.end());
        continue;
      }
      auto *LD = dyn_cast<LoadInst>(&I);
      if (!LD || !LD->isSimple())
        continue;
      LoadInst *Same = nullptr;
      for (LoadInst *E : Seen)
        if (E->getPointerOperand() == LD->getPointerOperand() && E->getType() == LD->getType()) {
          Same = E;
          break;
        }
      if (Same) {
        LD->replaceAllUsesWith(Same);
        LD->eraseFromParent();
        ++N;
      } else
        Seen.push_back(LD);
    }
  }
  if (!Stores)
    return N;
  // 4. store -> load forwarding (measured worse 2026-11-25, behind -apara-jam-plan-forward)
  for (Instruction &I : *B) {
    auto *LD = dyn_cast<LoadInst>(&I);
    if (!LD || !LD->isSimple())
      continue;
    MemoryLocation LL = MemoryLocation::get(LD);
    for (auto It = std::next(LD->getReverseIterator()); It != B->rend(); ++It) {
      if (auto *St = dyn_cast<StoreInst>(&*It)) {
        AliasResult A = AA.alias(MemoryLocation::get(St), LL);
        if (A == AliasResult::MustAlias && St->isSimple() && St->getValueOperand()->getType() == LD->getType()) {
          LD->replaceAllUsesWith(St->getValueOperand());
          Dead.push_back(LD);
          ++N;
        }
        if (A != AliasResult::NoAlias)
          break;
        continue;
      }
      if (It->mayWriteToMemory())
        break;
    }
  }
  for (Instruction *I : Dead)
    I->eraseFromParent();
  Dead.clear();
  for (Instruction &I : *B) {
    auto *S1 = dyn_cast<StoreInst>(&I);
    if (!S1 || !S1->isSimple())
      continue;
    MemoryLocation L1 = MemoryLocation::get(S1);
    for (auto It = std::next(S1->getIterator()); It != B->end(); ++It) {
      if (auto *S2 = dyn_cast<StoreInst>(&*It)) {
        AliasResult A = AA.alias(MemoryLocation::get(S2), L1);
        if (A == AliasResult::MustAlias && S2->getValueOperand()->getType() == S1->getValueOperand()->getType()) {
          Dead.push_back(S1);
          ++N;
        }
        if (A != AliasResult::NoAlias)
          break;
        continue;
      }
      if (auto *LD = dyn_cast<LoadInst>(&*It)) {
        if (LD->isSimple() && AA.alias(MemoryLocation::get(LD), L1) == AliasResult::NoAlias)
          continue;
        break;
      }
      if (It->mayReadOrWriteMemory() || It->mayThrow())
        break;
    }
  }
  for (Instruction *I : Dead)
    I->eraseFromParent();
  return N;
}

static double T(const Counts &C, unsigned F) {
  double A = (double(F) * C.Np + C.Ns) / 8.0, M = (double(F) * C.Mp + C.Ms) / 4.0, D = double(F) * C.Dp + C.Ds;
  return std::max({A, M, D}) / F;
}
// the vectoriser's route after a jam by F: the inner counter in the lanes (L per register); extends of loaded values
// become one $cast each
static double TVec(const Counts &C, unsigned F, unsigned L) {
  double A = (double(F) * (C.Np + C.ExtP) + C.Ns + C.ExtS) / 8.0, M = (double(F) * C.Mp + C.Ms) / 4.0;
  return std::max(A, M) / F / L;
}
// lanes mode, jam by K: the copies in the lanes, G = K / L vector groups; shared values are scalars (typed loads
// extend for free) broadcast as the $replicate operand
static double TLanes(const Counts &C, unsigned K, unsigned L) {
  double G = double(K) / L;
  double A = (G * C.Np + C.Ns) / 8.0, M = C.Ms / 4.0;
  return std::max(A, M) / K;
}
} // namespace

PreservedAnalyses APARAJamPlanPass::run(Function &Fn, FunctionAnalysisManager &FAM) {
  if (!APARAJamPlan || Fn.isDeclaration())
    return PreservedAnalyses::all();
  auto &LI = FAM.getResult<LoopAnalysis>(Fn);
  auto &SE = FAM.getResult<ScalarEvolutionAnalysis>(Fn);
  auto &DT = FAM.getResult<DominatorTreeAnalysis>(Fn);
  auto &AC = FAM.getResult<AssumptionAnalysis>(Fn);
  auto &TTI = FAM.getResult<TargetIRAnalysis>(Fn);
  auto &DI = FAM.getResult<DependenceAnalysis>(Fn);
  auto &ORE = FAM.getResult<OptimizationRemarkEmitterAnalysis>(Fn);
  auto &AA = FAM.getResult<AAManager>(Fn);
  bool Changed = false;
  // collect first: the transformation changes the loop tree
  SmallVector<Loop *, 8> Cands;
  for (Loop *L : LI.getLoopsInPreorder())
    if (L->getSubLoops().size() == 1 && L->getSubLoops()[0]->isInnermost())
      Cands.push_back(L);
  for (Loop *L : Cands) {
    Loop *S = L->getSubLoops()[0];
    std::string HName = L->getHeader()->getName().str();      // L may be deleted by a full unroll (B-LI)
    auto Say = [&](const Twine &W) {
      if (JPTrace)
        errs() << "apara-jam " << Fn.getName() << " " << HName << ": " << W << "\n";
    };
    if (findStringMetadataForLoop(L, "llvm.loop.unroll_and_jam.disable") ||
        findStringMetadataForLoop(L, "llvm.loop.unroll.disable") ||
        findStringMetadataForLoop(L, "llvm.loop.unroll.count")) {
      Say("program asked for something: keep it");
      continue;
    }
    Changed |= simplifyLoop(L, &DT, &LI, &SE, &AC, nullptr, false);
    // LCSSA for the whole loop tree around the nest: UnrollAndJamLoop asserts it for the loop containing L as well
    // (2026-11-25: m057_gru_like, a jam nest inside a time-step loop, hit the assertion -- LLVM's own pass gets it
    // from the loop pass manager)
    Loop *Top = L;
    while (Top->getParentLoop())
      Top = Top->getParentLoop();
    if (Top != L)
      Changed |= simplifyLoop(Top, &DT, &LI, &SE, &AC, nullptr, false);
    Changed |= formLCSSARecursively(*Top, DT, &LI, &SE);
    if (S->getNumBlocks() != 1 || !L->getLoopPreheader() || !L->getLoopLatch() || !L->getExitingBlock() ||
        !S->getLoopPreheader()) {
      Say("not the simple form (inner loop with one block, outer loop with one exit)");
      continue;
    }
    bool Call = false;
    for (BasicBlock *B : L->blocks())
      for (Instruction &I : *B)
        if (isa<CallBase>(I) && !isa<IntrinsicInst>(I))
          Call = true;
    if (Call) {
      Say("call in the nest");
      continue;
    }
    Counts C;
    std::string Why;
    if (!classify(L, S, SE, AA, C, Why)) {
      Say(Why);
      continue;
    }
    unsigned TC = SE.getSmallConstantTripCount(L, L->getLoopLatch());
    unsigned TM = SE.getSmallConstantTripMultiple(L, L->getLoopLatch());
    double T1 = T(C, 1), Best = T1;
    unsigned F = 1;
    for (unsigned K = 2; K <= JPMax; K *= 2) {
      if (TM % K || (TC && K > TC))
        break;                                                  // no remainder loop
      if (K * 2 * (C.PerCopyPhis + C.OuterInputs) + C.Streams > 28)
        break;                                                  // 28 pool registers
      double TK = T(C, K);
      if (TK <= 0.9 * Best) {                                  // each doubling must earn 10 % (size, registers)
        Best = TK;
        F = K;
      }
    }
    if (JPForce > 1 && !(TM % JPForce) && !(TC && JPForce > TC)) {
      F = JPForce;
      Best = T(C, F) * 0.5;                                     // measurement: pass the gain test below
      T1 = std::max(T1, T(C, F));
    }
    // lanes mode (-apara-jam-lanes): owner hand study 058 -- the hand code keeps 16 pixels in 8 vi32 accumulators and
    // streams q (mean / scale broadcast): no horizontal sum per pixel, the q work shared by all 16
    bool Lanes = false;
    unsigned FL = 0;
    double TL = 0, TN = 0;
    if (JPLanes && C.Mp == 0 && C.Dp == 0 && C.Ds == 0 && C.PerCopyPhis && C.LaneBits && C.OuterContig &&
        !C.Stores) {
      unsigned L = 64 / C.LaneBits;
      TN = TVec(C, F, L);
      double BestL = 1e30;
      for (unsigned K = 2 * L; K <= JPLanesMax; K *= 2) {
        if (TM % K || (TC && K > TC))
          break;
        unsigned G = K / L;
        if (G * (C.PerCopyPhis + C.OuterInputs) + C.Streams + 2 > 28)
          break;                                                // 28 pool registers
        double TK = TLanes(C, K, L);
        if (TK <= 0.9 * BestL) {
          BestL = TK;
          FL = K;
        }
      }
      if (FL && BestL <= 0.9 * TN) {
        Lanes = true;
        TL = BestL;
      }
    }
    if (Lanes) {
      F = FL;
      Best = 0;                                                 // decided by the lanes model
    }
    std::string Info;
    raw_string_ostream OS(Info);
    OS << "Ns " << C.Ns << " Np " << C.Np << " Ms " << C.Ms << " Mp " << C.Mp << " Ds " << C.Ds << " Dp " << C.Dp
       << " phis " << C.PerCopyPhis << " outer-in " << C.OuterInputs << " streams " << C.Streams << " stores " << C.Stores << " shared " << C.SharedStores << " chained " << C.ChainedStores << " cross " << C.CrossCopy << " TC " << TC
       << " TM " << TM << " T1 " << T1 << " -> F " << F << " T " << Best;
    if (JPLanes)
      OS << " | lanes: bits " << C.LaneBits << " contig " << C.OuterContig << " ext " << C.ExtS << "/" << C.ExtP
         << " vec-route " << TN << (Lanes ? " -> LANES F " + std::to_string(FL) + " T " + std::to_string(TL) : "");
    // The copies would store the same location (C[i][j] += ... jammed over k) and the inner loop is short: LLVM fully
    // unrolls it and keeps the whole row in registers across the outer loop (LICM promotion) -- already the register
    // tile, with no load / store in the outer loop at all. Jamming blocks that full unroll (measured 2026-11-25:
    // matmul16 16x16 x2.07 / x2.69). That happens when the row is whole 8-byte registers (no scalar remainder after
    // the vectoriser: gemm's 25-element row leaves one, is not promoted, and jam wins there, x0.448) and fits in half
    // of the 28 pool registers (14 x 8 bytes).
    unsigned STC = SE.getSmallConstantTripCount(S);
    unsigned RowBytes = STC * C.SharedStoreBytes;
    if (C.SharedStores && STC && RowBytes % 8 == 0 && RowBytes <= 14 * 8) {
      Say(OS.str() + " (short inner loop with a same-location store: LLVM keeps the row in registers)");
      continue;
    }
    if (C.CrossCopy) {
      Say(OS.str() + " (per-copy store may reach another copy's data: copies stay in order)");
      continue;
    }
    if (!Lanes && (F < 2 || Best > 0.9 * T1)) {
      Say(OS.str() + " (no gain)");
      continue;
    }
    if (!isSafeToUnrollAndJam(L, SE, DT, DI, LI)) {
      Say(OS.str() + " (LLVM: not safe)");
      continue;
    }
    Loop *Epi = nullptr;
    LoopUnrollResult R = UnrollAndJamLoop(L, F, TC, TM, /*UnrollRemainder=*/false, &LI, &SE, &DT, &AC, &TTI, &ORE, &Epi);
    unsigned Fw = 0;
    // after every jam: merge the copies' equal counters, address arithmetic and loads (2026-11-25: 058's two copies
    // loaded g_mean / g_scale / g_bias twice -- the sharing the model counts never happened); store forwarding only
    // with -apara-jam-plan-forward
    // TC == F: LLVM fully unrolls the outer loop and deletes L from LoopInfo (L->isInvalid()); only the jammed inner
    // loop S is left. Touching L then asserted in getSubLoops (HIL Phase A B-LI, 2026-11-29: c002 c006 c028, TC 4
    // F 4). -apara-jam-plan-full-fix: merge on S, no lanes metadata on the deleted outer loop.
    bool Full = R == LoopUnrollResult::FullyUnrolled && JPFullFix;
    if (R != LoopUnrollResult::Unmodified && JPMerge) {
      if (Full) {
        if (!S->isInvalid())
          Fw += forwardSameAddress(S, AA, SE, JPForward && C.SharedStores);
      } else
        for (Loop *Sub : L->getSubLoops())
          Fw += forwardSameAddress(Sub, AA, SE, JPForward && C.SharedStores);
    }
    Say(OS.str() + (R == LoopUnrollResult::Unmodified ? " (LLVM refused)" : " JAMMED fwd " + std::to_string(Fw)) +
        (Full ? " (outer loop fully unrolled)" : ""));
    if (R != LoopUnrollResult::Unmodified)
      Changed = true;
    if (Lanes && R != LoopUnrollResult::Unmodified && !Full) {
      // the vectorisers: the inner loop stays scalar (its values are broadcast), the SLP vectoriser packs the copies
      // (it carries out this decision: APARA's SLPVectorizer reads apara.slp.lanes)
      addStringMetadataToLoop(L, "apara.slp.lanes");
      for (Loop *Sub : L->getSubLoops()) {
        addStringMetadataToLoop(Sub, "llvm.loop.vectorize.width", 1);
        addStringMetadataToLoop(Sub, "llvm.loop.interleave.count", 1);
      }
    }
  }
  return Changed ? PreservedAnalyses::none() : PreservedAnalyses::all();
}
