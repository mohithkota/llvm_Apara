//===-- APARATargetTransformInfo.h - APARA cost model ----------*- C++ -*-===//
// Every number from the machine model (compiler/machine_model.py, isa.txt): 28 pool registers, 64-bit words,
// [reg + imm10] addressing, 10-bit ALU immediates, 16-bit $set fields, 4 memory lanes, IMEM 4096 words.
#ifndef LLVM_LIB_TARGET_APARA_APARATARGETTRANSFORMINFO_H
#define LLVM_LIB_TARGET_APARA_APARATARGETTRANSFORMINFO_H
#include "APARAFacts.h"
#include "APARASubtarget.h"
#include "APARATargetMachine.h"
#include "llvm/CodeGen/BasicTTIImpl.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/IntrinsicInst.h"
#include "llvm/Analysis/LoopInfo.h"
#include "llvm/Analysis/ValueTracking.h"
#include "llvm/Analysis/AliasAnalysis.h"
#include "llvm/Analysis/ScalarEvolutionExpressions.h"
#include "llvm/Transforms/Utils/LoopUtils.h"
#include "llvm/IR/PatternMatch.h"
#include "llvm/Support/raw_ostream.h"
#include "llvm/ADT/SmallPtrSet.h"
#include "llvm/ADT/StringMap.h"
#include "llvm/Support/CommandLine.h"

namespace llvm {
extern cl::opt<unsigned> APARAUnrollThreshold;
extern cl::opt<bool> APARAUnrollRuntime;
extern cl::opt<bool> APARAPopcntIdiom;
extern cl::opt<bool> APARAMaxVBW;
extern cl::opt<bool> APARAOneRegClass;
extern cl::opt<bool> APARAPack;          // $pack builds non-constant v4i16 / v2i32
extern cl::opt<bool> APARAReplicateCost;   // broadcast = $replicate operand   // scalars and vectors share the 28 pool registers
extern cl::opt<bool> APARAUnrollPressure;   // fix 2: pressure-aware unroll count
extern cl::opt<bool> APARAALUImm;
extern cl::opt<bool> APARAUnrollUpperBound;
extern cl::opt<bool> APARADivCost;
extern cl::opt<bool> APARAImemBudget;
extern cl::opt<bool> APARAUnrollAnalyze;
extern cl::opt<unsigned> APARAImemBudgetMode;
extern cl::opt<bool> APARAUnrollModel;
extern cl::opt<unsigned> APARATeachT5;
extern cl::opt<unsigned> APARAImemGuard;
extern cl::opt<bool> APARAImemGuardOrder;
extern cl::opt<bool> APARAHWLoops;
extern cl::opt<bool> APARAHWLoopTrace;
extern cl::opt<bool> APARAUnrollAndJam;
extern cl::opt<bool> APARAVecAlignCost;
extern cl::opt<bool> APARAMisalignedVLoadOpt;
extern cl::opt<bool> APARAMisalignedVLoadCost;
extern cl::opt<bool> APARAAccumOwnsScalar;
extern cl::opt<bool> APARAMLDotTTI;
extern cl::opt<bool> APARAVReduce;   // P1b-2b
extern cl::opt<bool> APARAPriceTable; // P1b-2c
extern cl::opt<bool> APARADotPrice;
extern cl::opt<bool> APARADotWide;
extern cl::opt<bool> APARANoProfilePeel;
extern cl::opt<bool> APARAPeelModel;
extern cl::opt<bool> APARABranchCost;
extern cl::opt<bool> APARATeachT2;        // teach T2: branch vs select from APARAFacts
extern cl::opt<bool> APARACalibThroughputOnly;
extern cl::opt<bool> APARAInlineLoopBound;
extern cl::opt<bool> APARAPeelModelTrace;
extern cl::opt<bool> APARAUnrollAndJamTrace;
extern cl::opt<unsigned> APARAHWLoopMax;
extern cl::opt<bool> APARACalibCosts;
extern cl::opt<unsigned> APARAInlineMult;
extern cl::opt<bool> APARASplitVectors;
extern cl::opt<bool> APARAUnrollModelTrace;
extern cl::opt<bool> APARADivCheap;       // opt-in: vectorise mixed-width loops at the narrowest type's lane count   // what-if 2026-11-18: LoopIdiomRecognize forms ctpop (expanded as SWAR)
class APARATTIImpl : public BasicTTIImplBase<APARATTIImpl> {
  using BaseT = BasicTTIImplBase<APARATTIImpl>;
  using TTI = TargetTransformInfo;
  friend BaseT;
  const APARASubtarget *ST;
  const APARATargetLowering *TLI;
  const APARASubtarget *getST() const { return ST; }
  const APARATargetLowering *getTLI() const { return TLI; }
  static constexpr unsigned PoolRegs = APARAFacts::PoolRegs, WordBits = APARAFacts::WordBits, MemLanes = APARAFacts::MemLanes,
                            ImemWords = APARAFacts::ImemWords;

public:
  APARATTIImpl(const APARATargetMachine *TM, const Function &F)
      : BaseT(TM, F.getParent()->getDataLayout()), ST(TM->getSubtargetImpl(F)), TLI(ST->getTargetLowering()) {}

  unsigned getNumberOfRegisters(unsigned) const { return PoolRegs; }
  // APARA has ONE register file: a <2 x i32> and an i64 live in the same 64-bit pool registers. With
  // -apara-one-register-class the vectoriser's register estimates add scalar and vector values in one class
  // (default TTI: two classes of PoolRegs each = 56 registers).
  unsigned getRegisterClassForType(bool Vector, Type *Ty = nullptr) const {
    return APARAOneRegClass ? 0 : (Vector ? 1 : 0);
  }
  TypeSize getRegisterBitWidth(TTI::RegisterKind K) const {
    // M3a: packed vectors of one 64-bit word (<8 x i8>, <4 x i16>, <2 x i32>) are legal.
    // R1 IMEM guard level 4: no vector registers -> no loop / SLP vectorisation (vector body + remainder + checks)
    if (K == TTI::RGK_FixedWidthVector && APARAImemGuard >= (APARAImemGuardOrder ? 5u : 4u))
      return TypeSize::getFixed(0);
    return TypeSize::getFixed(K == TTI::RGK_ScalableVector ? 0 : WordBits);
  }
  unsigned getMaxInterleaveFactor(ElementCount VF) const {
    if (APARAImemGuard >= (APARAImemGuardOrder ? 4u : 2u))
      return 1;                                    // R1 guard 2+
    // 2026-12-06 (-apara-accum-owns-scalar): scalar loops are interleaved by AccumPlan's APARA model, not by LLVM's
    // generic "small loop -> interleave" rule (m054: 4 copies of a loop with 26 branches, x1.47 slower)
    if (APARAAccumOwnsScalar && VF.isScalar())
      return 1;
    return MemLanes;
  }
  // L3 (2026-11-19): interleave loops that carry a reduction even when their trip count is small -- the
  // reduction's chain is the loop's critical path on APARA (unit latency, 8 slots), and separate accumulators
  // overlap. What-if on the hand-written set: a max reduction 1,073 -> 688 ticks with LLVM's own interleaving.
  bool enableAggressiveInterleaving(bool LoopHasReductions) const { return LoopHasReductions; }
  unsigned getMinVectorRegisterBitWidth() const { return WordBits; }
  // teach T5 (trace only, default off): print both costs of every LSR comparison, the decision stays LLVM's
  bool isLSRCostLess(const TTI::LSRCost &C1, const TTI::LSRCost &C2) {   // non-const: base is non-const (integrator fix)
    bool R = BaseT::isLSRCostLess(C1, C2);
    if (APARATeachT5 >= 1)
      errs() << "apara-lsr: C1 insns " << C1.Insns << " regs " << C1.NumRegs << " addrec " << C1.AddRecCost << " ivmul "
             << C1.NumIVMuls << " baseadd " << C1.NumBaseAdds << " scale " << C1.ScaleCost << " imm " << C1.ImmCost
             << " setup " << C1.SetupCost << " | C2 insns " << C2.Insns << " regs " << C2.NumRegs << " addrec "
             << C2.AddRecCost << " ivmul " << C2.NumIVMuls << " baseadd " << C2.NumBaseAdds << " scale " << C2.ScaleCost
             << " imm " << C2.ImmCost << " setup " << C2.SetupCost << " -> " << (R ? "C1 less" : "C1 not less") << "\n";
    return R;
  }
  bool isLegalAddImmediate(int64_t Imm) const { return isInt<10>(Imm); }
  bool isLegalICmpImmediate(int64_t Imm) const { return isInt<10>(Imm); }
  bool isLegalAddressingMode(Type *, GlobalValue *BaseGV, int64_t BaseOffset, bool, int64_t Scale, unsigned,
                             Instruction * = nullptr) const {
    if (BaseGV)
      return false;
    if (Scale == 0)
      return isInt<10>(BaseOffset);                          // [reg + imm10]
    return Scale == 1 && BaseOffset == 0;                    // [reg + reg]
  }
  bool shouldBuildLookupTables() const { return false; }      // no jump / lookup tables in T1
  // APARA has no popcount instruction: ctpop is expanded (SWAR, ~12 instructions). PSK_FastHardware is what makes
  // LoopIdiomRecognize turn a `x &= x - 1` counting loop into ctpop; -apara-popcnt-idiom measures that (what-if).
  TTI::PopcntSupportKind getPopcntSupport(unsigned) const {
    return APARAPopcntIdiom ? TTI::PSK_FastHardware : TTI::PSK_Software;
  }
  InstructionCost getIntImmCost(const APInt &Imm, Type *Ty, TTI::TargetCostKind) const {
    if (Ty->getPrimitiveSizeInBits() > WordBits || Imm.isZero())
      return TTI::TCC_Free;
    int64_t V = Imm.getSExtValue();
    if (isInt<10>(V))
      return TTI::TCC_Basic;                                   // an ALU immediate: free inside the instruction
    if (isUInt<16>(V))
      return 2 * TTI::TCC_Basic;                               // one $set + the use: worth sharing a base
    unsigned Fields = 0;
    for (unsigned K = 0; K < 4; ++K)
      Fields += ((uint64_t)V >> (16 * K)) & 0xffff ? 1 : 0;
    return (2 * Fields - 1) * TTI::TCC_Basic;                  // $set per field + OR tree
  }
  // P1b-2c (-apara-price-table): APARA instruction counts MEASURED by llvm/utils/apara-macros/price/bench_ops.py and
  // generated into APARAPriceTable.inc (gen_price_table.py). Key "kind:op:type[:type2]". Exact hooks above a lookup
  // ($dot, $vreduce, shift-by-constant = multiply) keep priority; no entry = the previous price.
  static std::optional<unsigned> aparaPrice(StringRef Kind, StringRef Op, Type *T1, Type *T2 = nullptr) {
    if (!APARAPriceTable || !T1)
      return std::nullopt;
    static const StringMap<unsigned> Table = [] {
      StringMap<unsigned> M;
#define APARA_PRICE(K, C) M[K] = C;
#include "APARAPriceTable.inc"
#undef APARA_PRICE
      return M;
    }();
    std::string Key;
    raw_string_ostream OS(Key);
    OS << Kind << ':' << Op << ':';
    T1->print(OS);
    if (T2) {
      OS << ':';
      T2->print(OS);
    }
    auto It = Table.find(OS.str());
    if (It == Table.end())
      return std::nullopt;
    return It->second;
  }
  // Element insert / extract: APARA has no lane instruction, so the legalizer goes through the stack frame
  // (extract: a word store + a narrow load; insert: the whole vector re-packed through memory). Costs are the
  // instruction counts llc -march=apara emits for one extract / insert on <2 x i32>, <4 x i16>, <8 x i8>
  // (+3 / +10, +12, +14 over the same code without it). Scalarized vector operations (shl, trunc, shuffles,
  // gathers) are priced from these by BasicTTI, so the vectorizers see what packing really costs.
  using BaseT::getVectorInstrCost;                              // keep the Instruction& overload visible
  InstructionCost getVectorInstrCost(unsigned Opcode, Type *Val, TTI::TargetCostKind CostKind, unsigned Index,
                                     Value *Op0, Value *Op1) {
    // a value put into lane 0 of an empty vector is the register itself (lane 0 = low bits): no instruction
    if (APARAPriceTable && Opcode == Instruction::InsertElement && Index == 0 && (!Op0 || isa<UndefValue>(Op0)))
      return 0;
    if (Opcode == Instruction::ExtractElement || Opcode == Instruction::InsertElement)
      if (auto P = aparaPrice(Opcode == Instruction::InsertElement ? "insert" : "extract", "", Val))
        return *P;
    auto LT = getTypeLegalizationCost(Val);
    if (!LT.second.isVector() || (Opcode != Instruction::ExtractElement && Opcode != Instruction::InsertElement))
      return BaseT::getVectorInstrCost(Opcode, Val, CostKind, Index, Op0, Op1);
    // a quad / pair ($u256 / $u128 registers, v4i64 / v2i64): each word is a register of its own -- a known-index
    // extract is a sub-register read (free), an insert a register write into the tuple (one move at most)
    if ((LT.second == MVT::v4i64 || LT.second == MVT::v2i64) && Index != -1U)
      return Opcode == Instruction::ExtractElement ? 0 : 1;
    if (Opcode == Instruction::ExtractElement)
      return 3;
    // -apara-replicate-cost: a scalar put into lane 0 of an empty vector is the scalar register itself (lane 0 = the
    // low bits of the 64-bit register): no instruction
    if (APARAReplicateCost && Index == 0 && (!Op0 || isa<UndefValue>(Op0)))   // no Op0: building from scratch
      return 0;
    // -apara-pack: a <2 x i32> built lane by lane = a move into the pair per lane + one $pack (on lane 0); a <4 x i16>
    // = per half shl + and + or, then one $pack (7 instructions for 4 lanes: 2 per lane)
    if (APARAPack && Index != -1U) {
      if (LT.second == MVT::v2i32)
        return Index == 0 ? 2 : 1;
      if (LT.second == MVT::v4i16)
        return 2;
    }
    return 8 + 2 * Log2_32(LT.second.getVectorNumElements());
  }
  // P1b-2c: a whole vector built from scalars (SLP / vectorizer "gather"): the measured build price, not the sum of
  // single-lane inserts (8 x 14 = 113 priced vs 10 emitted for 8 x i8)
  InstructionCost getScalarizationOverhead(VectorType *InTy, const APInt &DemandedElts, bool Insert, bool Extract,
                                           TTI::TargetCostKind CostKind) {
    if (Insert && !Extract && DemandedElts.isAllOnes())
      if (auto P = aparaPrice("build", "", InTy))
        return *P;
    return BaseT::getScalarizationOverhead(InTy, DemandedElts, Insert, Extract, CostKind);
  }
  // -apara-replicate-cost: a broadcast of lane 0 feeding a vector + - * is the `$replicate` operand form (ISel
  // replicate(), Q3): free there; elsewhere it is built once per use -- priced as one instruction
  using BaseT::getShuffleCost;
  InstructionCost getShuffleCost(TTI::ShuffleKind Kind, VectorType *Tp, ArrayRef<int> Mask,
                                 TTI::TargetCostKind CostKind, int Index, VectorType *SubTp,
                                 ArrayRef<const Value *> Args = std::nullopt) {
    if (APARAReplicateCost && Kind == TTI::SK_Broadcast && isa<FixedVectorType>(Tp) &&
        Tp->getPrimitiveSizeInBits().getFixedValue() == 64)
      return 1;
    if (Kind == TTI::SK_Broadcast)
      if (auto P = aparaPrice("splat", "", Tp))
        return *P;
    return BaseT::getShuffleCost(Kind, Tp, Mask, CostKind, Index, SubTp, Args);
  }
  // Vector load / store below word alignment: the word access is split into P = 8 / align narrow accesses,
  // joined by shifts (store: P stores + P-1 shifts) and ORs (load: P loads + P-1 shifts + P-1 ORs). Counts are
  // what llc -march=apara emits for <2 x i32>, <4 x i16>, <8 x i8> through a pointer of unknown alignment
  // (align 4: load 4 / store 3; align 2: 10 / 7; align 1: 22 / 15). Word-aligned and scalar accesses: BasicTTI.
  using BaseT::getMemoryOpCost;
  // with vector $cast, mixed-width loops may use the narrowest type's lane count (8 x i8 -> 2 x 4 x i16): LLVM's
  // vectoriser then also considers those VFs and its cost model chooses
  // OPT-IN (-apara-max-vbw): measured 2026-11-19 -- the mixed-width test 1,436 -> 340 ticks, but 855 x1.042 with 60
  // slower (vl_vu32_08 36 -> 114): the vectoriser then picks lane counts whose other operations APARA cannot do in
  // one instruction, and the cost model underestimates them
  bool shouldMaximizeVectorBandwidth(TargetTransformInfo::RegisterKind K) const {
    return APARAMaxVBW && K == TargetTransformInfo::RGK_FixedWidthVector;
  }
  // Completion step 2 (2026-11-20, calib/calib.py): scalar division / remainder by a constant. LLVM's default prices
  // them as one operation; on APARA i8..i32 become multiply-by-reciprocal sequences (the hardware divide is kept only
  // for i64). Costs = median APARA instruction count over the calibrated divisors (3, 7, 10, 100, 1000; powers of
  // two 8, 64), per width and kind -- what llc really emits, so unrolling, if-conversion and the vectorisers see it.
  InstructionCost getArithmeticInstrCost(unsigned Opcode, Type *Ty, TTI::TargetCostKind CostKind,
                                         TTI::OperandValueInfo Op1Info = {TTI::OK_AnyValue, TTI::OP_None},
                                         TTI::OperandValueInfo Op2Info = {TTI::OK_AnyValue, TTI::OP_None},
                                         ArrayRef<const Value *> Args = ArrayRef<const Value *>(),
                                         const Instruction *CxtI = nullptr) {
    if (APARADotPrice && APARAMLDotTTI && Opcode == Instruction::Mul && Ty->isVectorTy() && feedsOnlyDot(CxtI))
      return 0;
    // vector shift left by one constant for all lanes = multiply by 2^k (same wrapping result): APARA has vector * but
    // no vector shift (ISA_TO_LLVM.md B6), and instruction selection rewrites it (APARAISelLowering.cpp shlAsMul).
    // Before (2026-11-25): priced 112 at 8 lanes (lane-by-lane expansion), which kept 013's interior loop scalar.
    if (Opcode == Instruction::Shl && Ty->isVectorTy() && Op2Info.isConstant() && Op2Info.isUniform() &&
        Ty->getScalarSizeInBits() <= 32)
      return getArithmeticInstrCost(Instruction::Mul, Ty, CostKind, Op1Info,
                                    {TTI::OK_UniformConstantValue, TTI::OP_PowerOf2}, Args, CxtI);
    if (Ty->isVectorTy()) {
      const char *N = Opcode == Instruction::Add ? "add" : Opcode == Instruction::Sub ? "sub" : Opcode == Instruction::Mul ? "mul"
                    : Opcode == Instruction::And ? "and" : Opcode == Instruction::Or ? "or" : Opcode == Instruction::Xor ? "xor"
                    : Opcode == Instruction::Shl ? "shl" : Opcode == Instruction::LShr ? "lshr"
                    : Opcode == Instruction::AShr ? "ashr" : nullptr;
      if (N)
        if (auto P = aparaPrice("arith", N, Ty))
          return *P;
    }
    bool DivRem = Opcode == Instruction::SDiv || Opcode == Instruction::UDiv || Opcode == Instruction::SRem ||
                  Opcode == Instruction::URem;
    if (APARADivCost && DivRem && Ty->isIntegerTy() && Op2Info.isConstant() && Op2Info.isUniform() &&
        !APARADivCheap) {
      unsigned W = Ty->getIntegerBitWidth();
      int Idx = W <= 8 ? 0 : W <= 16 ? 1 : W <= 32 ? 2 : W <= 64 ? 3 : -1;
      if (Idx >= 0) {
        //                       i8 i16 i32 i64
        static const unsigned SDivK[4] = {5, 6, 7, 2}, UDivK[4] = {2, 4, 5, 2}, SRemK[4] = {7, 8, 9, 4},
                              URemK[4] = {4, 6, 7, 4}, SDivP[4] = {5, 5, 5, 4}, SRemP[4] = {5, 6, 8, 5};
        bool Pow2 = Op2Info.isPowerOf2();
        switch (Opcode) {
        case Instruction::SDiv: return Pow2 ? SDivP[Idx] : SDivK[Idx];
        case Instruction::UDiv: return Pow2 ? 1 : UDivK[Idx];
        case Instruction::SRem: return Pow2 ? SRemP[Idx] : SRemK[Idx];
        case Instruction::URem: return Pow2 ? 1 : URemK[Idx];
        }
      }
    }
    return BaseT::getArithmeticInstrCost(Opcode, Ty, CostKind, Op1Info, Op2Info, Args, CxtI);
  }
  // vector $cast: one instruction between a word and a register pair (adjacent lane widths)
  InstructionCost getCastInstrCost(unsigned Opcode, Type *Dst, Type *Src, TTI::CastContextHint CCH,
                                   TTI::TargetCostKind CostKind, const Instruction *I = nullptr) {
    if (APARADotPrice && APARAMLDotTTI && Dst->isVectorTy() &&
        (Opcode == Instruction::SExt || Opcode == Instruction::ZExt) && feedsOnlyDot(I))
      return 0;
    if (Dst->isVectorTy() && (Opcode == Instruction::SExt || Opcode == Instruction::ZExt || Opcode == Instruction::Trunc))
      if (auto P = aparaPrice("cast", Opcode == Instruction::SExt ? "sext" : Opcode == Instruction::ZExt ? "zext" : "trunc",
                              Src, Dst))
        return *P;
    auto *D = dyn_cast<FixedVectorType>(Dst), *S = dyn_cast<FixedVectorType>(Src);
    if (D && S && D->getNumElements() == S->getNumElements()) {
      unsigned DW = D->getScalarSizeInBits(), SW = S->getScalarSizeInBits(), N = D->getNumElements();
      bool Ext = (Opcode == Instruction::SExt || Opcode == Instruction::ZExt) &&
                 ((N == 8 && SW == 8 && DW == 16) || (N == 4 && SW == 16 && DW == 32));
      bool Trunc = Opcode == Instruction::Trunc && ((N == 8 && DW == 8 && SW == 16) || (N == 4 && DW == 16 && SW == 32));
      if (Ext || Trunc)
        return 1;
      // R3 (2026-11-21, with -apara-split-vectors): every other vector extend / truncate priced from what llc emits
      // instead of LLVM's split estimate (sext <2 x i32> -> <2 x i64> cost 1-2, real 4 -- calib/run8): a native
      // $cast step (8 lanes 8 <-> 16 bits, 4 lanes 16 <-> 32) is 1 plus the rest on its two halves; 64-bit lanes are
      // one register each, a lane costs an extract + an extend (2); anything else goes lane by lane (3 per lane)
      if (APARASplitVectors && (Opcode == Instruction::SExt || Opcode == Instruction::ZExt || Opcode == Instruction::Trunc))
        return vecCastCost(N, Opcode == Instruction::Trunc ? DW : SW, Opcode == Instruction::Trunc ? SW : DW);
    }
    return BaseT::getCastInstrCost(Opcode, Dst, Src, CCH, CostKind, I);
  }
  // cost of widening (or, symmetric, narrowing) N lanes between NarrowW and WideW bits on APARA
  static unsigned vecCastCost(unsigned N, unsigned NarrowW, unsigned WideW) {
    if (NarrowW >= WideW)
      return 0;
    if ((N == 8 && NarrowW == 8) || (N == 4 && NarrowW == 16))
      return 1 + 2 * vecCastCost(N / 2, NarrowW * 2, WideW);
    if (N >= 16)
      return 2 * vecCastCost(N / 2, NarrowW, WideW);
    if (WideW == 64)
      return 2 * N;
    return 3 * N;
  }
  // R3 (2026-11-20): calibrated costs where LLVM's estimate is BELOW APARA's instruction count (calib/calib.py run5,
  // APARA instructions in the compiled .mcode): a 64-bit relational compare has no overflow-free test against 0
  // (5 instructions + the $cmov of a select), i64 smax / smin 6, umax / umin 7, abs i8..i32 4, ctpop 10 / 16 / 26 / 40
  // (SWAR, no instruction). Over-estimates (vector shifts / divides / compares) are left: they only keep loops scalar,
  // which is cheaper on APARA anyway.
  // R3: inlining threshold multiplier (opt-in, measured on held-out sets): an APARA call closes its bundle, uses one of
  // the 64 return-address entries and, with no callee-saved registers, makes the caller save every live value
  unsigned getInliningThresholdMultiplier() const { return APARAInlineMult; }
  InstructionCost getCmpSelInstrCost(unsigned Opcode, Type *ValTy, Type *CondTy, CmpInst::Predicate VecPred,
                                     TTI::TargetCostKind CostKind, const Instruction *I = nullptr) {
    if (calibFor(CostKind) && Opcode == Instruction::ICmp && ValTy && !ValTy->isVectorTy() &&
        ValTy->getScalarSizeInBits() == 64) {
      CmpInst::Predicate P = I ? cast<CmpInst>(I)->getPredicate() : VecPred;
      if (P != CmpInst::BAD_ICMP_PREDICATE && ICmpInst::isRelational(P))
        return 5;
    }
    return BaseT::getCmpSelInstrCost(Opcode, ValTy, CondTy, VecPred, CostKind, I);
  }
  InstructionCost getIntrinsicInstrCost(const IntrinsicCostAttributes &ICA, TTI::TargetCostKind CostKind) {
    if (APARADotPrice && APARAMLDotTTI)
      if (unsigned K = dotWords(dyn_cast_or_null<IntrinsicInst>(ICA.getInst())))
        return 2 * K - 1;                               // K $dot + (K - 1) adds
    Type *RT = ICA.getReturnType();
    {
      const char *N = nullptr;
      switch (ICA.getID()) {
      case Intrinsic::abs: N = "abs"; break;
      case Intrinsic::smax: N = "smax"; break;
      case Intrinsic::smin: N = "smin"; break;
      case Intrinsic::umax: N = "umax"; break;
      case Intrinsic::umin: N = "umin"; break;
      case Intrinsic::ctpop: N = "ctpop"; break;
      case Intrinsic::ctlz: N = "ctlz"; break;
      case Intrinsic::cttz: N = "cttz"; break;
      case Intrinsic::bitreverse: N = "bitreverse"; break;
      default: break;
      }
      if (N)
        if (auto P = aparaPrice("intr", N, RT))
          return *P;
    }
    if (calibFor(CostKind) && RT && RT->isIntegerTy()) {
      unsigned W = RT->getScalarSizeInBits();
      switch (ICA.getID()) {
      case Intrinsic::ctpop:
        return W <= 8 ? 10 : W <= 16 ? 16 : W <= 32 ? 26 : 40;
      case Intrinsic::smax: case Intrinsic::smin:
        if (W == 64)
          return 6;
        break;
      case Intrinsic::umax: case Intrinsic::umin:
        if (W == 64)
          return 7;
        break;
      case Intrinsic::abs:
        if (W < 64)
          return 4;
        break;
      default:
        break;
      }
    }
    return BaseT::getIntrinsicInstrCost(ICA, CostKind);
  }
  InstructionCost getMemoryOpCost(unsigned Opcode, Type *Src, MaybeAlign Alignment, unsigned AddressSpace,
                                  TTI::TargetCostKind CostKind,
                                  TTI::OperandValueInfo OpInfo = {TTI::OK_AnyValue, TTI::OP_None},
                                  const Instruction *I = nullptr) {
    auto LT = getTypeLegalizationCost(Src);
    unsigned WordBytes = WordBits / 8;
    // a quad / pair load or store: ONE $ld / $st ($u256 / $u128) when aligned to its size, else llc splits it
    // into one word access per register (APARATargetLowering::lowerWideLoad / lowerWideStore)
    if ((LT.second == MVT::v4i64 || LT.second == MVT::v2i64) &&
        (Opcode == Instruction::Load || Opcode == Instruction::Store)) {
      unsigned Bytes = LT.second.getSizeInBits() / 8;
      return LT.first * ((Alignment && Alignment->value() >= Bytes) ? 1 : Bytes / WordBytes);
    }
    // 2026-11-24 (-apara-vec-align-cost): the vectoriser asks with the ELEMENT's alignment, but a consecutive access
    // a[iv] (iv a loop counter from 0, step 1) into a global aligned to at least the vector's size is aligned in
    // every vector iteration (measured: 058's <4 x i16> loads end up `align 8..32`, priced as split = 10 instead of 1)
    if (APARAVecAlignCost && I && Src->isVectorTy() && Alignment && (isa<LoadInst>(I) || isa<StoreInst>(I))) {
      const Value *Ptr = isa<LoadInst>(I) ? cast<LoadInst>(I)->getPointerOperand() : cast<StoreInst>(I)->getPointerOperand();
      if (auto *GEP = dyn_cast<GetElementPtrInst>(Ptr))
        if (auto *GV = dyn_cast<GlobalVariable>(GEP->getPointerOperand()->stripPointerCasts())) {
          uint64_t VBytes = Src->getPrimitiveSizeInBits().getFixedValue() / 8;
          const Value *Ix = GEP->getNumIndices() == 2 && PatternMatch::match(GEP->getOperand(1), PatternMatch::m_Zero()) ? GEP->getOperand(2)
                          : GEP->getNumIndices() == 1 ? GEP->getOperand(1) : nullptr;
          if (Ix && GEP->getNumIndices() == 1 && GEP->getSourceElementType()->getPrimitiveSizeInBits() == 0)
            Ix = nullptr;
          auto *Phi = Ix ? dyn_cast<PHINode>(Ix->stripPointerCasts()) : nullptr;
          if (auto *Z = Ix ? dyn_cast<ZExtInst>(Ix) : nullptr) Phi = dyn_cast<PHINode>(Z->getOperand(0));
          if (auto *Sx = Ix ? dyn_cast<SExtInst>(Ix) : nullptr) Phi = dyn_cast<PHINode>(Sx->getOperand(0));
          bool CanonIV = false;
          if (Phi && Phi->getNumIncomingValues() == 2)
            for (unsigned K = 0; K < 2; ++K) {
              auto *C0 = dyn_cast<ConstantInt>(Phi->getIncomingValue(K));
              auto *Inc = dyn_cast<BinaryOperator>(Phi->getIncomingValue(1 - K));
              const APInt *One;
              if (C0 && C0->isZero() && Inc && Inc->getOpcode() == Instruction::Add && Inc->getOperand(0) == Phi &&
                  PatternMatch::match(Inc->getOperand(1), PatternMatch::m_APInt(One)) && One->isOne())
                CanonIV = true;
            }
          if (CanonIV && VBytes && GV->getAlign() && GV->getAlign()->value() >= std::min<uint64_t>(VBytes, 32))
            Alignment = Align(std::min<uint64_t>(VBytes, 32));
        }
    }
    if (!Src->isVectorTy() || !LT.second.isVector() || LT.second.getSizeInBits() != WordBits || !Alignment ||
        Alignment->value() >= WordBytes || (Opcode != Instruction::Load && Opcode != Instruction::Store))
      return BaseT::getMemoryOpCost(Opcode, Src, Alignment, AddressSpace, CostKind, OpInfo, I);
    unsigned P = WordBytes / Alignment->value();
    // 2026-12-06 (-apara-misaligned-vload): a one-word vector load from a global becomes two aligned word loads + a
    // funnel shift (shift left, shift right, or) in APARAMisalignedVLoad -- 5 operations, not 3P - 2 element loads.
    if (APARAMisalignedVLoadCost && Opcode == Instruction::Load && LT.first == 1 && I && isa<LoadInst>(I))
      if (auto *G = dyn_cast<GlobalVariable>(getUnderlyingObject(cast<LoadInst>(I)->getPointerOperand())))
        if (!G->isDeclaration())
          return std::min<InstructionCost>(5, 3 * P - 2);
    return LT.first * (Opcode == Instruction::Load ? 3 * P - 2 : 2 * P - 1);
  }
  // Arithmetic / casts / compares on a quad (v4i64) are NOT overridden: llc expands them into one scalar op per word
  // plus a rebuild of the quad, which is what BasicTTI's scalarisation cost counts with the extract (0) / insert (1)
  // costs above. (An override pricing them at one op per word let the SLP vectorizer pack compare / accumulate
  // chains into quads: h14 / h20 x1.4 with spills. A quad pays only for MOVING data -- APARA has no 64-bit lanes.)
  // Q6 (2026-11-20): a count-down counter in a register for short innermost loops. The branch then tests the
  // counter itself instead of a compare computed in the bundle before it (on today's images 42 loops of < 6 bundles
  // wait one bundle per iteration for that compare); a long loop hides the compare and would only spend one of the
  // 28 registers. Short = at most 4 bundles of instructions (4 x issue width 8 = 32 IR instructions).
  bool isHardwareLoopProfitable(Loop *L, ScalarEvolution &SE, AssumptionCache &, TargetLibraryInfo *,
                                HardwareLoopInfo &HW) {
    auto No = [&](const char *Why) {
      if (APARAHWLoopTrace)
        errs() << "hwloop refuse " << L->getHeader()->getParent()->getName() << " " << L->getHeader()->getName()
               << " depth " << L->getLoopDepth() << ": " << Why << "\n";
      return false;
    };
    if (!APARAHWLoops)
      return false;
    if (!L->isInnermost())
      return No("not innermost");
    unsigned N = 0;
    for (BasicBlock *B : L->blocks())
      for (Instruction &I : *B)
        if (!isa<PHINode>(I) && !I.isDebugOrPseudoInst())
          ++N;
    if (N > APARAHWLoopMax)
      return No("more than 32 instructions");
    // the count is computed in front of the loop on every entry: only one exit (the latch) and a cheap count
    // (first try: a 32-bit unsigned counter needed 7 bundles of min / max code per entry and lost more than the
    // 2 bundles per iteration it saved on a short-trip inner loop)
    BasicBlock *Latch = L->getLoopLatch();
    if (!Latch || L->getExitingBlock() != Latch)
      return No("exit not only at the latch");
    const SCEV *EC = SE.getExitCount(L, Latch);
    unsigned Ops = 0;
    if (isa<SCEVCouldNotCompute>(EC))
      return No("exit count unknown");
    if (!cheapCount(EC, Ops) || Ops > 4)
      return No("exit count not cheap");
    for (BasicBlock *B : L->blocks())
      for (Instruction &I : *B)
        if (isa<CallBase>(I) && !isa<IntrinsicInst>(I))
          return No("call");                             // a call ends the bundle and clobbers every register
    LLVMContext &C = L->getHeader()->getContext();
    HW.CountType = Type::getInt64Ty(C);
    HW.LoopDecrement = ConstantInt::get(HW.CountType, 1);
    HW.CounterInReg = true;
    HW.IsNestingLegal = false;
    HW.PerformEntryTest = false;
    return true;
  }
  // Q6: a trip-count expression that costs few instructions in front of the loop (constants and values free; an
  // add / multiply costs one per extra operand, a cast one; min / max / division / recurrences are not cheap)
  static bool cheapCount(const SCEV *S, unsigned &Ops) {
    if (isa<SCEVConstant>(S) || isa<SCEVUnknown>(S))
      return true;
    if (auto *C = dyn_cast<SCEVCastExpr>(S)) {
      ++Ops;
      return cheapCount(C->getOperand(), Ops);
    }
    if (isa<SCEVAddExpr>(S) || isa<SCEVMulExpr>(S)) {
      auto *N = cast<SCEVNAryExpr>(S);
      Ops += N->getNumOperands() - 1;
      for (const SCEV *X : N->operands())
        if (!cheapCount(X, Ops))
          return false;
      return true;
    }
    return false;
  }
  // ML $dot (ipb-ml-dot, opt-in -apara-ml-dot): a sum of products of two 64-bit vectors of 8 / 16-bit lanes is
  // ONE $dot (+ $accumulate); LoopVectorize prices reduce.add(mul(ext a, ext b)) with this hook and makes such a
  // reduction in-loop when it is cheaper (mulAccInLoopProfitable); SLP uses it too. Other shapes keep BasicTTI's price.
  InstructionCost getMulAccReductionCost(bool IsUnsigned, Type *ResTy, VectorType *Ty, TTI::TargetCostKind CostKind) {
    if (APARAMLDotTTI && isa<FixedVectorType>(Ty) && Ty->getPrimitiveSizeInBits() == 64 &&
        (Ty->getElementType()->isIntegerTy(8) || Ty->getElementType()->isIntegerTy(16)) &&
        ResTy->getIntegerBitWidth() >= 2 * Ty->getScalarSizeInBits())
      return 1;
    // G2-v (-apara-dot-wide): 2 / 4 words = 2 / 4 $dot + 1 / 3 adds (instruction selection splits them, dotFromReduce)
    if (APARAMLDotTTI && APARADotWide && isa<FixedVectorType>(Ty) &&
        (Ty->getPrimitiveSizeInBits() == 128 || Ty->getPrimitiveSizeInBits() == 256) &&
        (Ty->getElementType()->isIntegerTy(8) || Ty->getElementType()->isIntegerTy(16)) &&
        ResTy->getIntegerBitWidth() >= 2 * Ty->getScalarSizeInBits())
      return 2 * (Ty->getPrimitiveSizeInBits() / 64) - 1;
    return BaseT::getMulAccReductionCost(IsUnsigned, ResTy, Ty, CostKind);
  }
  // ML $dot (ipb-ml-dot): keep llvm.vector.reduce.add intact when it sums the lane products of two 8 / 16-bit vectors
  // (mul(sext / zext <8 x i8> | <4 x i16>)): instruction selection turns it into $dot. Every other reduction is expanded
  // as before.
  // the reduce.add(mul(ext a, ext b)) of two 64-bit vectors of 8 / 16-bit lanes that instruction selection turns into $dot
  // number of 64-bit words of the $dot tree's source vectors (1; 2 or 4 with -apara-dot-wide), 0 = not a $dot tree
  static unsigned dotWords(const IntrinsicInst *II) {
    if (!II || II->getIntrinsicID() != Intrinsic::vector_reduce_add)
      return 0;
    auto *M = dyn_cast<BinaryOperator>(II->getArgOperand(0));
    if (!M || M->getOpcode() != Instruction::Mul)
      return 0;
    auto *A = dyn_cast<CastInst>(M->getOperand(0));
    auto *B = dyn_cast<CastInst>(M->getOperand(1));
    if (!A || !B || A->getOpcode() != B->getOpcode() ||
        (A->getOpcode() != Instruction::SExt && A->getOpcode() != Instruction::ZExt))
      return 0;
    auto *VT = dyn_cast<FixedVectorType>(A->getSrcTy());
    if (!VT || VT != B->getSrcTy() || !(VT->getElementType()->isIntegerTy(8) || VT->getElementType()->isIntegerTy(16)))
      return 0;
    unsigned Bits = VT->getPrimitiveSizeInBits();
    if (Bits == 64)
      return 1;
    return APARADotWide && (Bits == 128 || Bits == 256) ? Bits / 64 : 0;
  }
  static bool isDotTree(const IntrinsicInst *II) { return dotWords(II) != 0; }

  // C1 (2026-12-05, -apara-dot-price, needs -apara-ml-dot): the whole $dot tree is ONE instruction (APARA fact): the
  // reduce is priced 1 and its ext / mul operands used only by it 0. Before: with -apara-split-vectors the reduce alone
  // cost 57 (code size), so the unroller kept $dot loops rolled (gap3/dm008_fir1d).
  static bool feedsOnlyDot(const Value *V, int Depth = 0) {
    if (!V || !V->hasOneUse() || Depth > 1)
      return false;
    const User *U = *V->user_begin();
    if (auto *II = dyn_cast<IntrinsicInst>(U))
      return isDotTree(II);
    auto *BO = dyn_cast<BinaryOperator>(U);
    return BO && BO->getOpcode() == Instruction::Mul && feedsOnlyDot(BO, Depth + 1);
  }
  // P1b-2b: a one-register vector (8 x i8, 4 x i16, 2 x i32) sum is ONE $vreduce + (instruction selection)
  static bool isOneRegIntVector(Type *Ty) {
    auto *VT = dyn_cast<FixedVectorType>(Ty);
    return VT && VT->getElementType()->isIntegerTy() && VT->getPrimitiveSizeInBits() == 64 &&
           VT->getScalarSizeInBits() >= 8;
  }
  bool shouldExpandReduction(const IntrinsicInst *II) const {
    if (APARAMLDotTTI && isDotTree(II))
      return false;
    if (APARAVReduce && II->getIntrinsicID() == Intrinsic::vector_reduce_add &&
        isOneRegIntVector(II->getArgOperand(0)->getType()))
      return false;
    return true;
  }
  InstructionCost getArithmeticReductionCost(unsigned Opcode, VectorType *Ty, std::optional<FastMathFlags> FMF,
                                             TTI::TargetCostKind CostKind) {
    if (APARAVReduce && Opcode == Instruction::Add && isOneRegIntVector(Ty))
      return 1;                                          // one $vreduce + (measured: price/runs/ops_*)
    const char *N = Opcode == Instruction::Add ? "add" : Opcode == Instruction::Or ? "or"
                  : Opcode == Instruction::And ? "and" : Opcode == Instruction::Xor ? "xor" : nullptr;
    if (N)
      if (auto P = aparaPrice("red", N, Ty))
        return *P;
    return BaseT::getArithmeticReductionCost(Opcode, Ty, FMF, CostKind);
  }
  InstructionCost getMinMaxReductionCost(Intrinsic::ID IID, VectorType *Ty, FastMathFlags FMF,
                                         TTI::TargetCostKind CostKind) {
    const char *N = IID == Intrinsic::smax ? "smax" : IID == Intrinsic::smin ? "smin" : IID == Intrinsic::umax ? "umax"
                  : IID == Intrinsic::umin ? "umin" : nullptr;
    if (N)
      if (auto P = aparaPrice("red", N, Ty))
        return *P;
    return BaseT::getMinMaxReductionCost(IID, Ty, FMF, CostKind);
  }
  // PART A experiment (2026-11-23, opt-in -apara-no-profile-peel): LLVM peels loops whose profile-estimated trip
  // count is small (PeelProfiledIterations, no command-line control in LLVM 18). Measurement knob only.
  // Cost-input fix 3a (2026-11-23, opt-in -apara-branch-cost): a conditional branch on APARA closes its bundle and
  // needs its condition one bundle earlier; LLVM's generic price is 1 (one instruction). Price it as the expected
  // issue slots lost at a forced bundle end = half the issue width (machine model: 8 slots -> 4). Feeds SimplifyCFG
  // speculation, if-conversion and unroll size decisions through the generic cost queries.
  // teach T2: SimplifyCFG may speculate an if-arm of up to this many issue slots (instructions + selects) instead of its
  // generic "one cheap instruction" (SimplifyCFG.cpp SpeculativelyExecuteBB). 0 = generic behaviour. The branch price is NOT
  // changed (getCFInstrCost above stays generic): the blanket branch = 4 broke unroll / vectoriser decisions (audit 2026-11-23).
  unsigned getSpeculationSlots() const { return APARATeachT2 ? APARAFacts::BranchLostSlots : 0; }
  InstructionCost getCFInstrCost(unsigned Opcode, TTI::TargetCostKind CostKind, const Instruction *I = nullptr) {
    if (APARABranchCost && Opcode == Instruction::Br && CostKind == TTI::TCK_RecipThroughput)
      if (auto *Br = dyn_cast_or_null<BranchInst>(I); !I || (Br && Br->isConditional()))
        return 4;
    return BaseT::getCFInstrCost(Opcode, CostKind, I);
  }
  // Cost-input fix 3b (2026-11-23, opt-in -apara-inline-loopbound): a call passing a CONSTANT argument that the callee
  // compares (directly or through a cast) -- typically a loop bound -- gets a threshold bonus of one normal threshold:
  // after inlining the constant reaches the loop, which can then be fully unrolled / simplified (the duff / cnt
  // mechanism of Milestone 2). Generic LLVM gives constant arguments only small per-instruction bonuses.
  unsigned adjustInliningThreshold(const CallBase *CB) const {
    if (!APARAInlineLoopBound)
      return 0;
    const Function *F = CB->getCalledFunction();
    if (!F || F->isDeclaration())
      return 0;
    for (unsigned K = 0; K < CB->arg_size() && K < F->arg_size(); ++K) {
      if (!isa<ConstantInt>(CB->getArgOperand(K)))
        continue;
      SmallVector<const Value *, 8> Work{F->getArg(K)};
      SmallPtrSet<const Value *, 16> Seen;
      while (!Work.empty()) {
        const Value *V = Work.pop_back_val();
        if (!Seen.insert(V).second || Seen.size() > 16)
          continue;
        for (const User *U : V->users()) {
          if (isa<ICmpInst>(U))
            return 225;                                // one normal -O2 threshold
          if (isa<CastInst>(U))
            Work.push_back(U);
        }
      }
    }
    return 0;
  }
  // Cost-input fix 1 (2026-11-23): the calibrated costs (calib/calib.py) are EXECUTION costs. With
  // -apara-calib-throughput-only they answer only throughput / latency queries (vectoriser, SimplifyCFG speculation,
  // if-conversion); code-size queries (unroll loop-size estimates, inline size) keep the generic scale their thresholds
  // were set with -- applying them to size made loops "look bigger" and lost full unrolls (r2_032 x1.99, ggc x2.02).
  static bool calibFor(TTI::TargetCostKind K) {
    return APARACalibCosts && (!APARACalibThroughputOnly || K == TTI::TCK_RecipThroughput || K == TTI::TCK_Latency);
  }
  void getPeelingPreferences(Loop *L, ScalarEvolution &SE, TTI::PeelingPreferences &PP) {
    BaseT::getPeelingPreferences(L, SE, PP);
    if (APARANoProfilePeel)
      PP.PeelProfiledIterations = false;
    if (APARAPeelModel && PP.PeelProfiledIterations)
      PP.PeelProfiledIterations = profilePeelProfitable(L, SE);
  }
  // Milestone 3 (2026-11-23, opt-in -apara-peel-model): LLVM peels a loop whose PROFILE trip-count estimate T is <= 7
  // by exactly T iterations, with only a size check. APARA rule (PEELING_PHASE2.md) -- legality stays LLVM's, LLVM's
  // static peel reasons are untouched (they do not read PeelProfiledIterations), the profile is never proof:
  //  1 stable trip count: no exit condition depends on a value loaded (or returned by a call) inside the loop --
  //    a data-dependent exit varies per entry -> the copies do not replace the loop
  //  2 consistency: T above SCEV's proven maximum trip count -> the estimate is not trusted
  //  3 displaced unrolling: the T copies (T x loop size) must not push the enclosing loop over its partial-unroll
  //    threshold (it would lose its unrolling -- the insertsort mechanism)
  //  4 code size: T x loop size must fit this loop's IMEM share (R1 budget, the same share unrolling gets)
  //  5 registers: the copies are straight-line copies of the same body -- peak pressure is the body's; no extra rule
  static unsigned loopSize(Loop *L) {
    unsigned N = 0;
    for (BasicBlock *B : L->blocks())
      for (Instruction &I : *B)
        if (!I.isDebugOrPseudoInst())
          ++N;
    return N;
  }
  // rule 1: does any exit condition depend on a value LOADED (or returned by a call) inside the loop? Operands are
  // followed inside the loop (phis included, bounded walk); loop-invariant values and induction arithmetic are fine.
  static bool exitDependsOnLoadedData(Loop *L) {
    SmallVector<BasicBlock *, 4> Exiting;
    L->getExitingBlocks(Exiting);
    SmallPtrSet<const Value *, 32> Seen;
    SmallVector<const Value *, 32> Work;
    for (BasicBlock *B : Exiting)
      if (auto *Br = dyn_cast<BranchInst>(B->getTerminator()))
        if (Br->isConditional())
          Work.push_back(Br->getCondition());
        else
          return true;
      else
        return true;                                  // switch / other exits: be conservative
    while (!Work.empty()) {
      const Value *V = Work.pop_back_val();
      auto *I = dyn_cast<Instruction>(V);
      if (!I || !L->contains(I) || !Seen.insert(I).second)
        continue;
      if (Seen.size() > 64 || isa<LoadInst>(I) || isa<CallBase>(I))
        return true;
      for (const Value *Op : I->operands())
        Work.push_back(Op);
    }
    return false;
  }
  bool profilePeelProfitable(Loop *L, ScalarEvolution &SE) const {
    std::optional<unsigned> T = getLoopEstimatedTripCount(L);
    if (!T || *T == 0)
      return true;                                   // LLVM will not profile-peel this loop anyway
    const char *Why = nullptr;
    unsigned Size = loopSize(L), Max = SE.getSmallConstantMaxTripCount(L);
    unsigned Limit = APARAImemBudget ? std::max<unsigned>(APARAUnrollThreshold, budgetShare(L)) : APARAUnrollThreshold;
    if (exitDependsOnLoadedData(L))
      Why = "data-dependent exit (trip count varies per entry)";
    else if (Max && *T > Max)
      Why = "profile estimate above the proven maximum trip count";
    else if (Loop *P = L->getParentLoop()) {
      unsigned PS = loopSize(P);
      if (PS <= Limit && PS + *T * Size > Limit)
        Why = "the copies would make the enclosing loop too big to unroll";
    }
    if (!Why && *T * Size > Limit)
      Why = "copies exceed the loop's IMEM share";
    if (APARAPeelModelTrace)
      errs() << "apara-peel-model: " << L->getHeader()->getParent()->getName() << " " << L->getHeader()->getName()
             << " T=" << *T << " size=" << Size << " max=" << Max << " limit=" << Limit << " -> "
             << (Why ? "REFUSE: " : "ALLOW") << (Why ? Why : "") << "\n";
    return !Why;
  }
  void getUnrollingPreferences(Loop *L, ScalarEvolution &SE, TTI::UnrollingPreferences &UP,
                               OptimizationRemarkEmitter *ORE) {
    BaseT::getUnrollingPreferences(L, SE, UP, ORE);
    UP.Partial = true;
    UP.Runtime = APARAUnrollRuntime;
    UP.UpperBound = APARAUnrollUpperBound;   // what-if 2026-11-19: full unroll to a known max trip count (opt-in)                             // remainder loops (LLVM's, exact)
    // A bundle holding a load / store / branch takes 8 words, so IMEM holds >= 512 such bundles; one loop may
    // grow to a quarter of that.
    UP.Threshold = UP.PartialThreshold = APARAUnrollThreshold;  // default ImemWords / 8 / 4
    // U2 (2026-12-05, -apara-unroll-analyze, loopshape/S2_unroll): LLVM's own full-unroll benefit analysis
    // (analyzeLoopUnrollCost: simulates the unrolled loop, counts what folds away, boosts the threshold up to 4x when
    // unrolling removes work) runs only for trip counts <= MaxIterationsCountToAnalyze, default 10. APARA lets it see
    // every loop whose trip count is within the per-loop size threshold (ImemWords / 8 / 4) -- no new constant.
    if (APARAUnrollAnalyze)
      UP.MaxIterationsCountToAnalyze = APARAUnrollThreshold;
    // R1 (2026-11-20): one code-size budget for the whole program instead of the fixed per-loop threshold. At the
    // first unrolling query of a module its size is estimated from the IR (instructions x 2.5 image words: the
    // measured median is 1.84 words per optimised IR instruction, p90 4.6 -- bundles holding a load / store / branch
    // are padded to 8 words); the budget is 75 % of IMEM minus that estimate, shared by the module's loops (back
    // edges). A loop's threshold is its share, never below the fixed default, never above the budget: small
    // programs may unroll more, a program near the IMEM limit unrolls no more than before.
    if (APARAImemBudget) {
      unsigned Share = budgetShare(L);
      if (Share > UP.Threshold) {
        if (APARAImemBudgetMode != 2)
          UP.Threshold = Share;                              // full unrolling
        if (APARAImemBudgetMode != 1)
          UP.PartialThreshold = Share;                       // partial / runtime unrolling
      }
    }
    if (APARAUnrollPressure)
      if (unsigned F = pressureCount(L))
        UP.MaxCount = std::min(UP.MaxCount, F);
    if (APARAUnrollModel)
      modelCount(L, SE, UP);
    // R1 IMEM guard (2026-11-20): clang compiles every program unguarded first (a program that fits is unchanged);
    // only when the image does not fit IMEM does it recompile the module at O2 with a growing guard level
    if (unsigned G = APARAImemGuard; G && APARAImemGuardOrder) {
      // budget ordering (UFS / knapsack inlining literature; R1): a level removes unrolling only from loops whose
      // estimated execution count is below 16^G (G = 4: every loop); hot loops keep O2 unrolling longest. The count
      // is the product of the trip counts of the loop and its enclosing loops (exact, else SCEV's maximum, else 8 =
      // one issue width per unknown level). G >= 4 also turns interleaving / vectorisation off (see the hooks).
      uint64_t Est = 1;
      for (Loop *X = L; X; X = X->getParentLoop()) {
        unsigned T = SE.getSmallConstantTripCount(X);
        if (!T)
          T = SE.getSmallConstantMaxTripCount(X);
        Est = std::min<uint64_t>(Est * (T ? T : 8), 1u << 30);
      }
      if (G >= 4 || Est < (uint64_t(1) << (4 * G))) {
        UP.Partial = UP.Runtime = false;
        UP.Threshold = std::min(UP.Threshold, 16u);
      }
    } else if (unsigned G = APARAImemGuard) {
      if (G >= 3) {
        UP.Partial = UP.Runtime = false;
        UP.Threshold = std::min(UP.Threshold, 16u);
      } else {
        UP.Threshold >>= G;
        UP.PartialThreshold >>= G;
      }
    }
    // L5 (2026-11-22, LOOP_ARRAY_MECHANISM.md): unroll-and-jam with an APARA register rule. Called for the OUTER loop
    // L of a 2-deep nest by LoopUnrollAndJamPass. Copies jammed into the inner loop S each need their own registers
    // for S's carried values, the outer-iteration values S reads and the loads in S that change with L; values
    // invariant in both loops are shared. Cap: copies x per-copy + shared <= 28 pool registers.
    // Added AFTER the normal preferences; touches only UnrollAndJam and MaxCount (the normal unroller only fully
    // unrolls outer loops).
    if (APARAUnrollAndJam && L->getSubLoops().size() == 1) {
      Loop *S = L->getSubLoops()[0];
      UP.UnrollAndJam = true;
      SmallPtrSet<const Value *, 32> Shared, OuterVals;
      unsigned PerCopy = 0;
      for (PHINode &P : S->getHeader()->phis()) {
        (void)P;
        ++PerCopy;
      }
      for (BasicBlock *B : S->blocks())
        for (Instruction &I : *B) {
          if (auto *Ld = dyn_cast<LoadInst>(&I)) {
            const SCEV *A = SE.getSCEV(Ld->getPointerOperand());
            if (!SE.isLoopInvariant(A, L))
              ++PerCopy;
          }
          for (const Use &U : I.operands()) {
            auto *D = dyn_cast<Instruction>(U.get());
            if (!D || S->contains(D))
              continue;
            if (L->contains(D))
              OuterVals.insert(D);
            else
              Shared.insert(D);
          }
        }
      PerCopy += OuterVals.size();
      // copies chained through memory do not overlap: the inner loop stores to an object and loads from the SAME
      // object (or an unidentified one) at an address that changes with the jammed outer loop L -> a copy may read
      // what another copy wrote (in-place updates at an address invariant in L are merged after jamming: allowed)
      bool MemChain = false;
      unsigned WindowCap = ~0u;
      auto Obj = [](const Value *P) -> const Value * {
        const Value *O = getUnderlyingObject(P);
        return isIdentifiedObject(O) ? O : nullptr;    // alloca, global, noalias argument / call
      };
      SmallVector<const StoreInst *, 8> Stores;            // stores anywhere in the nest (inner loop, and the outer
      for (BasicBlock *B : L->blocks())                     // body before / after it): a copy reads what another wrote
        for (Instruction &I : *B)
          if (auto *St = dyn_cast<StoreInst>(&I))
            Stores.push_back(St);
      for (BasicBlock *B : S->blocks())
        for (Instruction &I : *B)
          if (auto *Ld = dyn_cast<LoadInst>(&I)) {
            if (SE.isLoopInvariant(SE.getSCEV(Ld->getPointerOperand()), L))
              continue;
            const Value *OL = Obj(Ld->getPointerOperand());
            for (const StoreInst *St : Stores) {
              const Value *OS = Obj(St->getPointerOperand());
              bool SameAddr = SE.getSCEV(Ld->getPointerOperand()) == SE.getSCEV(const_cast<Value *>(St->getPointerOperand()));
              if (SameAddr) {
                // in-place update of one element by each copy: the copies' elements must be provably distinct to
                // the back end, i.e. reachable from one base with the 10-bit offset: (copies - 1) x |stride in L|
                // <= 511 bytes. Stride = how far the address moves per iteration of L.
                const SCEV *A = SE.getSCEV(Ld->getPointerOperand());
                if (auto *AR = dyn_cast<SCEVAddRecExpr>(A))
                  if (AR->getLoop() == S)
                    A = AR->getStart();
                int64_t Stride = 0;
                if (auto *AL = dyn_cast<SCEVAddRecExpr>(A))
                  if (AL->getLoop() == L)
                    if (auto *C = dyn_cast<SCEVConstant>(AL->getStepRecurrence(SE)))
                      Stride = std::abs(C->getAPInt().getSExtValue());
                if (!Stride)
                  MemChain = true;                     // cannot tell how far apart the copies are
                else
                  WindowCap = std::min<unsigned>(WindowCap, 1 + 511 / Stride);
                continue;
              }
              if (!OL || !OS || OL == OS)
                MemChain = true;
            }
          }
      unsigned Pool = APARAFacts::PoolRegs, Sh = Shared.size();
      unsigned Cap = (Sh < Pool && PerCopy) ? std::max(1u, (Pool - Sh) / PerCopy) : 1u;
      // one divider: copies that divide take turns on it, so jamming adds no parallel work
      bool Divides = false;
      for (BasicBlock *B : S->blocks())
        for (Instruction &I : *B)
          if (auto *BO = dyn_cast<BinaryOperator>(&I))
            switch (BO->getOpcode()) {
            case Instruction::SDiv: case Instruction::UDiv: case Instruction::SRem: case Instruction::URem:
              Divides = true;
              break;
            default:
              break;
            }
      Cap = std::min(Cap, WindowCap);
      if (MemChain || Divides || Cap < 2)
        UP.UnrollAndJam = false;                       // no jam; normal preferences untouched
      else
        UP.MaxCount = std::min(UP.MaxCount, Cap);
      if (APARAUnrollAndJamTrace)
        errs() << "apara-ujam " << L->getHeader()->getParent()->getName() << " outer=" << L->getHeader()->getName()
               << " percopy=" << PerCopy << " shared=" << Sh << " cap=" << Cap << (MemChain ? " (memory chain)" : "") << (Divides ? " (divides)" : "") << "\n";
    }
  }
  // R1 v2 (2026-11-20): partial unroll count per loop from an APARA bundle estimate instead of a size threshold
  // (v1 lesson: raising thresholds unrolls loops that gain nothing and slows held-out programs). For an innermost
  // single-block loop, from the IR (all latencies 1, isa.txt):
  //   O  = loop control paid once per unrolled body: values SCEV sees as affine recurrences of the loop (induction
  //        variables, IV-indexed addresses -- copy k becomes [base + k*step]), the exit compare, the branch
  //   N  = the other instructions (TTI code-size cost; free casts / folded GEPs are 0), M = loads + stores (words),
  //   D  = hardware divides, H = dependence height of one iteration, Rc = longest carried chain (reductions,
  //        non-affine recurrences: header phi -> its latch value)
  //   bundles(F) = max(ceil((F*N + O) / 8), ceil(F*M / 4), F*D, H + (F-1)*Rc)    (F copies overlap)
  // A candidate F (below) replaces the current count only if bundles per original iteration drop by >= 10 % (code size and
  // the remainder are not free), F <= 8. F = 1 turns partial
  // unrolling off for the loop. The count is LLVM's MaxCount; the size threshold is raised to fit F only within the
  // whole-program IMEM budget (budgetShare), so a program near the IMEM limit never grows. Full unrolling unchanged.
  void modelCount(Loop *L, ScalarEvolution &SE, TTI::UnrollingPreferences &UP) {
    if (!L->isInnermost() || L->getNumBlocks() != 1)
      return;
    BasicBlock *B = L->getHeader();
    auto *BI = dyn_cast<BranchInst>(B->getTerminator());
    if (!BI || !BI->isConditional() || B->size() > 512)
      return;
    const DataLayout &DL = B->getModule()->getDataLayout();
    auto Affine = [&](const Instruction &I) {
      if (isa<PHINode>(I) && I.getType()->isFloatingPointTy())
        return false;
      if (I.mayReadOrWriteMemory() || !SE.isSCEVable(I.getType()))
        return false;
      auto *AR = dyn_cast<SCEVAddRecExpr>(SE.getSCEV(const_cast<Instruction *>(&I)));
      return AR && AR->getLoop() == L && AR->isAffine();
    };
    const Instruction *Cmp = dyn_cast<Instruction>(BI->getCondition());
    DenseMap<const Instruction *, unsigned> Lat;   // latency of each instruction (0 = free)
    unsigned N = 0, O = 1, M = 0, D = 0, LS = 0;   // O starts with the branch
    for (Instruction &I : *B) {
      if (I.isTerminator() || isa<PHINode>(I) || I.isDebugOrPseudoInst())
        continue;
      if (isa<CallBase>(I) && !isa<IntrinsicInst>(I))
        return;                                    // a call ends the bundle and clobbers registers: no opinion
      unsigned C = 1;
      SmallVector<const Value *, 4> Ops(I.operand_values());
      InstructionCost IC = getInstructionCost(&I, Ops, TTI::TCK_CodeSize);
      if (IC.isValid())
        C = unsigned(*IC.getValue());
      LS += C;
      Lat[&I] = C;
      if (isa<LoadInst>(I) || isa<StoreInst>(I)) {
        Type *T = isa<LoadInst>(I) ? I.getType() : cast<StoreInst>(I).getValueOperand()->getType();
        M += std::max<uint64_t>(1, (DL.getTypeStoreSize(T).getFixedValue() + 7) / 8);
      }
      if ((I.getOpcode() == Instruction::UDiv || I.getOpcode() == Instruction::SDiv ||
           I.getOpcode() == Instruction::URem || I.getOpcode() == Instruction::SRem) &&
          !isa<Constant>(I.getOperand(1)))
        D += I.getType()->isVectorTy() ? cast<FixedVectorType>(I.getType())->getNumElements() : 1;
      if (&I == Cmp || Affine(I))
        O += C;
      else
        N += C;
    }
    // H: longest path, a value is ready lat bundles after its operands (block order is a topological order)
    DenseMap<const Instruction *, unsigned> Depth;
    unsigned H = 1;
    for (Instruction &I : *B) {
      auto It = Lat.find(&I);
      if (It == Lat.end())
        continue;
      unsigned In = 0;
      for (const Value *V : I.operands())
        if (auto *J = dyn_cast<Instruction>(V))
          In = std::max(In, Depth.lookup(J));
      Depth[&I] = In + It->second;
      H = std::max(H, Depth[&I]);
    }
    // Rc: per non-affine header phi, longest path phi -> its latch value
    unsigned Rc = 0;
    for (PHINode &P : B->phis()) {
      if (Affine(P))
        continue;
      auto *V = dyn_cast<Instruction>(P.getIncomingValueForBlock(B));
      if (!V || V->getParent() != B)
        continue;
      DenseMap<const Instruction *, unsigned> Dist;   // path length from P; absent = not reached
      Dist[&P] = 0;
      for (Instruction &I : *B) {
        auto It = Lat.find(&I);
        if (It == Lat.end())
          continue;
        bool Reached = false;
        unsigned In = 0;
        for (const Value *U : I.operands())
          if (auto *J = dyn_cast<Instruction>(U)) {
            auto DI = Dist.find(J);
            if (DI != Dist.end()) {
              Reached = true;
              In = std::max(In, DI->second);
            }
          }
        if (Reached)
          Dist[&I] = In + It->second;
      }
      auto DV = Dist.find(V);
      if (DV != Dist.end())
        Rc = std::max(Rc, std::max(1u, DV->second));
    }
    auto Bundles = [&](unsigned F) {
      unsigned R = std::max({APARAFacts::ceilDiv(F * N + O, APARAFacts::IssueWidth), APARAFacts::ceilDiv(F * M, APARAFacts::MemLanes),
                             F * D, H + (F - 1) * Rc, 1u});
      return double(R) / F;
    };
    // No register-pressure veto: pressureCount as a cap is NO-GO (IPB_STUDY.md fix 2: h05 564 -> 756, h09 842 -> 1119;
    // unrolling buys more than the rebuilt constants cost). At most 8 copies.
    unsigned RegF = 8;
    // Candidates: without a remainder loop LLVM unrolls a constant trip count only by a divisor of it, so a
    // power-of-two cap that does not divide the trip count would push LLVM down to a smaller divisor (fdtd_2d:
    // default 5, cap 4 -> 3). Known trip count: its divisors 2..8 (at most 8 copies); otherwise 2, 4, 8.
    SmallVector<unsigned, 8> Cand;
    unsigned TC = SE.getSmallConstantTripCount(L);
    if (TC) {
      for (unsigned F = 2; F <= std::min(8u, TC); ++F)
        if (TC % F == 0)
          Cand.push_back(F);
    } else
      Cand.append({2u, 4u, 8u});
    unsigned Best = 1;
    for (unsigned F : Cand)
      if (F <= RegF && Bundles(F) <= 0.9 * Bundles(Best))
        Best = F;
    unsigned Need = Best * (LS - std::min(LS, UP.BEInsns)) + UP.BEInsns;
    bool Fits = Need <= UP.PartialThreshold;
    if (Best > 1 && !Fits) {
      unsigned Cap = budgetShare(L);
      if (Need <= Cap) {
        UP.PartialThreshold = Need;
        Fits = true;
      }
    }
    if (Best == 1) {
      UP.Partial = false;
      UP.Runtime = false;
    }
    UP.MaxCount = std::min(UP.MaxCount, Best);
    if (APARAUnrollModelTrace)
      errs() << "apara-unroll-model: " << B->getParent()->getName() << ":" << B->getName() << " N=" << N
             << " O=" << O << " M=" << M << " D=" << D << " H=" << H << " Rc=" << Rc << " LS=" << LS
             << " regF=" << RegF << " TC=" << TC << " b1=" << Bundles(1) << " F=" << Best << " b=" << Bundles(Best)
             << (Fits ? "" : " (size threshold caps F)") << "\n";
  }
  // R1: IR-unit share of the program's code-size budget for one loop (0 = none). Cached per module.
  static unsigned budgetShare(Loop *L) {
    static const Module *Cached = nullptr;
    static unsigned Share = 0;
    const Module *M = L->getHeader()->getModule();
    if (M == Cached)
      return Share;
    Cached = M;
    unsigned Insts = 0, Loops = 0;
    for (const Function &F : *M) {
      if (F.isDeclaration())
        continue;
      DenseMap<const BasicBlock *, unsigned> Order;
      unsigned K = 0;
      for (const BasicBlock &B : F)
        Order[&B] = K++;
      for (const BasicBlock &B : F) {
        Insts += B.size();
        if (const Instruction *T = B.getTerminator())
          for (const BasicBlock *S : successors(T))
            if (Order.lookup(S) <= Order.lookup(&B))
              ++Loops;                                       // a back edge in layout order
      }
    }
    const double WordsPerInst = 2.5, Fraction = 0.75;
    double Free = Fraction * ImemWords - WordsPerInst * Insts;
    Share = Free <= 0 ? 0 : unsigned(Free / WordsPerInst / std::max(1u, Loops));
    return Share;
  }
  // fix 2 (2026-11-19): pressure-aware unrolling. The unroller sizes a loop by code size only; on APARA the 28 pool
  // registers run out first (an x8 loop with several arrays rebuilt its constants every iteration). Estimate, per
  // loop, from the IR: P = peak number of loop-defined values live at once in one iteration (a linear scan over the
  // blocks in order; a value lives from its definition to its last use in the iteration, to the end when a header
  // phi carries it), C = carried values (header phis), I = values from outside used in the loop (arguments,
  // instructions, global addresses) plus constants that need a register (not an imm10 operand of + - << >>, or of
  // & | ^ * with -apara-alu-imm; 0 is $r0). The unrolled copies overlap, so F copies need about I + C + F * P
  // registers: the largest F in {8, 4, 2, 1} with I + C + F * P <= 28 caps LLVM's count (MaxCount); the code-size
  // rule still applies. 0 = no cap (no estimate).
  unsigned pressureCount(Loop *L) const {
    if (!L->isInnermost() || L->getNumBlocks() > 8)
      return 0;
    SmallPtrSet<const Value *, 32> Inv;
    SmallPtrSet<const Instruction *, 32> Carried;
    BasicBlock *H = L->getHeader();
    for (PHINode &Phi : H->phis())
      for (Value *In : Phi.incoming_values())
        if (auto *I = dyn_cast<Instruction>(In))
          if (L->contains(I))
            Carried.insert(I);
    auto ImmOK = [&](const Instruction &U, const ConstantInt *C) {
      if (C->isZero())
        return true;
      if (!isInt<10>(C->getSExtValue()))
        return false;
      switch (U.getOpcode()) {
      case Instruction::Add: case Instruction::Sub: case Instruction::Shl: case Instruction::LShr:
      case Instruction::AShr: case Instruction::ICmp: case Instruction::GetElementPtr:
        return true;
      case Instruction::And: case Instruction::Or: case Instruction::Xor: case Instruction::Mul:
        return bool(APARAALUImm);
      default:
        return false;
      }
    };
    // positions: every instruction in block order, so a value's last use bounds its interval
    DenseMap<const Instruction *, unsigned> Pos;
    unsigned N = 0;
    for (BasicBlock *B : L->blocks())
      for (Instruction &I : *B)
        Pos[&I] = N++;
    std::vector<int> Delta(N + 2, 0);
    for (BasicBlock *B : L->blocks())
      for (Instruction &I : *B) {
        for (const Use &Op : I.operands()) {
          const Value *V = Op.get();
          if (auto *C = dyn_cast<ConstantInt>(V)) {
            if (!ImmOK(I, C))
              Inv.insert(C);
          } else if (isa<Argument>(V) || isa<GlobalValue>(V) ||
                     (isa<Instruction>(V) && !L->contains(cast<Instruction>(V))))
            Inv.insert(V);
        }
        if (I.getType()->isVoidTy() || isa<PHINode>(I) || I.isTerminator())
          continue;
        unsigned Def = Pos[&I], Last = Def;
        bool ToEnd = Carried.count(&I);
        for (const User *U : I.users())
          if (auto *UI = dyn_cast<Instruction>(U)) {
            auto It = Pos.find(UI);
            if (It == Pos.end() || isa<PHINode>(UI))
              ToEnd = true;                         // used after the loop / by the next iteration
            else
              Last = std::max(Last, It->second);
          }
        if (ToEnd)
          Last = N;
        if (Last == Def)
          continue;                                 // dead or used by the same instruction only
        Delta[Def] += 1;
        Delta[Last] -= 1;
      }
    int Live = 0, Peak = 0;
    for (unsigned K = 0; K <= N; ++K) {
      Live += Delta[K];
      Peak = std::max(Peak, Live);
    }
    unsigned Fixed = Inv.size() + Carried.size();
    unsigned P = std::max(1, Peak - int(Carried.size()));  // carried values do not multiply with unrolling
    for (unsigned F : {8u, 4u, 2u})
      if (Fixed + F * P <= PoolRegs)
        return F;
    return 1;
  }
};
} // namespace llvm
#endif
