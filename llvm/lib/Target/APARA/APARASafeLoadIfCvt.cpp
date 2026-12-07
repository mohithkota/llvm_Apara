//===-- APARASafeLoadIfCvt.cpp - if-convert guarded loads with a safe address ===//
// EXPERIMENT (2026-11-24, opt-in -apara-safe-load-ifcvt). LLVM's if-converters refuse an arm that loads ("won't
// speculate load", ~250 refusals on 100 ML programs): the address may be invalid when the condition is false, e.g.
// the padding taps of a convolution `if (iy >= 0 && iy < H && ...) acc += in[iy*W + ix] * f`.
// APARA has no memory protection, but an address outside the program's data is still not a valid C access, so the
// load is made SAFE instead of assumed safe: it reads the same global at its byte offset clamped into the object,
//      off' = umin(ptrtoint(p) - ptrtoint(@g), sizeof(@g) - width)      (any value lands inside @g)
// and its value is only used through `select(c, ...)`, i.e. only when the original program would have loaded it.
// Triangle BB -> Then -> Merge (Then's only predecessor BB, only successor Merge): Then may hold loads from globals of
// known size and side-effect-free, non-trapping instructions; no stores, calls, volatile / atomic accesses, divisions.
// Then's instructions move into BB (loads with the clamped address), Merge's phis become selects, the branch goes.
// Cost (APARA model): a taken / not-taken branch closes a bundle and keeps the loop multi-block; the conversion adds
// 4 instructions per load and one select per phi; limited to 16 instructions and 4 loads per arm.
// Literature: if-conversion / predication (Allen et al. 1983; Mahlke et al. 1992), safe speculative loads via
// address clamping (bounds-clamped access as in GPU / WebAssembly bounds-check-free code generation).
#include "APARA.h"
#include "APARAVaStart.h"
#include "llvm/Analysis/ValueTracking.h"
#include "llvm/Analysis/LoopInfo.h"
#include "llvm/Analysis/ScalarEvolution.h"
#include "llvm/Analysis/ScalarEvolutionExpressions.h"
#include <functional>
#include <cmath>
#include "llvm/IR/IRBuilder.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/IntrinsicInst.h"
#include "llvm/IR/Module.h"
#include "llvm/Support/CommandLine.h"
#include "llvm/Support/raw_ostream.h"
using namespace llvm;

cl::opt<bool> llvm::APARASafeLoadIfCvt("apara-safe-load-ifcvt", cl::init(false),
    cl::desc("APARA experiment: if-convert arms that load, reading from an address clamped into the loaded global "
             "(APARASafeLoadIfCvt.cpp)"));
static cl::opt<bool> SLTrace("apara-safe-load-ifcvt-trace", cl::init(false), cl::desc("APARA: print decisions"));

static GlobalVariable *objectOf(Value *P, uint64_t &Size, const DataLayout &DL) {
  auto *G = dyn_cast<GlobalVariable>(getUnderlyingObject(P, 12));
  if (!G || !G->hasInitializer() || G->isThreadLocal() || G->hasSection())
    return nullptr;
  Size = DL.getTypeAllocSize(G->getValueType());
  return Size ? G : nullptr;
}


// value of S with chosen iteration indices of loops (constant trip counts); nullopt if not evaluable
static std::optional<APInt> evalS(const SCEV *S, DenseMap<const Loop *, uint64_t> &Idx, ScalarEvolution &SE, int D = 0) {
  if (D > 16) return std::nullopt;
  if (auto *C = dyn_cast<SCEVConstant>(S)) return C->getAPInt();
  if (auto *A = dyn_cast<SCEVAddRecExpr>(S)) {
    auto It = Idx.find(A->getLoop());
    auto St = evalS(A->getStart(), Idx, SE, D + 1);
    auto *Step = dyn_cast<SCEVConstant>(A->getStepRecurrence(SE));
    if (It == Idx.end() || !St || !Step || !A->isAffine()) return std::nullopt;
    return *St + Step->getAPInt() * APInt(St->getBitWidth(), It->second);
  }
  if (auto *N = dyn_cast<SCEVNAryExpr>(S)) {
    std::optional<APInt> Acc;
    for (const SCEV *Op : N->operands()) {
      auto V = evalS(Op, Idx, SE, D + 1);
      if (!V) return std::nullopt;
      if (!Acc) { Acc = *V; continue; }
      if (isa<SCEVAddExpr>(N)) *Acc += *V; else if (isa<SCEVMulExpr>(N)) *Acc *= *V;
      else if (isa<SCEVSMaxExpr>(N)) { if (V->sgt(*Acc)) Acc = *V; } else if (isa<SCEVSMinExpr>(N)) { if (V->slt(*Acc)) Acc = *V; }
      else if (isa<SCEVUMaxExpr>(N)) { if (V->ugt(*Acc)) Acc = *V; } else if (isa<SCEVUMinExpr>(N)) { if (V->ult(*Acc)) Acc = *V; }
      else return std::nullopt;
    }
    return Acc;
  }
  if (auto *X = dyn_cast<SCEVCastExpr>(S)) {
    auto V = evalS(X->getOperand(), Idx, SE, D + 1);
    if (!V) return std::nullopt;
    unsigned W = SE.getTypeSizeInBits(X->getType());
    if (isa<SCEVSignExtendExpr>(X)) return V->sext(W);
    if (isa<SCEVZeroExtendExpr>(X)) return V->zext(W);
    if (isa<SCEVTruncateExpr>(X)) return V->trunc(W);
    return std::nullopt;
  }
  return std::nullopt;
}

// fraction of the iterations of the enclosing loops (constant trip counts; grid of <= 16 points per loop, 3 deep)
// at which the condition is true; leaves = icmps combined by and / or; nullopt if not countable
static std::optional<double> trueFraction(Value *Cond, BasicBlock *BB, LoopInfo &LI, ScalarEvolution &SE) {
  SmallVector<const Loop *, 4> Chain;
  for (const Loop *L = LI.getLoopFor(BB); L && Chain.size() < 3; L = L->getParentLoop()) Chain.push_back(L);
  if (Chain.empty()) return std::nullopt;
  SmallVector<SmallVector<uint64_t, 16>, 4> Pts;
  for (const Loop *L : Chain) {
    unsigned T = SE.getSmallConstantTripCount(L);
    if (!T) return std::nullopt;
    SmallVector<uint64_t, 16> V; unsigned N = std::min(T, 16u);
    for (unsigned K = 0; K < N; ++K) V.push_back(N == T ? K : uint64_t(K) * (T - 1) / (N - 1));
    Pts.push_back(V);
  }
  std::function<std::optional<bool>(Value *, DenseMap<const Loop *, uint64_t> &)> EvalC =
      [&](Value *V, DenseMap<const Loop *, uint64_t> &Idx) -> std::optional<bool> {
    if (auto *C = dyn_cast<ConstantInt>(V)) return !C->isZero();
    if (auto *IC = dyn_cast<ICmpInst>(V)) {
      if (!IC->getOperand(0)->getType()->isIntegerTy()) return std::nullopt;
      auto A = evalS(SE.getSCEV(IC->getOperand(0)), Idx, SE), B = evalS(SE.getSCEV(IC->getOperand(1)), Idx, SE);
      if (!A || !B) return std::nullopt;
      return ICmpInst::compare(*A, *B, IC->getPredicate());
    }
    if (auto *BO = dyn_cast<BinaryOperator>(V))
      if (BO->getType()->isIntegerTy(1) && (BO->getOpcode() == Instruction::And || BO->getOpcode() == Instruction::Or)) {
        auto X = EvalC(BO->getOperand(0), Idx), Y = EvalC(BO->getOperand(1), Idx);
        if (!X || !Y) return std::nullopt;
        return BO->getOpcode() == Instruction::And ? (*X && *Y) : (*X || *Y);
      }
    if (auto *Sel = dyn_cast<SelectInst>(V)) {          // logical and / or
      auto Cc = EvalC(Sel->getCondition(), Idx);
      if (!Cc) return std::nullopt;
      return EvalC(*Cc ? Sel->getTrueValue() : Sel->getFalseValue(), Idx);
    }
    return std::nullopt;
  };
  uint64_t Tot = 0, Hit = 0; DenseMap<const Loop *, uint64_t> Idx; bool Fail = false;
  std::function<void(unsigned)> Rec = [&](unsigned D) {
    if (Fail) return;
    if (D == Chain.size()) { auto R = EvalC(Cond, Idx); if (!R) { Fail = true; return; } ++Tot; Hit += *R; return; }
    for (uint64_t K : Pts[D]) { Idx[Chain[D]] = K; Rec(D + 1); }
  };
  Rec(0);
  if (Fail || !Tot) return std::nullopt;
  return double(Hit) / Tot;
}

static bool convertTriangle(BranchInst *Br, const DataLayout &DL, Function &F, LoopInfo &LI, ScalarEvolution &SE) {
  if (!Br->isConditional())
    return false;
  BasicBlock *BB = Br->getParent();
  for (unsigned S = 0; S < 2; ++S) {
    BasicBlock *Then = Br->getSuccessor(S), *Merge = Br->getSuccessor(1 - S);
    if (Then == Merge || Then->getSinglePredecessor() != BB || Then->getSingleSuccessor() != Merge)
      continue;
    unsigned N = 0, Loads = 0;
    bool Ok = true;
    for (Instruction &I : *Then) {
      if (I.isTerminator() || isa<DbgInfoIntrinsic>(I))
        continue;
      ++N;
      if (auto *LI = dyn_cast<LoadInst>(&I)) {
        uint64_t Sz;
        if (!LI->isSimple() || !LI->getType()->isSized() || !objectOf(LI->getPointerOperand(), Sz, DL) ||
            DL.getTypeStoreSize(LI->getType()) > Sz)
          Ok = false;
        ++Loads;
        continue;
      }
      if (isa<PHINode>(I) || I.mayHaveSideEffects() || I.mayReadOrWriteMemory() || !isSafeToSpeculativelyExecute(&I))
        Ok = false;
    }
    // values defined in Then must be used only in Then or by Merge's phis
    for (Instruction &I : *Then)
      for (User *U : I.users())
        if (auto *UI = dyn_cast<Instruction>(U))
          if (UI->getParent() != Then && !(isa<PHINode>(UI) && UI->getParent() == Merge))
            Ok = false;
    if (!Ok || N == 0 || N > 16 || Loads > 4)
      continue;
    // cost (APARA): before = 1 branch bundle + p x the arm's bundles; after = the converted arm always
    // (its N instructions + 4 per load + 1 select per phi, over 8 slots). p = the fraction of iterations whose
    // condition sends control into the arm, counted over the loops' iteration space; unknown -> assumed 1/2.
    double P = 0.5;
    if (auto Fr = trueFraction(Br->getCondition(), BB, LI, SE)) P = S == 0 ? *Fr : 1 - *Fr;
    unsigned Phis = 0;
    for (PHINode &Ph : Merge->phis()) { (void)Ph; ++Phis; }
    double ArmB = std::ceil(N / 8.0), ConvB = (N + 4.0 * Loads + Phis) / 8.0;
    if (ConvB >= 1.0 + P * ArmB) {
      if (SLTrace)
        errs() << "apara-safe-load-ifcvt " << F.getName() << ": " << Then->getName() << " keep (p " << P << ")\n";
      continue;
    }
    if (SLTrace)
      errs() << "apara-safe-load-ifcvt " << F.getName() << ": " << Then->getName() << " (" << N << " instr, " << Loads
             << " loads, p " << P << ") -> select\n";
    // move Then's instructions before the branch; loads get a clamped address
    Value *C = Br->getCondition();
    IRBuilder<> IB(Br);
    Type *IntPtr = DL.getIntPtrType(F.getContext());
    SmallVector<Instruction *, 16> Move;
    for (Instruction &I : *Then)
      if (!I.isTerminator())
        Move.push_back(&I);
    for (Instruction *I : Move) {
      I->moveBefore(Br);
      if (auto *LI = dyn_cast<LoadInst>(I)) {
        uint64_t Sz;
        GlobalVariable *G = objectOf(LI->getPointerOperand(), Sz, DL);
        uint64_t W = DL.getTypeStoreSize(LI->getType());
        IB.SetInsertPoint(LI);
        Value *Off = IB.CreateSub(IB.CreatePtrToInt(LI->getPointerOperand(), IntPtr), IB.CreatePtrToInt(G, IntPtr));
        Value *Cl = IB.CreateBinaryIntrinsic(Intrinsic::umin, Off, ConstantInt::get(IntPtr, Sz - W));
        Value *NP = IB.CreateGEP(IB.getInt8Ty(), G, Cl, "safe.addr");
        LI->setOperand(LI->getPointerOperandIndex(), NP);
        LI->setMetadata(LLVMContext::MD_tbaa, nullptr);         // the clamped access may read another element
      }
    }
    // Merge's phis: value from Then when C (S == 0: Then is the true successor), else the value from BB
    IB.SetInsertPoint(Br);
    for (PHINode &P : Merge->phis()) {
      Value *VT = P.getIncomingValueForBlock(Then), *VE = P.getIncomingValueForBlock(BB);
      Value *Sel;
      // accumulation `acc' = c ? acc + x : acc` -> `acc + (c ? x : 0)`: the select stays off the accumulator's
      // dependence chain (one step per term) and the sum stays a plain reduction for the vectorisers
      auto *Add = dyn_cast<BinaryOperator>(VT);
      Value *X = nullptr;
      if (Add && Add->getType()->isIntegerTy() && (Add->getOpcode() == Instruction::Add ||
                                                   Add->getOpcode() == Instruction::Or ||
                                                   Add->getOpcode() == Instruction::Xor)) {
        if (Add->getOperand(0) == VE) X = Add->getOperand(1);
        else if (Add->getOperand(1) == VE) X = Add->getOperand(0);
      }
      if (X && Add->hasOneUse()) {
        Value *Zero = Constant::getNullValue(X->getType());
        Value *XS = S == 0 ? IB.CreateSelect(C, X, Zero) : IB.CreateSelect(C, Zero, X);
        Sel = IB.CreateBinOp(Add->getOpcode(), VE, XS);
      } else
        Sel = S == 0 ? IB.CreateSelect(C, VT, VE) : IB.CreateSelect(C, VE, VT);
      P.removeIncomingValue(Then, false);
      P.setIncomingValue(P.getBasicBlockIndex(BB), Sel);
    }
    // BB now falls into Merge; Then becomes dead
    BranchInst::Create(Merge, Br);
    Br->eraseFromParent();
    Then->getTerminator()->eraseFromParent();
    new UnreachableInst(F.getContext(), Then);
    return true;
  }
  return false;
}

PreservedAnalyses APARASafeLoadIfCvtPass::run(Function &F, FunctionAnalysisManager &FAM) {
  if (!APARASafeLoadIfCvt || F.isDeclaration())
    return PreservedAnalyses::all();
  const DataLayout &DL = F.getParent()->getDataLayout();
  bool Changed = false;
  for (bool Again = true; Again;) {
    Again = false;
    auto &LI = FAM.getResult<LoopAnalysis>(F);
    auto &SE = FAM.getResult<ScalarEvolutionAnalysis>(F);
    for (BasicBlock &BB : F)
      if (auto *Br = dyn_cast<BranchInst>(BB.getTerminator()))
        if (convertTriangle(Br, DL, F, LI, SE)) {
          FAM.invalidate(F, PreservedAnalyses::none());
          Again = Changed = true;
          break;
        }
  }
  return Changed ? PreservedAnalyses::none() : PreservedAnalyses::all();
}
