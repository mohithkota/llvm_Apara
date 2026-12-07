//===-- APARAStoreIfCvt.cpp - if-conversion of arms with stores (experiment) ===//
// EXPERIMENT (2026-11-22, opt-in -apara-ifcvt-stores): measure the ticks / instructions trade of if-converting
// conditional arms that store (owner decision pending: PORT_CHECKLIST row 19 was held because instructions rise).
//
//   if (c) { ...; *p = v; ... }      ->      ...; old = *p; *p = c ? v : old; ...      (no branch)
//
// Legality (all must hold, else the arm is left alone):
//  * a triangle BB -> T -> M (T's only predecessor is BB, T's only successor is M, BB branches to T or M);
//  * T has no calls, volatile / atomic accesses, or instructions that may trap other than the loads / stores below;
//  * every load in T is safe to execute unconditionally (isSafeToSpeculativelyExecute: dereferenceable), or reads an
//    address that BB already accessed unconditionally;
//  * every store in T writes an address that BB already LOADED OR STORED unconditionally (same SSA pointer, or the
//    same SCEV), of the same size, not a constant global: the address is valid on the not-taken path (APARA: no
//    memory protection, one thread), and storing back the value just loaded leaves memory unchanged there (single thread);
//  * size cap: at most 16 instructions and 4 stores in T (one bundle holds 4 memory operations).
// Phis in M become selects. Correct by construction: on the taken path every store writes v; on the other path it
// writes the value the location already holds, read immediately before (program order kept).
// Literature: store speculation / predication (Mahlke et al. 1992 hyperblocks; GCC -ftree-loop-if-convert-stores).
#include "APARA.h"
#include "APARAVaStart.h"
#include "llvm/Analysis/BlockFrequencyInfo.h"
#include "llvm/Analysis/BranchProbabilityInfo.h"
#include "llvm/Analysis/LoopInfo.h"
#include "llvm/Analysis/ScalarEvolution.h"
#include "llvm/Analysis/ScalarEvolutionExpressions.h"
#include "llvm/Analysis/ValueTracking.h"
#include "llvm/ADT/SmallPtrSet.h"
#include "llvm/IR/Dominators.h"
#include "llvm/IR/IRBuilder.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/IntrinsicInst.h"
#include "llvm/IR/PassManager.h"
#include "llvm/Support/CommandLine.h"
#include "llvm/Support/raw_ostream.h"
using namespace llvm;

cl::opt<bool> llvm::APARAIfCvtStores("apara-ifcvt-stores", cl::init(false),
    cl::desc("APARA experiment: if-convert conditional arms with stores (*p = c ? v : *p) when the address is "
             "accessed unconditionally before the branch (APARAStoreIfCvt.cpp)"));

// Writing back the value just read is harmless at any address the block already accessed: APARA has no memory
// protection, one thread, and data memory is RAM (machine facts). Constant globals are still excluded (the compiler
// may assume they are never stored to).
static cl::opt<unsigned> IfCvtStoresModel("apara-ifcvt-stores-model", cl::init(1),
    cl::desc("APARA store if-conversion cost model: 1 = loop-level, always assumes overlapping iterations, 2 = overlap "
             "only when the loop can overlap (single exit + computable trip count, so LLVM unrolls / pipelines it), "
             "else the branch-free body costs one iteration's full dependence depth; machine-scale instruction count "
             "(PART B, 2026-11-23)"));
static cl::opt<bool> IfCvtStoresAll("apara-ifcvt-stores-all", cl::init(false),
    cl::desc("APARA experiment: convert every legal arm (no profitability check; measurement only)"));
static cl::opt<bool> IfCvtStoresTrace("apara-ifcvt-stores-trace", cl::init(false),
    cl::desc("APARA: print each store if-conversion decision (expected bundles with / without the branch)"));

// APARA cost of a straight-line region (machine model: 8 issue slots, 4 memory lanes, unit latency, a result is
// usable one bundle later): max(ceil(N / 8), ceil(memory ops / 4), dependence depth). Values defined outside the
// region are ready at its start. ExtraStores: for each store of the arm, the added `old = load p` and
// `select(c, v, old)` (the store waits for both). CondDepth (out): depth of V when it is the branch condition.
namespace {
struct RegionCost {
  unsigned N = 0, Mem = 0, Depth = 0;
  DenseMap<const Value *, unsigned> D;
  unsigned depthOf(const Value *V) const { auto It = D.find(V); return It == D.end() ? 0 : It->second; }
  void add(const Instruction &I, unsigned Extra = 0) {
    if (isa<PHINode>(I) || I.isTerminator() || isa<DbgInfoIntrinsic>(I) || isa<BitCastInst>(I))
      return;
    // model 2: count what becomes an APARA instruction -- a constant-index GEP folds into [r+imm], a trunc is free
    // and an extension of a loaded value is done by the load itself ($ld ($i32) / ($u8) ... extends); the value
    // passes through with its operand's depth
    if (IfCvtStoresModel >= 2) {
      bool Free = false;
      if (auto *G = dyn_cast<GetElementPtrInst>(&I))
        Free = G->hasAllConstantIndices();
      else if (isa<TruncInst>(I))
        Free = true;
      else if ((isa<SExtInst>(I) || isa<ZExtInst>(I)) && isa<LoadInst>(I.getOperand(0)))
        Free = true;
      if (Free) {
        D[&I] = depthOf(I.getOperand(0));
        return;
      }
    }
    unsigned Dep = 0;
    for (const Value *Op : I.operands())
      Dep = std::max(Dep, depthOf(Op));
    unsigned My = Dep + 1 + Extra;
    D[&I] = My;
    Depth = std::max(Depth, My);
    ++N;
    if (isa<LoadInst>(I) || isa<StoreInst>(I))
      ++Mem;
  }
  double bundles() const {
    return std::max<double>({double((N + 7) / 8), double((Mem + 3) / 4), double(Depth), 1.0});
  }
};
} // namespace

static bool writableObject(const Value *P) {
  const Value *O = getUnderlyingObject(P);
  if (auto *G = dyn_cast<GlobalVariable>(O))
    return !G->isConstant();
  return true;
}

// Loop-level model (2026-11-22): the gain of removing a branch from an innermost loop body is that unrolled copies
// of the then single-block body overlap -- an iteration then costs max(resources, loop-carried chain), not its full
// depth (the same reason LLVM's SelectOptimize uses the loop critical path). Per iteration of L:
//   before = sum over L's blocks of freq(block) / freq(header) * cost(block)     (blocks run one after another)
//   after  = max(ceil(N'/8), ceil(M'/4), RecMII', remaining conditional branches + 1)
// N', M' = L's instructions / memory ops with the arm's stores becoming load + select + store; RecMII' = the longest
// chain from a header phi to its own back-edge value. Returns false when L is not an innermost loop.

static bool loopCosts(Loop *L, BasicBlock *BB, BasicBlock *T, BlockFrequencyInfo &BFI, ScalarEvolution &SE,
                      double &Before, double &After) {
  if (!L || !L->isInnermost())
    return false;
  double HF = double(BFI.getBlockFreq(L->getHeader()).getFrequency());
  if (HF <= 0)
    return false;
  Before = 0;
  unsigned N = 0, Mem = 0, Branches = 0;
  for (BasicBlock *B : L->blocks()) {
    RegionCost RC;
    for (Instruction &I : *B)
      RC.add(I);
    double C = RC.bundles();
    if (auto *Br = dyn_cast<BranchInst>(B->getTerminator()))
      if (Br->isConditional()) {
        C = std::max(C, double(RC.depthOf(Br->getCondition()) + 1));
        if (B != BB)
          ++Branches;
      }
    Before += double(BFI.getBlockFreq(B).getFrequency()) / HF * C;
    N += RC.N; Mem += RC.Mem;
    if (B == T)
      for (Instruction &I : *B)
        if (isa<StoreInst>(I)) { N += 2; Mem += 1; }
  }
  // RecMII': longest chain header phi -> its back-edge value, through the merged body (blocks in loop order)
  unsigned Rec = 1;
  BasicBlock *Latch = L->getLoopLatch();
  for (PHINode &Ph : L->getHeader()->phis()) {
    if (!Latch || Ph.getBasicBlockIndex(Latch) < 0)
      continue;
    DenseMap<const Value *, unsigned> D;
    D[&Ph] = 0;
    for (BasicBlock *B : L->blocks())
      for (Instruction &I : *B) {
        if (&I == &Ph || isa<PHINode>(I) || I.isTerminator())
          continue;
        int Best = -1;
        for (const Value *Op : I.operands()) {
          auto It = D.find(Op);
          if (It != D.end())
            Best = std::max(Best, int(It->second));
        }
        if (Best >= 0)
          D[&I] = Best + 1 + ((B == T && isa<StoreInst>(I)) ? 2 : 0);
      }
    auto It = D.find(Ph.getIncomingValueForBlock(Latch));
    if (It != D.end())
      Rec = std::max(Rec, It->second);
  }
  After = std::max<double>({double((N + 7) / 8), double((Mem + 3) / 4), double(Rec), double(Branches + 1)});
  if (IfCvtStoresModel >= 2) {
    // Can the branch-free body's iterations overlap? Only if LLVM can unroll / pipeline the loop: one exiting block
    // and a trip count SCEV can compute. Otherwise each iteration runs alone and costs its full dependence depth
    // (machine model: unit latency, a branch needs its condition one bundle earlier).
    bool CanOverlap = L->getExitingBlock() && !isa<SCEVCouldNotCompute>(SE.getBackedgeTakenCount(L));
    if (!CanOverlap) {
      RegionCost Body;
      for (BasicBlock *B : L->blocks())
        for (Instruction &I : *B) {
          if (B == T && isa<StoreInst>(I)) {               // old = load p ; select ; store (chain +2)
            Body.N += 2; Body.Mem += 1;
            Body.add(I, 2);
            continue;
          }
          Body.add(I);
        }
      unsigned CondD = 0;
      for (BasicBlock *B : L->blocks())
        if (auto *Br = dyn_cast<BranchInst>(B->getTerminator()))
          if (Br->isConditional() && B != BB)
            CondD = std::max(CondD, Body.depthOf(Br->getCondition()));
      After = std::max({After, Body.bundles(), double(CondD + 1)});
    }
  }
  return true;
}

static bool tryTriangle(BasicBlock *BB, ScalarEvolution &SE, BranchProbabilityInfo &BPI, LoopInfo &LI,
                        BlockFrequencyInfo &BFI, unsigned Phase) {
  auto *Br = dyn_cast<BranchInst>(BB->getTerminator());
  if (!Br || !Br->isConditional())
    return false;
  for (unsigned K = 0; K < 2; ++K) {
    BasicBlock *T = Br->getSuccessor(K), *M = Br->getSuccessor(1 - K);
    if (T == BB || M == BB || T == M || T->getSinglePredecessor() != BB || T->getSingleSuccessor() != M)
      continue;
    // addresses BB touches unconditionally (before its terminator)
    SmallVector<std::pair<Value *, Type *>, 8> Seen;
    for (Instruction &I : *BB) {
      if (auto *L = dyn_cast<LoadInst>(&I))
        if (L->isSimple())
          Seen.push_back({L->getPointerOperand(), L->getType()});
      if (auto *S = dyn_cast<StoreInst>(&I))
        if (S->isSimple())
          Seen.push_back({S->getPointerOperand(), S->getValueOperand()->getType()});
    }
    auto Covered = [&](Value *P, Type *Ty) {
      if (!writableObject(P))
        return false;
      for (auto &[Q, QT] : Seen) {
        if (QT != Ty)
          continue;
        if (Q == P)
          return true;
        if (SE.isSCEVable(P->getType()) && SE.getSCEV(P) == SE.getSCEV(Q))
          return true;
      }
      return false;
    };
    unsigned N = 0, Stores = 0;
    bool OK = true;
    for (Instruction &I : *T) {
      if (I.isTerminator())
        break;
      if (++N > 16) { OK = false; break; }
      if (isa<PHINode>(&I)) { OK = false; break; }
      if (auto *S = dyn_cast<StoreInst>(&I)) {
        // the pointer must be available in BB (defined outside T) and covered
        auto *PI = dyn_cast<Instruction>(S->getPointerOperand());
        if (!S->isSimple() || (PI && PI->getParent() == T) ||
            !Covered(S->getPointerOperand(), S->getValueOperand()->getType()) || ++Stores > 4) {
          OK = false; break;
        }
        continue;
      }
      if (auto *L = dyn_cast<LoadInst>(&I)) {
        auto *PI = dyn_cast<Instruction>(L->getPointerOperand());
        bool Avail = !PI || PI->getParent() != T;
        if (L->isSimple() && (isSafeToSpeculativelyExecute(L) || (Avail && Covered(L->getPointerOperand(), L->getType()))))
          continue;
        OK = false; break;
      }
      if (I.mayHaveSideEffects() || !isSafeToSpeculativelyExecute(&I)) { OK = false; break; }
    }
    if (!OK || Stores == 0)
      continue;                                    // store-free arms: LLVM's own if-conversion already handles them
    // hybrid launch point (2026-11-23): in the early phase, arms in innermost loops that CAN overlap (one exit,
    // computable trip count -- LLVM will unroll them) are left for the later phase, which sees them after unrolling
    // ... unless a stored location is read by another iteration (store p, load p + k*step, k != 0: SCEV distance a
    // non-zero constant) -- then the iterations cannot overlap anyway, nothing is gained by waiting, and later passes
    // (jump threading) may reshape the arm beyond recognition
    if (Phase == 1)
      if (Loop *L = LI.getLoopFor(BB))
        if (L->isInnermost() && L->getExitingBlock() && !isa<SCEVCouldNotCompute>(SE.getBackedgeTakenCount(L))) {
          bool Carried = false;
          for (Instruction &I : *T)
            if (auto *St = dyn_cast<StoreInst>(&I)) {
              const SCEV *SP = SE.getSCEV(St->getPointerOperand());
              for (BasicBlock *LB : L->blocks())
                for (Instruction &J : *LB)
                  if (auto *Ld = dyn_cast<LoadInst>(&J)) {
                    const SCEV *Dst = SE.getMinusSCEV(SE.getSCEV(Ld->getPointerOperand()), SP);
                    if (auto *C = dyn_cast<SCEVConstant>(Dst))
                      if (!C->getValue()->isZero())
                        Carried = true;
                  }
            }
          if (!Carried)
            continue;
        }
    // profitability (policy steps 3-4): expected bundles per execution of BB, with and without the branch
    {
      RegionCost Head, Arm, Merged;
      for (Instruction &I : *BB) { Head.add(I); Merged.add(I); }
      unsigned CondD = Head.depthOf(Br->getCondition());
      double WithBr = std::max(Head.bundles(), double(CondD + 1));   // condition ready one bundle before the branch
      for (Instruction &I : *T) {
        Arm.add(I);
        if (auto *S = dyn_cast<StoreInst>(&I)) {
          // old = load p ; v' = select(c, v, old) ; store v' -- the store waits for load and select
          unsigned PD = Merged.depthOf(S->getPointerOperand());
          unsigned VD = std::max({Merged.depthOf(S->getValueOperand()), CondD, PD + 1});
          Merged.N += 2; Merged.Mem += 1;
          unsigned My = VD + 2;
          Merged.D[S] = My; Merged.Depth = std::max(Merged.Depth, My); ++Merged.N; ++Merged.Mem;
          continue;
        }
        Merged.add(I);
      }
      double P = BPI.getEdgeProbability(BB, T).getNumerator() /
                 double(BranchProbability::getDenominator());
      double Before = WithBr + P * Arm.bundles(), After = Merged.bundles();
      bool LoopLevel = loopCosts(LI.getLoopFor(BB), BB, T, BFI, SE, Before, After);
      bool Take = IfCvtStoresAll || After < Before;
      if (IfCvtStoresTrace)
        errs() << "apara-ifcvt-stores: " << BB->getParent()->getName() << " " << BB->getName()
               << (LoopLevel ? " [loop]" : " [block]") << " p=" << P
               << " before=" << Before << " after=" << After << (Take ? " CONVERT" : " keep") << "\n";
      if (!Take)
        continue;
    }
    // transform: move T's body into BB (before the branch), stores become store(select(c, v, load p))
    Value *C = Br->getCondition();
    IRBuilder<> B(Br);
    if (K == 1)
      C = B.CreateNot(C, "apara.sc.not");
    SmallVector<Instruction *, 16> Body;
    for (Instruction &I : *T)
      if (!I.isTerminator())
        Body.push_back(&I);
    for (Instruction *I : Body) {
      if (auto *S = dyn_cast<StoreInst>(I)) {
        B.SetInsertPoint(Br);
        LoadInst *Old = B.CreateLoad(S->getValueOperand()->getType(), S->getPointerOperand(), "apara.sc.old");
        Old->setAlignment(S->getAlign());
        Old->copyMetadata(*S, {LLVMContext::MD_tbaa});
        Value *Sel = B.CreateSelect(C, S->getValueOperand(), Old, "apara.sc.v");
        S->moveBefore(Br);
        S->setOperand(0, Sel);
        continue;
      }
      I->moveBefore(Br);
    }
    // phis in M: incoming from T -> select(c, vT, vBB)
    for (PHINode &Ph : M->phis()) {
      int IT = Ph.getBasicBlockIndex(T), IB = Ph.getBasicBlockIndex(BB);
      if (IT < 0)
        continue;
      Value *VT = Ph.getIncomingValue(IT);
      if (IB >= 0) {
        B.SetInsertPoint(Br);
        Value *Sel = B.CreateSelect(C, VT, Ph.getIncomingValue(IB), "apara.sc.phi");
        Ph.setIncomingValue(IB, Sel);
        Ph.removeIncomingValue(IT, false);
      } else {
        Ph.setIncomingBlock(IT, BB);
      }
    }
    B.SetInsertPoint(Br);
    B.CreateBr(M);
    Br->eraseFromParent();
    T->eraseFromParent();
    return true;
  }
  return false;
}

PreservedAnalyses APARAStoreIfCvtPass::run(Function &F, FunctionAnalysisManager &FAM) {
  if (!APARAIfCvtStores || F.isDeclaration())
    return PreservedAnalyses::all();
  bool Changed = false, Again = true;
  SmallPtrSet<BasicBlock *, 16> Kept;              // arms refused by the cost rule: not asked again
  while (Again) {
    Again = false;
    auto &SE = FAM.getResult<ScalarEvolutionAnalysis>(F);
    auto &BPI = FAM.getResult<BranchProbabilityAnalysis>(F);
    auto &LI = FAM.getResult<LoopAnalysis>(F);
    auto &BFI = FAM.getResult<BlockFrequencyAnalysis>(F);
    for (BasicBlock &BB : F) {
      if (Kept.contains(&BB))
        continue;
      if (tryTriangle(&BB, SE, BPI, LI, BFI, Phase)) {
        Again = Changed = true;
        FAM.invalidate(F, PreservedAnalyses::none());
        break;
      }
      Kept.insert(&BB);
    }
  }
  if (!Changed)
    return PreservedAnalyses::all();
  return PreservedAnalyses::none();
}
