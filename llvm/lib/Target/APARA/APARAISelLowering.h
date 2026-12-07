#ifndef LLVM_LIB_TARGET_APARA_APARAISELLOWERING_H
#define LLVM_LIB_TARGET_APARA_APARAISELLOWERING_H
#include "APARA.h"
#include "llvm/CodeGen/TargetLowering.h"
#include "llvm/Support/CommandLine.h"
namespace llvm {
class APARASubtarget;
extern cl::opt<bool> APARASplitVectors;
class APARATargetLowering : public TargetLowering {
public:
  // APARA's `/` is one instruction, one bundle (one divide lane); LLVM's default turns a division by a constant into
  // a multiply-by-reciprocal sequence (2-5 instructions). -apara-div-cheap keeps the divide (what-if, 2026-11-18).
  bool isIntDivCheap(EVT, AttributeList) const override { return APARADivCheap; }
  // teach T3: the per-site answer (the node is the sdiv / udiv / srem / urem by a constant); see APARAISelLowering.cpp
  bool isIntDivCheapForNode(const SDNode *N, const SelectionDAG &DAG) const override;
private:
public:
  APARATargetLowering(const TargetMachine &TM, const APARASubtarget &STI);
  const char *getTargetNodeName(unsigned Opcode) const override;
  unsigned ComputeNumSignBitsForTargetNode(SDValue Op, const APInt &DemandedElts, const SelectionDAG &DAG,
                                           unsigned Depth) const override;
  void computeKnownBitsForTargetNode(SDValue Op, KnownBits &Known, const APInt &DemandedElts,
                                     const SelectionDAG &DAG, unsigned Depth) const override;
  EVT getSetCCResultType(const DataLayout &, LLVMContext &, EVT VT) const override {
    return VT.isVector() ? VT.changeVectorElementTypeToInteger() : EVT(MVT::i64);
  }
  SDValue LowerOperation(SDValue Op, SelectionDAG &DAG) const override;
  // Global + constant is not folded into one address constant: `@a + idx` then stays one register shared by every
  // access `[that + imm10]` (else each @a+8k is its own $set, rebuilt per access in loops). PerformDAGCombine folds
  // back the offsets that do not fit imm10, where one $set of @a+C is the cheapest form.
  bool isOffsetFoldingLegal(const GlobalAddressSDNode *) const override { return false; }
  SDValue PerformDAGCombine(SDNode *N, DAGCombinerInfo &DCI) const override;
  // Q3: a splat used by a vector + - * is copied into the user's block (CodeGenPrepare) so the combine can turn the
  // pair into one `$replicate` instruction (as ARM / AArch64 sink splats for their by-scalar forms)
  bool shouldSinkOperands(Instruction *I, SmallVectorImpl<Use *> &Ops) const override;
  bool getTgtMemIntrinsic(IntrinsicInfo &Info, const CallInst &I, MachineFunction &MF,
                          unsigned Intrinsic) const override;   // 2026-12-06: macro ld/st memory facts
  // APARA has no shuffle instruction (VECTOR_SHUFFLE is Expand). The default (every mask legal) makes LLVM rebuild
  // a non-constant BUILD_VECTOR as a shuffle, which expands back to a BUILD_VECTOR: an endless legalize loop.
  bool isShuffleMaskLegal(ArrayRef<int>, EVT) const override { return false; }
  // No automatic DAG store merging into the quad / pair types (yet): this step only serves explicit wide moves,
  // so every other program compiles exactly as before; enabling it is a separate, measured step.
  // With v4i64 legal, LLVM's default would WIDEN <2 x i64> (and <1 x i64>) to v4i64; keep splitting them into words
  // exactly as before v4i64 existed (ordinary code, e.g. the vectorizer's 64-bit induction vectors, is unchanged).
  // R3 / C2.6 (2026-11-21, opt-in -apara-split-vectors): the same reason for narrow lanes -- a vector wider than one
  // word (v4i32, v8i16, v16i8, v8i32, ...) is SPLIT into word-sized packed halves (v4i32 -> 2 x v2i32), not promoted
  // to v4i64, which went lane by lane through the stack frame (a vector $cast result stored and reloaded as four u32
  // lanes: widening loop 151 -> 279 ticks with -apara-max-vbw).
  TargetLoweringBase::LegalizeTypeAction getPreferredVectorAction(MVT VT) const override {
    if (VT.isFixedLengthVector() && VT.getVectorElementType() == MVT::i64 && VT.getVectorNumElements() < 4)
      return VT.getVectorNumElements() == 1 ? TypeScalarizeVector : TypeSplitVector;
    if (APARASplitVectors && VT.isFixedLengthVector() && VT.getVectorNumElements() > 1 &&
        VT.getScalarSizeInBits() < 64 && VT.getSizeInBits() > 64)
      return TypeSplitVector;
    return TargetLoweringBase::getPreferredVectorAction(VT);
  }
  // an explicit quad / pair load stays one wide load (LLVM would otherwise narrow `extract(load)` to word loads)
  bool shouldReduceLoadWidth(SDNode *Load, ISD::LoadExtType, EVT) const override {
    EVT VT = cast<LoadSDNode>(Load)->getMemoryVT();
    return VT != MVT::v4i64 && VT != MVT::v2i64;
  }
  bool canMergeStoresTo(unsigned, EVT MemVT, const MachineFunction &) const override {
    return MemVT != MVT::v4i64 && MemVT != MVT::v2i64;
  }
  SDValue LowerFormalArguments(SDValue Chain, CallingConv::ID CC, bool IsVarArg,
                               const SmallVectorImpl<ISD::InputArg> &Ins, const SDLoc &DL, SelectionDAG &DAG,
                               SmallVectorImpl<SDValue> &InVals) const override;
  SDValue LowerCall(CallLoweringInfo &CLI, SmallVectorImpl<SDValue> &InVals) const override;
  bool CanLowerReturn(CallingConv::ID CC, MachineFunction &MF, bool IsVarArg,
                      const SmallVectorImpl<ISD::OutputArg> &Outs, LLVMContext &Ctx) const override;
  SDValue LowerReturn(SDValue Chain, CallingConv::ID CC, bool IsVarArg, const SmallVectorImpl<ISD::OutputArg> &Outs,
                      const SmallVectorImpl<SDValue> &OutVals, const SDLoc &DL, SelectionDAG &DAG) const override;
private:
  const APARASubtarget &STI;
  SDValue lowerBR_CC(SDValue Op, SelectionDAG &DAG) const;
  SDValue lowerSELECT_CC(SDValue Op, SelectionDAG &DAG) const;
  SDValue lowerGlobalAddress(SDValue Op, SelectionDAG &DAG) const;
  SDValue lowerBUILD_VECTOR(SDValue Op, SelectionDAG &DAG) const;
  SDValue lowerWideLoad(SDValue Op, SelectionDAG &DAG) const;
  SDValue lowerWideStore(SDValue Op, SelectionDAG &DAG) const;
  SDValue lowerVASTART(SDValue Op, SelectionDAG &DAG) const;
  SDValue lowerVAARG(SDValue Op, SelectionDAG &DAG) const;
  // Set by LowerFormalArguments for the function being lowered (one function at a time): the fixed frame object
  // at the first variadic slot (FP + 8 + fixed stack bytes). Fixed objects have NEGATIVE indices, hence the flag.
  mutable int VarArgsFI = 0;
  mutable bool HasVarArgsFI = false;
  mutable unsigned NextICall = 0;               // __icall_K placeholder numbers (readability; any K resolves)
};
} // namespace llvm
#endif
