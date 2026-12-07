//===-- APARANarrowMul.cpp - multiply extended small values in 16 bits ----===//
// EXPERIMENT (2026-11-24, opt-in -apara-narrow-mul). C promotes int8 / uint8 operands to int, so `a[i] * w[j]`
// becomes a 32-bit multiply of two extended bytes. APARA multiplies 8 x 16-bit lanes cheaply (cost 2) but 8 x 32-bit
// lanes badly (cost 16, split into scalar pieces), so the loop vectoriser rejects every int8 multiply-accumulate loop
// as "not beneficial" (measured on the independent hand-written study: all loops of 3 ML programs). The hand-written
// versions multiply in 16-bit lanes.
// Rewrite (exact by the operand TYPES, never by data values):
//   mul (ext X:iA), (ext Y:iB) : iW   (W >= 32)   ->   ext (mul (ext X to i16), (ext Y to i16)) to iW
// when the product of the extended ranges fits i16 (signed result -> sext) or u16 (both unsigned -> zext);
// an operand may also be a constant whose value range is known. The 16-bit multiply cannot overflow, so the result is
// identical for every input. Placed before the vectorisers (VectorizerStart).
#include "APARA.h"
#include "APARAVaStart.h"
#include "llvm/IR/Constants.h"
#include "llvm/IR/IRBuilder.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/PatternMatch.h"
#include "llvm/Support/CommandLine.h"
#include "llvm/Support/raw_ostream.h"
using namespace llvm;
using namespace llvm::PatternMatch;

cl::opt<bool> llvm::APARANarrowMul("apara-narrow-mul", cl::init(false),
    cl::desc("APARA experiment: multiply sign/zero-extended small values in 16 bits when the product provably fits "
             "by type (APARANarrowMul.cpp)"));
static cl::opt<bool> NMTrace("apara-narrow-mul-trace", cl::init(false), cl::desc("APARA: print each rewrite"));

namespace {
struct Rng {
  APInt Lo, Hi;   // as 64-bit signed
  Value *Src;     // narrow value (or nullptr for a constant)
  bool Signed;
};

// range of an operand: an extended narrow value, or a constant
static bool operandRange(Value *V, Rng &R) {
  Value *X;
  if (match(V, m_SExt(m_Value(X))) || match(V, m_ZExt(m_Value(X)))) {
    unsigned B = X->getType()->getScalarSizeInBits();
    if (B > 16)
      return false;
    bool S = isa<SExtInst>(V);
    R.Signed = S;
    R.Src = X;
    R.Lo = S ? APInt::getSignedMinValue(B).sext(64) : APInt(64, 0);
    R.Hi = S ? APInt::getSignedMaxValue(B).sext(64) : APInt::getMaxValue(B).zext(64);
    return true;
  }
  const APInt *C;
  if (match(V, m_APInt(C)) && C->getSignificantBits() <= 17) {
    R.Src = nullptr;
    R.Signed = C->isNegative();
    R.Lo = R.Hi = C->sextOrTrunc(64);
    return true;
  }
  return false;
}
} // namespace

PreservedAnalyses APARANarrowMulPass::run(Function &F, FunctionAnalysisManager &) {
  if (!APARANarrowMul)
    return PreservedAnalyses::all();
  bool Changed = false;
  SmallVector<BinaryOperator *, 32> Muls;
  for (BasicBlock &BB : F)
    for (Instruction &I : BB)
      if (auto *B = dyn_cast<BinaryOperator>(&I))
        if (B->getOpcode() == Instruction::Mul && B->getType()->isIntOrIntVectorTy() &&
            B->getType()->getScalarSizeInBits() >= 32)
          Muls.push_back(B);
  for (BinaryOperator *M : Muls) {
    Rng A, B;
    if (!operandRange(M->getOperand(0), A) || !operandRange(M->getOperand(1), B) || (!A.Src && !B.Src))
      continue;
    // product range over the four corners (64-bit exact for these small ranges)
    APInt P[4] = {A.Lo * B.Lo, A.Lo * B.Hi, A.Hi * B.Lo, A.Hi * B.Hi};
    APInt Lo = P[0], Hi = P[0];
    for (APInt &X : P) {
      if (X.slt(Lo)) Lo = X;
      if (X.sgt(Hi)) Hi = X;
    }
    bool FitsS = Lo.sge(APInt(64, -32768, true)) && Hi.sle(APInt(64, 32767));
    bool FitsU = Lo.sge(APInt(64, 0)) && Hi.ule(APInt(64, 65535));
    bool SignedRes;
    if (FitsS)
      SignedRes = true;
    else if (FitsU)
      SignedRes = false;
    else
      continue;
    IRBuilder<> IB(M);
    Type *T16 = M->getType()->getWithNewBitWidth(16);
    auto Narrow = [&](Value *V, const Rng &R) -> Value * {
      if (!R.Src)
        return ConstantInt::get(T16, R.Lo.trunc(16));
      return R.Signed ? IB.CreateSExt(R.Src, T16) : IB.CreateZExt(R.Src, T16);
    };
    Value *N = IB.CreateMul(Narrow(M->getOperand(0), A), Narrow(M->getOperand(1), B), M->getName() + ".n16", false,
                            SignedRes);
    if (auto *NI = dyn_cast<Instruction>(N))
      if (!SignedRes)
        NI->setHasNoUnsignedWrap(true);
    Value *W = SignedRes ? IB.CreateSExt(N, M->getType()) : IB.CreateZExt(N, M->getType());
    if (NMTrace)
      errs() << "apara-narrow-mul " << F.getName() << ": " << *M << " -> 16-bit (" << (SignedRes ? "signed" : "unsigned")
             << ")\n";
    M->replaceAllUsesWith(W);
    M->eraseFromParent();
    Changed = true;
  }
  return Changed ? PreservedAnalyses::none() : PreservedAnalyses::all();
}
