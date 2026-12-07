//===-- APARAAliasVersion.cpp - run-time alias checks for hot loops ---------===//
// IPB Target 1b / memory order (2026-11-21, owner: "test it, see if this can work on the unseen ones").
// Measured: in single-block loops of real-world held-out code, waiting for memory order costs 18 % of ticks
// (memorder_cost.py); static alias analysis cannot help (C type rules allow the aliasing: e.g. stores through a
// `great *` parameter vs loads from an `unsigned long` global array), dev what-if `restrict` = -38..-41 % on ndes.
// This pass gives the loop a RUN-TIME answer, at object granularity:
//   * every memory access of the loop gets a range with loop-invariant bounds:
//       - pointer = loop-invariant base + constant offset  -> [base + lo, base + hi)  (merged per base)
//       - otherwise, an identified object of known size (global variable, static alloca) -> the whole object
//   * every pair (store range, other range) on different bases that alias analysis cannot separate is checked once
//     before the loop: end1 <= start2 || end2 <= start1 (unsigned addresses);
//   * the loop is cloned; the fast copy runs when all checks pass and its accesses carry scoped-noalias metadata
//     (one scope per range group), the original copy runs otherwise. With -apara-alias-version the schedulers also
//     use alias analysis (APARASubtarget::useAA), so the packer can move loads past those stores.
// A loop is left alone if any access has no describable range, it calls a function, it is not in loop-simplify form
// with one exit block, or it has no pair to check. Literature: run-time disambiguation / loop versioning (Nicolau,
// "Run-time disambiguation: coping with statically unpredictable dependencies", IEEE TC 1989; LLVM LoopVersioning,
// LoopAccessAnalysis memchecks -- here at object granularity, because the indices are data, not affine).
#include "APARA.h"
#include "llvm/ADT/SmallVector.h"
#include "llvm/Analysis/AliasAnalysis.h"
#include "llvm/Analysis/BlockFrequencyInfo.h"
#include "llvm/Analysis/LoopInfo.h"
#include "llvm/Analysis/MemoryBuiltins.h"
#include "llvm/Analysis/ScalarEvolution.h"
#include "llvm/Analysis/ValueTracking.h"
#include "llvm/IR/Dominators.h"
#include "llvm/IR/IRBuilder.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/MDBuilder.h"
#include "llvm/Pass.h"
#include "llvm/Support/CommandLine.h"
namespace llvm { extern cl::opt<bool> APARAAliasVersion; }
#include "llvm/Transforms/Utils/BasicBlockUtils.h"
#include "llvm/Transforms/Utils/Cloning.h"
#include "llvm/Transforms/Utils/LoopSimplify.h"
#include "llvm/Transforms/Utils/LoopUtils.h"
#include "llvm/Transforms/Utils/ScalarEvolutionExpander.h"
#include "llvm/Analysis/ScalarEvolutionExpressions.h"
#include "llvm/Transforms/Utils/ValueMapper.h"
using namespace llvm;

cl::opt<bool> llvm::APARAAliasVersion("apara-alias-version", cl::init(false),
    cl::desc("APARA IPB: run-time alias checks for innermost loops (object-granularity versioning, scoped-noalias "
             "fast copy) + alias analysis in the schedulers (APARAAliasVersion.cpp)"));
static cl::opt<bool> AliasVersionTrace("apara-alias-version-trace", cl::init(false),
    cl::desc("print each versioned / refused loop"));

namespace {
struct Range {                                  // [Lo, Hi) as integer (address) SCEVs, invariant in the loop
  const SCEV *Key;                              // pointer base: accesses with the same base share one range
  const SCEV *Lo, *Hi;
  bool Written = false;
  bool TripDependent = false;                   // bounds computed from a run-time trip count (expensive check)
};

struct APARAAliasVersionPass : public FunctionPass {
  static char ID;
  APARAAliasVersionPass() : FunctionPass(ID) {}
  StringRef getPassName() const override { return "APARA run-time alias checks"; }
  void getAnalysisUsage(AnalysisUsage &AU) const override {
    AU.addRequired<LoopInfoWrapperPass>();
    AU.addRequired<DominatorTreeWrapperPass>();
    AU.addRequired<AAResultsWrapperPass>();
    AU.addRequired<ScalarEvolutionWrapperPass>();
    AU.addRequired<BlockFrequencyInfoWrapperPass>();
  }
  BlockFrequencyInfo *BFI = nullptr;

  // The range of one access, with loop-invariant bounds: (1) loop-invariant base + constant offset; (2) an affine
  // address recurrence of this loop with a computable trip count (start .. value at the last iteration, as
  // LoopAccessAnalysis does); (3) the whole identified object (global variable, static alloca) of known size.
  static bool rangeOf(Instruction *I, const DataLayout &DL, Loop *L, ScalarEvolution &SE, Range &R) {
    Value *P = getLoadStorePointerOperand(I);
    Type *Ty = isa<LoadInst>(I) ? I->getType() : cast<StoreInst>(I)->getValueOperand()->getType();
    TypeSize TS = DL.getTypeStoreSize(Ty);
    if (TS.isScalable())
      return false;
    Type *IntPtr = DL.getIntPtrType(P->getType());
    const SCEV *Size = SE.getConstant(IntPtr, TS.getFixedValue());
    auto Int = [&](const SCEV *X) { return SE.getPtrToIntExpr(X, IntPtr); };
    APInt Off(DL.getIndexTypeSizeInBits(P->getType()), 0);
    Value *B = P->stripAndAccumulateConstantOffsets(DL, Off, /*AllowNonInbounds=*/true);
    if (L->isLoopInvariant(B)) {
      const SCEV *BS = SE.getSCEV(B);
      const SCEV *Lo = SE.getAddExpr(Int(BS), SE.getConstant(IntPtr, Off.getSExtValue()));
      if (isa<SCEVCouldNotCompute>(Lo))
        return false;
      R = {SE.getPointerBase(BS), Lo, SE.getAddExpr(Lo, Size)};
      return true;
    }
    const SCEV *S = SE.getSCEV(P);
    if (auto *AR = dyn_cast<SCEVAddRecExpr>(S)) {
      const SCEV *BTC = SE.getBackedgeTakenCount(L);
      if (AR->getLoop() == L && AR->isAffine() && isa<SCEVConstant>(AR->getStepRecurrence(SE)) &&
          !isa<SCEVCouldNotCompute>(BTC)) {
        const SCEV *First = Int(AR->getStart()), *Last = Int(AR->evaluateAtIteration(BTC, SE));
        if (!isa<SCEVCouldNotCompute>(First) && !isa<SCEVCouldNotCompute>(Last)) {
          R = {SE.getPointerBase(S), SE.getUMinExpr(First, Last), SE.getAddExpr(SE.getUMaxExpr(First, Last), Size)};
          R.TripDependent = !isa<SCEVConstant>(BTC);
          return true;
        }
      }
    }
    const Value *O = getUnderlyingObject(P);
    uint64_t OSize = 0;
    if (auto *G = dyn_cast<GlobalVariable>(O)) {
      if (!G->getValueType()->isSized())
        return false;
      OSize = DL.getTypeAllocSize(G->getValueType());
    } else if (auto *A = dyn_cast<AllocaInst>(O)) {
      std::optional<TypeSize> AS = A->getAllocationSize(DL);
      if (!AS || AS->isScalable())
        return false;
      OSize = AS->getFixedValue();
    } else {
      return false;
    }
    const SCEV *OS = SE.getSCEV(const_cast<Value *>(O));
    const SCEV *Lo = Int(OS);
    if (isa<SCEVCouldNotCompute>(Lo))
      return false;
    R = {SE.getPointerBase(OS), Lo, SE.getAddExpr(Lo, SE.getConstant(IntPtr, OSize))};
    return true;
  }

  bool versionLoop(Loop *L, LoopInfo &LI, DominatorTree &DT, AAResults &AA, ScalarEvolution &SE) {
    Function &F = *L->getHeader()->getParent();
    const DataLayout &DL = F.getParent()->getDataLayout();
    auto Refuse = [&](const char *Why) {
      if (AliasVersionTrace)
        errs() << "alias-version " << F.getName() << " " << L->getHeader()->getName() << ": " << Why << "\n";
      return false;
    };
    if (!L->isLoopSimplifyForm() || !L->getExitBlock() || !L->getLoopPreheader())
      return Refuse("not simplify form / several exit blocks");
    SmallVector<Instruction *, 16> Mem;
    for (BasicBlock *BB : L->blocks())
      for (Instruction &I : *BB) {
        if (isa<CallBase>(I) && I.mayReadOrWriteMemory())
          return Refuse("call in loop");            // calls that touch no memory (e.g. vector intrinsics) are fine
        if (I.mayReadOrWriteMemory() && !isa<CallBase>(I)) {
          if (!isa<LoadInst>(I) && !isa<StoreInst>(I))
            return Refuse("other memory instruction");
          if (cast<Instruction>(I).isVolatile())
            return Refuse("volatile");
          Mem.push_back(&I);
        }
      }
    // range groups
    SmallVector<Range, 8> Groups;
    DenseMap<Instruction *, unsigned> GroupOf;
    for (Instruction *I : Mem) {
      Range R;
      if (!rangeOf(I, DL, L, SE, R))
        return Refuse("access without a loop-invariant range");
      unsigned G = Groups.size();
      for (unsigned K = 0; K < Groups.size(); ++K)
        if (Groups[K].Key == R.Key)
          G = K;
      if (G == Groups.size())
        Groups.push_back(R);
      else {
        Groups[G].Lo = SE.getUMinExpr(Groups[G].Lo, R.Lo);
        Groups[G].Hi = SE.getUMaxExpr(Groups[G].Hi, R.Hi);
      }
      Groups[G].Written |= isa<StoreInst>(I);
      Groups[G].TripDependent |= R.TripDependent;
      GroupOf[I] = G;
    }
    // pairs that alias analysis cannot separate (at least one written)
    SmallVector<std::pair<unsigned, unsigned>, 8> Pairs;
    for (unsigned A = 0; A < Groups.size(); ++A)
      for (unsigned B = A + 1; B < Groups.size(); ++B) {
        if (!Groups[A].Written && !Groups[B].Written)
          continue;
        bool May = false;
        for (Instruction *X : Mem)
          for (Instruction *Y : Mem)
            if (GroupOf[X] == A && GroupOf[Y] == B && (isa<StoreInst>(X) || isa<StoreInst>(Y)) &&
                !AA.isNoAlias(MemoryLocation::get(X), MemoryLocation::get(Y)))
              May = true;
        if (May)
          Pairs.push_back({A, B});
      }
    if (Pairs.empty())
      return Refuse("nothing to check");
    // profitability (v3, after acc22 pr20527_1 +43 %): the check runs once per loop entry, a chain of about
    // 3 + ceil(log2(pairs)) bundles plus its branch (address, compare, or, and-tree); each iteration of the fast copy
    // saves at least one bundle when memory order bound it. Version only if the expected trip count (constant, else
    // LLVM's block-frequency ratio header / preheader) exceeds that cost -- machine model, no tuned constant.
    {
      unsigned CheckBundles = 4 + Log2_32_Ceil(Pairs.size());
      uint64_t Trip = SE.getSmallConstantTripCount(L);
      // v4 (acc22 pr20527_1 +43 %, 3 iterations): bounds from a RUN-TIME trip count make the check long (trip count,
      // both ends, min / max) and the static frequency estimate (~30 iterations) is no evidence -> such loops are
      // versioned only with a compile-time trip count
      for (auto [A, B] : Pairs)
        if (!Trip && (Groups[A].TripDependent || Groups[B].TripDependent))
          return Refuse("range depends on a run-time trip count");
      if (!Trip) {
        uint64_t PH = BFI->getBlockFreq(L->getLoopPreheader()).getFrequency();
        uint64_t H = BFI->getBlockFreq(L->getHeader()).getFrequency();
        Trip = PH ? H / PH : 0;
      }
      if (Trip <= CheckBundles)
        return Refuse("expected trip count too small for the check");
    }
    // every bound must be expandable in the preheader (checked before the CFG changes)
    {
      SCEVExpander Probe(SE, DL, "alias.probe");
      Instruction *PT = L->getLoopPreheader()->getTerminator();
      for (auto [A, B] : Pairs)
        for (const SCEV *X : {Groups[A].Lo, Groups[A].Hi, Groups[B].Lo, Groups[B].Hi})
          if (!Probe.isSafeToExpandAt(X, PT))
            return Refuse("range not expandable");
    }
    // the check, in the preheader
    formLCSSARecursively(*L, DT, &LI, &SE);
    BasicBlock *CheckBB = L->getLoopPreheader();
    BasicBlock *OrigPH = SplitBlock(CheckBB, CheckBB->getTerminator(), &DT, &LI, nullptr, "alias.orig.ph");
    SCEVExpander Exp(SE, DL, "alias.ver");
    Instruction *At = CheckBB->getTerminator();
    IRBuilder<> Bld(At);
    Type *IntPtr = DL.getIntPtrType(F.getContext());
    auto E = [&](const SCEV *X) { return Exp.expandCodeFor(X, IntPtr, At); };
    Value *Ok = nullptr;
    for (auto [A, B] : Pairs) {
      const Range &RA = Groups[A], &RB = Groups[B];
      Value *C = Bld.CreateOr(Bld.CreateICmpULE(E(RA.Hi), E(RB.Lo)), Bld.CreateICmpULE(E(RB.Hi), E(RA.Lo)),
                              "alias.disjoint");
      Ok = Ok ? Bld.CreateAnd(Ok, C) : C;
    }
    // the fast copy
    ValueToValueMapTy VMap;
    SmallVector<BasicBlock *, 8> NewBlocks;
    Loop *Fast = cloneLoopWithPreheader(OrigPH, CheckBB, L, VMap, ".fast", &LI, &DT, NewBlocks);
    remapInstructionsInBlocks(NewBlocks, VMap);
    BasicBlock *FastPH = cast<BasicBlock>(VMap[OrigPH]);
    Instruction *T = CheckBB->getTerminator();
    BranchInst::Create(FastPH, OrigPH, Ok, CheckBB);
    T->eraseFromParent();
    BasicBlock *Exit = L->getExitBlock();
    for (PHINode &P : Exit->phis()) {
      unsigned N = P.getNumIncomingValues();
      for (unsigned K = 0; K < N; ++K) {
        BasicBlock *In = P.getIncomingBlock(K);
        if (!L->contains(In))
          continue;
        Value *V = P.getIncomingValue(K);
        Value *NV = VMap.count(V) ? (Value *)VMap[V] : V;
        P.addIncoming(NV, cast<BasicBlock>(VMap[In]));
      }
    }
    DT.changeImmediateDominator(Exit, CheckBB);
    // scoped noalias in the fast copy: one scope per group; a group's accesses are noalias with every other group
    MDBuilder MDB(F.getContext());
    MDNode *Domain = MDB.createAnonymousAliasScopeDomain("apara.alias.version");
    SmallVector<MDNode *, 8> Scope;
    for (unsigned K = 0; K < Groups.size(); ++K)
      Scope.push_back(MDB.createAnonymousAliasScope(Domain));
    for (Instruction *I : Mem) {
      auto *C = cast<Instruction>(VMap[I]);
      unsigned G = GroupOf[I];
      SmallVector<Metadata *, 8> Others;
      for (auto [A, B] : Pairs)
        if (A == G || B == G)
          Others.push_back(Scope[A == G ? B : A]);
      if (Others.empty())
        continue;
      C->setMetadata(LLVMContext::MD_alias_scope,
                     MDNode::concatenate(C->getMetadata(LLVMContext::MD_alias_scope), MDNode::get(F.getContext(), {Scope[G]})));
      C->setMetadata(LLVMContext::MD_noalias,
                     MDNode::concatenate(C->getMetadata(LLVMContext::MD_noalias), MDNode::get(F.getContext(), Others)));
    }
    (void)Fast;
    if (AliasVersionTrace)
      errs() << "alias-version " << F.getName() << " " << L->getHeader()->getName() << ": versioned, " << Pairs.size()
             << " check(s), " << Groups.size() << " group(s)\n";
    return true;
  }

  bool runOnFunction(Function &F) override {
    if (skipFunction(F))
      return false;
    auto &LI = getAnalysis<LoopInfoWrapperPass>().getLoopInfo();
    auto &DT = getAnalysis<DominatorTreeWrapperPass>().getDomTree();
    auto &AA = getAnalysis<AAResultsWrapperPass>().getAAResults();
    auto &SE = getAnalysis<ScalarEvolutionWrapperPass>().getSE();
    BFI = &getAnalysis<BlockFrequencyInfoWrapperPass>().getBFI();
    SmallVector<Loop *, 8> Inner;
    for (Loop *L : LI.getLoopsInPreorder())
      if (L->isInnermost())
        Inner.push_back(L);
    bool Changed = false;
    for (Loop *L : Inner) {
      if (versionLoop(L, LI, DT, AA, SE)) {
        Changed = true;
        SE.forgetLoop(L);
      }
    }
    return Changed;
  }
};
} // namespace
char APARAAliasVersionPass::ID = 0;
FunctionPass *llvm::createAPARAAliasVersion() { return new APARAAliasVersionPass(); }
