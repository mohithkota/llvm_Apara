//===-- APARAPadCopy.cpp - padded copies remove border tests ---------------===//
// EXPERIMENT (2026-11-24, opt-in -apara-pad-copy). Zero-padded stencils / convolutions guard every tap:
//     for y, x: for ky, kx: { iy = y + ky*d - r; ix = x + kx*d - r;
//                             if (iy >= 0 && iy < H && ix >= 0 && ix < W) acc += in[iy*W + ix] * f[ky][kx]; }
// The independent hand-written version copies the input into a buffer with zero borders and reads it without
// tests (IPB 7.2 vs 1.5). This pass does that (array padding / halo regions), proven, not pattern-guessed.
// Runs EARLY (peephole point of the simplification pipeline: tap loops still loops, checks still one condition).
//  * arm block T: reached from the loop body through a chain of conditional branches (each block of the chain has a
//    single predecessor, the chain starts at a block that dominates the innermost loop's latch); its join M has an
//    accumulator phi whose every non-T incoming is the same value A, and T gives A + g(ld) with g(0) = 0 (casts and
//    multiplies only); T may also hold loads PROVEN in bounds at every point (e.g. the filter) and arithmetic;
//  * ld reads a global G of known size at an affine offset over nested loops (constant trip counts); a row length
//    W (dividing G's size) splits every loop coefficient into a row step and a small column step;
//  * PROOF at every point of the iteration space: "T is reached" == "(row, column) inside the H x W array";
//  * the loop nest writes nothing that may be G (stores only to other globals, no writing calls).
// Rewrite: zero-initialised global G.pad ((H+pT+pB) x (W+pL+pR)); a copy loop G -> interior before the nest; in M,
// acc_new = A + g(load G.pad[...]) recomputed unconditionally (addresses re-expanded from SCEV); the old arm is
// dead and SimplifyCFG removes the checks. Cost: copies H*W per nest entry vs removed checked iterations (>= 2x).
#include "APARA.h"
#include "APARAVaStart.h"
#include "llvm/Analysis/LoopInfo.h"
#include "llvm/Analysis/ScalarEvolution.h"
#include "llvm/Analysis/ScalarEvolutionExpressions.h"
#include "llvm/Analysis/ValueTracking.h"
#include "llvm/IR/Dominators.h"
#include "llvm/IR/IRBuilder.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/Module.h"
#include "llvm/Support/CommandLine.h"
#include "llvm/Support/raw_ostream.h"
#include "llvm/Transforms/Utils/BasicBlockUtils.h"
#include "llvm/Transforms/Utils/ScalarEvolutionExpander.h"
#include "llvm/Transforms/Utils/ValueMapper.h"
#include <functional>
using namespace llvm;

cl::opt<bool> llvm::APARAPadCopy("apara-pad-copy", cl::init(false),
    cl::desc("APARA experiment: zero-padded copies of 2-D inputs remove proven border tests (APARAPadCopy.cpp)"));
static cl::opt<bool> PCTrace("apara-pad-copy-trace", cl::init(false), cl::desc("APARA: print decisions"));
static cl::opt<std::string> PCDump("apara-pad-copy-dump", cl::init(""), cl::desc("APARA: print this function as the pass sees it (debug)"));

namespace {
using IdxMap = DenseMap<const Loop *, uint64_t>;

static std::optional<APInt> evalS(const SCEV *S, IdxMap &Idx, ScalarEvolution &SE, int D = 0) {
  if (D > 20) return std::nullopt;
  if (auto *C = dyn_cast<SCEVConstant>(S)) return C->getAPInt();
  if (auto *A = dyn_cast<SCEVAddRecExpr>(S)) {
    auto It = Idx.find(A->getLoop());
    auto St = evalS(A->getStart(), Idx, SE, D + 1);
    auto *Step = dyn_cast<SCEVConstant>(A->getStepRecurrence(SE));
    if (It == Idx.end() || !St || !Step || !A->isAffine()) return std::nullopt;
    return *St + Step->getAPInt().sextOrTrunc(St->getBitWidth()) * APInt(St->getBitWidth(), It->second);
  }
  if (auto *N = dyn_cast<SCEVNAryExpr>(S)) {
    std::optional<APInt> Acc;
    for (const SCEV *Op : N->operands()) {
      auto V = evalS(Op, Idx, SE, D + 1);
      if (!V) return std::nullopt;
      if (!Acc) { Acc = *V; continue; }
      if (V->getBitWidth() != Acc->getBitWidth()) return std::nullopt;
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
  }
  return std::nullopt;
}

static std::optional<bool> evalCond(Value *V, IdxMap &Idx, ScalarEvolution &SE, int D = 0) {
  if (D > 12) return std::nullopt;
  if (auto *C = dyn_cast<ConstantInt>(V)) return !C->isZero();
  if (auto *IC = dyn_cast<ICmpInst>(V)) {
    if (!IC->getOperand(0)->getType()->isIntegerTy()) return std::nullopt;
    auto A = evalS(SE.getSCEV(IC->getOperand(0)), Idx, SE), B = evalS(SE.getSCEV(IC->getOperand(1)), Idx, SE);
    if (!A || !B || A->getBitWidth() != B->getBitWidth()) return std::nullopt;
    return ICmpInst::compare(*A, *B, IC->getPredicate());
  }
  if (auto *BO = dyn_cast<BinaryOperator>(V))
    if (BO->getType()->isIntegerTy(1) && (BO->getOpcode() == Instruction::And || BO->getOpcode() == Instruction::Or ||
                                          BO->getOpcode() == Instruction::Xor)) {
      auto X = evalCond(BO->getOperand(0), Idx, SE, D + 1), Y = evalCond(BO->getOperand(1), Idx, SE, D + 1);
      if (!X || !Y) return std::nullopt;
      return BO->getOpcode() == Instruction::And ? (*X && *Y) : BO->getOpcode() == Instruction::Or ? (*X || *Y) : (*X != *Y);
    }
  if (auto *Sel = dyn_cast<SelectInst>(V)) {
    auto C = evalCond(Sel->getCondition(), Idx, SE, D + 1);
    if (!C) return std::nullopt;
    return evalCond(*C ? Sel->getTrueValue() : Sel->getFalseValue(), Idx, SE, D + 1);
  }
  return std::nullopt;
}

struct Arm {
  BasicBlock *T, *M; PHINode *Acc; Value *A; Instruction *VT; LoadInst *Ld;
  SmallVector<std::pair<BranchInst *, BasicBlock *>, 8> Path;   // (branch, successor taken towards T)
  SmallVector<const Loop *, 6> Loops;                           // outer -> inner, from the load's address
  SmallVector<int64_t, 6> Coef;                                 // element step per loop
  int64_t C0;                                                   // element offset at all-zero iterations
  GlobalVariable *G = nullptr; const Loop *Root = nullptr;
  int64_t W = 0, H = 0, Dy = 0, Dx = 0, pT = 0, pB = 0, pL = 0, pR = 0; uint64_t Pts = 0;
  SmallVector<int64_t, 6> RowS, ColS;
};
} // namespace

PreservedAnalyses APARAPadCopyPass::run(Function &F, FunctionAnalysisManager &FAM) {
  if (!APARAPadCopy || F.isDeclaration())
    return PreservedAnalyses::all();
  if (!PCDump.empty() && F.getName() == PCDump) F.print(errs());
  auto &LI = FAM.getResult<LoopAnalysis>(F);
  auto &SE = FAM.getResult<ScalarEvolutionAnalysis>(F);
  auto &DT = FAM.getResult<DominatorTreeAnalysis>(F);
  const DataLayout &DL = F.getParent()->getDataLayout();
  auto No = [&](BasicBlock *T, const char *W) { if (PCTrace) errs() << "apara-pad-copy " << F.getName() << ": " << T->getName() << ": " << W << "\n"; };
  bool Changed = false;
  SmallVector<Arm, 16> Proven;
  SmallVector<BasicBlock *, 32> Cands;
  for (BasicBlock &BB : F) Cands.push_back(&BB);
  for (BasicBlock *T : Cands) {
    // --- arm shape
    BasicBlock *Pred = T->getSinglePredecessor(), *M = T->getSingleSuccessor();
    if (!Pred || !M || M == T) continue;
    auto *PB = dyn_cast<BranchInst>(Pred->getTerminator());
    if (!PB || !PB->isConditional()) continue;
    const Loop *Inner = LI.getLoopFor(T);
    if (!Inner || !Inner->getLoopLatch()) { No(T, "no loop / latch"); continue; }
    Arm R; R.T = T; R.M = M; R.Acc = nullptr; R.Ld = nullptr;
    bool Ok = true;
    for (Instruction &I : *T) {
      if (I.isTerminator()) continue;
      if (auto *L = dyn_cast<LoadInst>(&I)) { if (!L->isSimple()) Ok = false; continue; }
      if (I.mayHaveSideEffects() || I.mayReadOrWriteMemory() || !isSafeToSpeculativelyExecute(&I) || isa<PHINode>(I)) Ok = false;
    }
    if (!Ok) { No(T, "arm instructions"); continue; }
    for (PHINode &P : M->phis()) {
      auto *I = dyn_cast<Instruction>(P.getIncomingValueForBlock(T));
      if (I && I->getParent() == T) { if (R.Acc) Ok = false; R.Acc = &P; R.VT = I; }
    }
    if (!Ok || !R.Acc) continue;
    // every non-T incoming of the accumulator phi: one value A; other phis: identical on all paths
    R.A = nullptr;
    for (unsigned K = 0; K < R.Acc->getNumIncomingValues(); ++K) {
      if (R.Acc->getIncomingBlock(K) == T) continue;
      Value *V = R.Acc->getIncomingValue(K);
      if (!R.A) R.A = V; else if (R.A != V) Ok = false;
    }
    for (PHINode &P : M->phis())
      if (&P != R.Acc)
        for (unsigned K = 1; K < P.getNumIncomingValues(); ++K)
          if (P.getIncomingValue(K) != P.getIncomingValue(0)) Ok = false;
    if (!Ok || !R.A) { No(T, "phis"); continue; }
    // VT = A + term, term reaches exactly one load through casts / multiplies; that load is the padded one
    auto *Add = dyn_cast<BinaryOperator>(R.VT);
    if (!Add || Add->getOpcode() != Instruction::Add || (Add->getOperand(0) != R.A && Add->getOperand(1) != R.A)) { No(T, "not acc + term"); continue; }
    Value *Term = Add->getOperand(0) == R.A ? Add->getOperand(1) : Add->getOperand(0);
    SmallVector<LoadInst *, 2> Found;
    std::function<bool(Value *)> Reach = [&](Value *V) -> bool {
      auto *I = dyn_cast<Instruction>(V);
      if (!I) return false;
      if (auto *L = dyn_cast<LoadInst>(I)) { Found.push_back(L); return true; }
      if (isa<CastInst>(I)) return Reach(I->getOperand(0));
      if (auto *B = dyn_cast<BinaryOperator>(I))
        if (B->getOpcode() == Instruction::Mul) { bool a = Reach(B->getOperand(0)), b = Reach(B->getOperand(1)); return a || b; }
      return false;
    };
    if (!Reach(Term) || Found.empty()) { No(T, "term not g(load)"); continue; }
    // the padded load: the one from a global whose address is an affine chain with a row structure
    for (LoadInst *L : Found) {
      auto *G = dyn_cast<GlobalVariable>(getUnderlyingObject(L->getPointerOperand(), 12));
      if (!G || !G->hasInitializer() || G->hasSection()) continue;
      const SCEV *Off = SE.getMinusSCEV(SE.getSCEV(L->getPointerOperand()), SE.getSCEV(G));
      SmallVector<const Loop *, 6> Ls; SmallVector<int64_t, 6> Cs; const SCEV *S = Off; bool Aff = true;
      while (auto *AR = dyn_cast<SCEVAddRecExpr>(S)) {
        auto *St = dyn_cast<SCEVConstant>(AR->getStepRecurrence(SE));
        if (!AR->isAffine() || !St) { Aff = false; break; }
        Ls.push_back(AR->getLoop()); Cs.push_back(St->getAPInt().getSExtValue()); S = AR->getStart();
      }
      auto *C0 = dyn_cast<SCEVConstant>(S);
      if (!Aff || !C0 || Ls.size() < 2) continue;
      std::reverse(Ls.begin(), Ls.end()); std::reverse(Cs.begin(), Cs.end());
      int64_t ES = DL.getTypeStoreSize(L->getType()), c0 = C0->getAPInt().getSExtValue();
      bool Div = c0 % ES == 0;
      for (int64_t &c : Cs) { if (c % ES) Div = false; else c /= ES; }
      if (!Div) continue;
      R.Ld = L; R.Loops = Ls; R.Coef = Cs; R.C0 = c0 / ES;
      break;
    }
    if (!R.Ld) { No(T, "no affine 2-D load"); continue; }
    // the iteration space = EVERY loop from the outermost address loop down to the arm's own loop (the checks may
    // use counters that the address does not); a loop absent from the address has coefficient 0
    {
      const Loop *Outer = R.Loops.front();
      SmallVector<const Loop *, 6> All;
      bool SeenOuter = false;
      for (const Loop *L = LI.getLoopFor(T); L; L = L->getParentLoop()) {
        if (SeenOuter && !SE.getSmallConstantTripCount(L)) break;   // beyond the address loops: constant trips only
        All.push_back(L);
        if (L == Outer) SeenOuter = true;
      }
      if (!SeenOuter) { No(T, "address loop does not contain the arm"); continue; }
      std::reverse(All.begin(), All.end());
      SmallVector<int64_t, 6> Co;
      bool Cov = true;
      for (const Loop *L : All) {
        int64_t c = 0;
        for (unsigned K = 0; K < R.Loops.size(); ++K) if (R.Loops[K] == L) c = R.Coef[K];
        Co.push_back(c);
      }
      for (const Loop *L : R.Loops) if (!llvm::is_contained(All, L)) Cov = false;
      if (!Cov) { No(T, "address uses a loop outside the arm's nest"); continue; }
      R.Loops = All; R.Coef = Co;
    }
    auto *G = cast<GlobalVariable>(getUnderlyingObject(R.Ld->getPointerOperand(), 12));
    int64_t ES = DL.getTypeStoreSize(R.Ld->getType()), NElem = int64_t(DL.getTypeAllocSize(G->getValueType())) / ES;
    // row length: the largest coefficient magnitude that divides the array and splits every coefficient
    int64_t W = 0;
    for (int64_t c : R.Coef) {
      int64_t a = c < 0 ? -c : c;
      if (a < 2 || NElem % a) continue;
      bool Fits = true;
      for (int64_t d : R.Coef) { int64_t q = (d >= 0 ? d + a / 2 : d - a / 2) / a, b = d - q * a; if (b <= -(a + 1) / 2 || b >= (a + 1) / 2) Fits = false; }
      if (Fits && a > W) W = a;
    }
    if (!W) { No(T, "no row length"); continue; }
    int64_t H = NElem / W;
    SmallVector<int64_t, 6> RowS, ColS;
    for (int64_t d : R.Coef) { int64_t q = (d >= 0 ? d + W / 2 : d - W / 2) / W; RowS.push_back(q); ColS.push_back(d - q * W); }
    int64_t Dy = (R.C0 >= 0 ? R.C0 + W / 2 : R.C0 - W / 2) / W, Dx = R.C0 - Dy * W;
    // --- path of checks from a block that runs every iteration
    BasicBlock *Cur = T; const Loop *In = LI.getLoopFor(T);
    while (true) {
      BasicBlock *P = Cur->getSinglePredecessor();
      if (!P) { Ok = DT.dominates(Cur, In->getLoopLatch()); break; }
      auto *Br = dyn_cast<BranchInst>(P->getTerminator());
      if (!Br) { Ok = false; break; }
      if (Br->isConditional()) R.Path.push_back({Br, Cur});
      if (P == In->getHeader() || !In->contains(P)) break;   // every check up to the loop header is on the path
      Cur = P;
    }
    if (!Ok) { No(T, "check path"); continue; }
    // --- loops: constant trip counts; nest root = outermost address loop; it must contain T
    uint64_t Pts = 1; bool Trip = true;
    for (const Loop *L : R.Loops) { unsigned Tc = SE.getSmallConstantTripCount(L); if (!Tc) Trip = false; else Pts *= Tc; }
    const Loop *Root = R.Loops.front();
    if (!Trip || Pts > 400000 || !Root->contains(T) || !Root->getLoopPreheader()) { No(T, "trip counts / nest"); continue; }
    if (G == nullptr) {}
    // other loads in the arm: in bounds at every point
    SmallVector<LoadInst *, 4> Others;
    for (Instruction &I : *T) if (auto *L = dyn_cast<LoadInst>(&I)) if (L != R.Ld) Others.push_back(L);
    // nest writes nothing that may be G
    for (BasicBlock *BB : Root->blocks())
      for (Instruction &I : *BB) {
        if (auto *St = dyn_cast<StoreInst>(&I)) { Value *U = getUnderlyingObject(St->getPointerOperand(), 12); if (U == G || !isa<GlobalVariable>(U)) Ok = false; }
        if (isa<CallBase>(I) && I.mayWriteToMemory()) Ok = false;
      }
    if (!Ok) { No(T, "nest may write the input"); continue; }
    // --- exhaustive proof
    int64_t pT = 0, pB = 0, pL = 0, pR = 0; IdxMap Idx; SmallVector<uint64_t, 6> Tc;
    for (const Loop *L : R.Loops) Tc.push_back(SE.getSmallConstantTripCount(L));
    std::function<bool(unsigned)> Prove = [&](unsigned D) -> bool {
      if (D < R.Loops.size()) { for (uint64_t K = 0; K < Tc[D]; ++K) { Idx[R.Loops[D]] = K; if (!Prove(D + 1)) return false; } return true; }
      int64_t r = Dy, c = Dx;
      for (unsigned K = 0; K < R.Loops.size(); ++K) { r += RowS[K] * int64_t(Idx[R.Loops[K]]); c += ColS[K] * int64_t(Idx[R.Loops[K]]); }
      bool Inside = r >= 0 && r < H && c >= 0 && c < W;
      // is T reached in this iteration? simulate the control flow LEVEL BY LEVEL (fix 2026-12-05, dm001: the row test
      // `if (rr < 0 || rr >= H) continue;` sits in the kr loop, one level above the arm's kc loop; simulating only the
      // innermost loop took row -1 as reached and the proof failed): at every loop of the nest, from its header follow
      // each branch by evaluating its condition at this point until the header of the next inner loop of the chain (or
      // T at the innermost level); returning to the level's own header or leaving it = the arm is not reached.
      bool Reached = true, Exists = true;
      // existence first, at EVERY level: a header whose own exit test leaves its loop at this counter value means the
      // point is past the trip (header-tested loops run the header once more than the body)
      for (const Loop *L : R.Loops) {
        auto *HB = dyn_cast<BranchInst>(L->getHeader()->getTerminator());
        if (HB && HB->isConditional() && (!L->contains(HB->getSuccessor(0)) || !L->contains(HB->getSuccessor(1)))) {
          auto V = evalCond(HB->getCondition(), Idx, SE);
          if (V && !L->contains(HB->getSuccessor(*V ? 0 : 1))) return true;
        }
      }
      for (unsigned Lv = 0; Lv < R.Loops.size() && Reached; ++Lv) {
        const Loop *L = R.Loops[Lv];
        BasicBlock *Goal = Lv + 1 < R.Loops.size() ? R.Loops[Lv + 1]->getHeader() : T;
        BasicBlock *Cb = L->getHeader();
        bool Got = false;
        for (int Steps = 0; Steps < 256; ++Steps) {
          if (Cb == Goal) { Got = true; break; }
          if (Cb != L->getHeader() && LI.getLoopFor(Cb) != L) {   // inside another inner loop: cannot simulate
            if (PCTrace) errs() << "  enters another loop at " << Cb->getName() << "\n";
            return false;
          }
          auto *Br = dyn_cast<BranchInst>(Cb->getTerminator());
          if (!Br) break;
          BasicBlock *Nx;
          if (Br->isConditional()) {
            auto V = evalCond(Br->getCondition(), Idx, SE);
            if (!V) {
              if (PCTrace) { errs() << "  cannot evaluate: "; Br->getCondition()->print(errs());
                if (auto *IC = dyn_cast<ICmpInst>(Br->getCondition())) errs() << "  [" << *SE.getSCEV(IC->getOperand(0)) << "]";
                errs() << "\n"; }
              return false;
            }
            Nx = *V ? Br->getSuccessor(0) : Br->getSuccessor(1);
          } else
            Nx = Br->getSuccessor(0);
          if (Cb == L->getHeader() && !L->contains(Nx)) { Exists = false; break; }   // the header's own exit test: no such iteration
          if (Nx == L->getHeader() || !L->contains(Nx)) break;   // this level's iteration ended without reaching Goal
          Cb = Nx;
        }
        if (!Exists) break;
        Reached = Got;
      }
      if (!Exists) return true;   // a counter value past the trip (header-tested loops run the header once more): not a point
      if (Reached != Inside) {
        if (PCTrace) {
          errs() << "  counterexample at";
          for (unsigned K = 0; K < R.Loops.size(); ++K) errs() << " " << R.Loops[K]->getHeader()->getName() << "=" << Idx[R.Loops[K]];
          errs() << ": row " << r << " col " << c << " inside " << Inside << " reached " << Reached << " (W " << W << ", H " << H
                 << ", path checks " << R.Path.size() << ")\n";
        }
        return false;
      }
      for (LoadInst *L : Others) {
        auto *OG = dyn_cast<GlobalVariable>(getUnderlyingObject(L->getPointerOperand(), 12));
        if (!OG) return false;
        auto O = evalS(SE.getMinusSCEV(SE.getSCEV(L->getPointerOperand()), SE.getSCEV(OG)), Idx, SE);
        if (!O || O->isNegative() || O->getSExtValue() + int64_t(DL.getTypeStoreSize(L->getType())) > int64_t(DL.getTypeAllocSize(OG->getValueType()))) {
          if (PCTrace) { errs() << "  other load not provably in bounds (" << (O ? std::to_string(O->getSExtValue()) : std::string("?")) << "): "; L->print(errs()); errs() << "\n"; }
          return false;
        }
      }
      pT = std::max(pT, -r); pB = std::max(pB, r - (H - 1)); pL = std::max(pL, -c); pR = std::max(pR, c - (W - 1));
      return true;
    };
    // the start offset's split into (row, column) is ambiguous when a loop starts at the far edge (reversed loops):
    // try every split with the row within +-3 of the quotient; the exhaustive proof accepts only a correct one
    bool Proven1 = false;
    int64_t Q0 = (R.C0 >= 0 ? R.C0 : R.C0 - (W - 1)) / W;
    for (int64_t dq = -3; dq <= 3 && !Proven1; ++dq) {
      Dy = Q0 + dq; Dx = R.C0 - Dy * W;
      pT = pB = pL = pR = 0;
      bool Saved = PCTrace;
      Proven1 = Prove(0);
      (void)Saved;
    }
    if (!Proven1) { No(T, "proof failed"); continue; }
    R.G = G; R.Root = Root; R.W = W; R.H = H; R.Dy = Dy; R.Dx = Dx; R.pT = pT; R.pB = pB; R.pL = pL; R.pR = pR;
    R.Pts = Pts; R.RowS = RowS; R.ColS = ColS;
    Proven.push_back(R);
  }
  // --- group the proven arms by (input, nest, row length): one padded buffer and one copy loop per group
  SmallVector<bool, 16> Done(Proven.size(), false);
  for (unsigned I0 = 0; I0 < Proven.size(); ++I0) {
    if (Done[I0]) continue;
    SmallVector<Arm *, 16> Grp;
    int64_t pT = 0, pB = 0, pL = 0, pR = 0; uint64_t Pts = 0;
    for (unsigned J = I0; J < Proven.size(); ++J)
      if (!Done[J] && Proven[J].G == Proven[I0].G && Proven[J].Root == Proven[I0].Root && Proven[J].W == Proven[I0].W &&
          Proven[J].Ld->getType() == Proven[I0].Ld->getType()) {
        Done[J] = true; Grp.push_back(&Proven[J]);
        pT = std::max(pT, Proven[J].pT); pB = std::max(pB, Proven[J].pB); pL = std::max(pL, Proven[J].pL); pR = std::max(pR, Proven[J].pR);
        Pts += Proven[J].Pts;
      }
    GlobalVariable *G = Proven[I0].G; const Loop *Root = Proven[I0].Root; int64_t W = Proven[I0].W, H = Proven[I0].H;
    // cost: removed checks (all arms x their iterations) vs copied elements
    if (Pts < 2 * uint64_t(H) * W) { No(Proven[I0].T, "group: too few checked iterations for the copy"); continue; }
    int64_t Wp = W + pL + pR, Hp = H + pT + pB;
    if (PCTrace)
      errs() << "apara-pad-copy " << F.getName() << ": " << G->getName() << " padded " << H << "x" << W << " + (" << pT << ","
             << pB << "," << pL << "," << pR << "), " << Grp.size() << " arms, " << Pts << " checked iterations\n";
    Type *ET = Proven[I0].Ld->getType();
    ArrayType *AT = ArrayType::get(ET, uint64_t(Hp * Wp));
    auto *P = new GlobalVariable(*F.getParent(), AT, false, GlobalValue::InternalLinkage, ConstantAggregateZero::get(AT), G->getName() + ".pad");
    P->setAlignment(G->getAlign());
    BasicBlock *PH = const_cast<Loop *>(Root)->getLoopPreheader();
    BasicBlock *After = SplitBlock(PH, PH->getTerminator(), &DT, &LI);
    BasicBlock *Hd = BasicBlock::Create(F.getContext(), "pad.copy", &F, After);
    PH->getTerminator()->setSuccessor(0, Hd);
    IRBuilder<> IB(Hd);
    Type *I64 = IB.getInt64Ty();
    PHINode *K = IB.CreatePHI(I64, 2, "pad.k");
    K->addIncoming(ConstantInt::get(I64, 0), PH);
    Value *Rw = IB.CreateUDiv(K, ConstantInt::get(I64, W)), *Cl = IB.CreateURem(K, ConstantInt::get(I64, W));
    Value *Dst = IB.CreateGEP(ET, P, IB.CreateAdd(IB.CreateMul(IB.CreateAdd(Rw, ConstantInt::get(I64, pT)), ConstantInt::get(I64, Wp)),
                                                 IB.CreateAdd(Cl, ConstantInt::get(I64, pL))));
    IB.CreateStore(IB.CreateLoad(ET, IB.CreateGEP(ET, G, K)), Dst);
    Value *K1 = IB.CreateAdd(K, ConstantInt::get(I64, 1));
    K->addIncoming(K1, Hd);
    IB.CreateCondBr(IB.CreateICmpULT(K1, ConstantInt::get(I64, H * W)), Hd, After);
    SCEVExpander Exp(SE, DL, "pad");
    for (Arm *RA : Grp) {
      Arm &R = *RA; BasicBlock *T = R.T, *M = R.M;
      const SCEV *PI = SE.getConstant(I64, (R.Dy + pT) * Wp + R.Dx + pL, true);
      for (unsigned Q = 0; Q < R.Loops.size(); ++Q)
        PI = SE.getAddRecExpr(PI, SE.getConstant(I64, R.RowS[Q] * Wp + R.ColS[Q], true), R.Loops[Q], SCEV::FlagAnyWrap);
      Instruction *At = &*M->getFirstInsertionPt();
      if (!Exp.isSafeToExpandAt(PI, At)) { No(T, "cannot expand index"); continue; }
      ValueToValueMapTy VM;
      IRBuilder<> MB(At);
      Value *PIdx = Exp.expandCodeFor(PI, I64, At);
      Value *PAddr = MB.CreateGEP(ET, P, PIdx, "pad.addr");
      bool CloneOk = true;
      SmallVector<Instruction *, 16> Clones;
      for (Instruction &I : *T) {
        if (I.isTerminator()) continue;
        Instruction *C = I.clone();
        for (unsigned Op = 0; Op < C->getNumOperands(); ++Op) {
          Value *V = C->getOperand(Op);
          auto It = VM.find(V);
          if (It != VM.end() && It->second) { C->setOperand(Op, It->second); continue; }
          auto *OI = dyn_cast<Instruction>(V);
          if (!OI || DT.dominates(OI, M)) continue;
          if (!SE.isSCEVable(V->getType())) { CloneOk = false; break; }
          const SCEV *SV = SE.getSCEV(V);
          if (!Exp.isSafeToExpandAt(SV, At)) { CloneOk = false; break; }
          C->setOperand(Op, Exp.expandCodeFor(SV, V->getType(), At));
        }
        if (!CloneOk) { C->deleteValue(); break; }
        if (&I == R.Ld) { C->setOperand(cast<LoadInst>(C)->getPointerOperandIndex(), PAddr); C->setMetadata(LLVMContext::MD_tbaa, nullptr); }
        C->insertBefore(At);
        C->setName(I.getName() + ".pad");
        VM[&I] = C; Clones.push_back(C);
      }
      if (!CloneOk) { for (Instruction *C : llvm::reverse(Clones)) C->eraseFromParent(); No(T, "operand not available"); continue; }
      R.Acc->replaceAllUsesWith(VM[R.VT]);
      R.Acc->eraseFromParent();
      Changed = true;
      // --- outer skip (fix 2026-12-05, dm001: `if (rr < 0 || rr >= H) continue;` in the kr loop stayed -> slower than
      // before). The test one level up that skips the arm's whole loop is decided by the same rows: at every point it
      // skips, the proof says the arm is not reached, hence not inside, hence the padded copy holds 0 there and the
      // loop would add g(0) = 0. So the loop may run unconditionally when it has no writes / calls and its only value
      // used outside is the accumulator, which the skip path passes through unchanged. (Pads already cover every
      // point of the nest, reached or not.)
      if (R.Loops.size() >= 2) {
        const Loop *In = R.Loops.back();
        BasicBlock *IPre = In->getLoopPreheader(), *IEx = In->getExitBlock(), *ILat = In->getLoopLatch();
        auto *IA = dyn_cast<PHINode>(R.A);
        Value *NewAcc = VM[R.VT];
        bool OkS = IPre && IEx && ILat && IA && IA->getParent() == In->getHeader() &&
                   IA->getIncomingValueForBlock(ILat) == NewAcc;
        if (OkS)
          for (BasicBlock *BB : In->blocks())
            for (Instruction &I : *BB) {
              if (I.mayWriteToMemory() || isa<CallBase>(I)) OkS = false;
              for (User *U : I.users())
                if (auto *UI = dyn_cast<Instruction>(U)) if (!In->contains(UI) && &I != IA) OkS = false;
            }
        auto Empty = [](BasicBlock *B) { return B->size() == 1 && isa<BranchInst>(B->getTerminator()); };
        // the branch: up from the preheader through empty single-predecessor blocks
        BranchInst *Br = nullptr; BasicBlock *SIn = IPre;
        if (OkS) {
          BasicBlock *B = IPre;
          for (int K = 0; K < 8; ++K) {
            if (!Empty(B)) { OkS = false; break; }
            BasicBlock *P = B->getSinglePredecessor();
            if (!P) { OkS = false; break; }
            auto *PB2 = dyn_cast<BranchInst>(P->getTerminator());
            if (!PB2) { OkS = false; break; }
            if (PB2->isConditional()) { Br = PB2; SIn = B; break; }
            B = P;
          }
        }
        auto Follow = [&](BasicBlock *B, BasicBlock *&Last) -> BasicBlock * {
          Last = nullptr;
          for (int K = 0; K < 8 && B; ++K) {
            if (!B->phis().empty() || !Empty(B) || !B->getSingleSuccessor()) return B;
            Last = B; B = B->getSingleSuccessor();
          }
          return nullptr;
        };
        BasicBlock *SSkip = nullptr, *JS = nullptr, *JE = nullptr, *LastS = nullptr, *LastE = nullptr;
        if (OkS && Br) {
          SSkip = Br->getSuccessor(0) == SIn ? Br->getSuccessor(1) : Br->getSuccessor(0);
          JS = Follow(SSkip, LastS); JE = Follow(IEx, LastE);
          if (!LastS) LastS = Br->getParent();
          if (!JS || JS != JE || !LastE || In->contains(JS)) OkS = false;
        } else OkS = false;
        if (OkS) {
          Value *Vin = IA->getIncomingValueForBlock(IPre);
          for (PHINode &P : JS->phis()) {
            Value *Vs = P.getIncomingValueForBlock(LastS), *Vr = P.getIncomingValueForBlock(LastE);
            bool RIsAcc = Vr == IA;
            if (auto *LP = dyn_cast<PHINode>(Vr)) if (LP->getParent() == IEx && LP->getNumIncomingValues() == 1 && LP->getIncomingValue(0) == IA) RIsAcc = true;
            if (Vs != Vin || !RIsAcc) OkS = false;
          }
        }
        if (OkS) {
          Br->setCondition(ConstantInt::getBool(F.getContext(), Br->getSuccessor(0) == SIn));
          if (PCTrace) errs() << "apara-pad-copy " << F.getName() << ": " << T->getName() << ": outer skip test removed (" << Br->getParent()->getName() << ")\n";
        } else if (PCTrace) errs() << "apara-pad-copy " << F.getName() << ": " << T->getName() << ": outer skip kept\n";
      }
    }
  }
  return Changed ? PreservedAnalyses::none() : PreservedAnalyses::all();
}
