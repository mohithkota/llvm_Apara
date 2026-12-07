//===-- APARAFacts.h - the APARA machine facts, in one place (T0, 2026-12-04) ===//
//
// Owner's goal: LLVM must not depend on any other CPU's numbers or decisions. Every APARA number that a decision in
// the front end, the middle end (TTI, hub, unroll / jam / accumulator plans, border versioning) or the back end
// (bundler, image, IMEM guard, pipeliner) uses is defined here once and read from here.
// Sources: macros_exp/TUNING_INPUTS.md rows A1-A16 (ISA docs + measurements), APARA.td (scheduling model).
// Calibrated operation costs (i64 compare / min / max / abs / ctpop, divide by constant) stay in their tables in
// APARATargetTransformInfo.h (calib/calib.py output); they will move here when T1 / T3 make them defaults.
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIB_TARGET_APARA_APARAFACTS_H
#define LLVM_LIB_TARGET_APARA_APARAFACTS_H

namespace llvm {
namespace APARAFacts {
// A1 issue: 8 instructions (slots) per bundle; one bundle = one tick
constexpr unsigned IssueWidth = 8;
// A2 memory: at most 4 loads / stores per bundle (each also takes a slot). MEASURED P1a 2026-12-05: assembler rule
// (alignFullBundleToLanes, slots 4-7); the aligner prints Error but exits 0 -- treat any Error as a failure
constexpr unsigned MemLanes = 4;
// A3 control transfer: 1 per bundle, last in the bundle; A14: a taken branch costs nothing beyond ending the bundle
constexpr unsigned CtiPerBundle = 1, TakenBranchExtraTicks = 0;
// teach T2 (branch vs select): a conditional branch ends its bundle, so on average (fill uniform over 0..8) half the issue
// slots of that bundle stay empty = IssueWidth / 2 slots; a select ($cmov) or a speculated ALU instruction costs 1 slot;
// a taken branch adds no ticks (A14). So an if-arm of <= BranchLostSlots slots (instructions + selects) is cheaper as selects.
constexpr unsigned BranchLostSlots = IssueWidth / 2;
// A4 / A16 divider: 1 divide per bundle, a new one can issue every bundle (no stall). A4 MEASURED P1a 2026-12-05 (slot 1)
constexpr unsigned DivLanes = 1;
// teach T3 (native divide): latency in bundles of a divide by a constant. Native `/` = Latency (A5: one bundle, A16: no
// stall). The multiply-by-reciprocal expansion of i8..i32 / pow2 divides is 2..9 instructions (calib/calib.py, see
// APARATargetTransformInfo.h SDivK/UDivK); its dependence chain (mul, shift, sign fix-up) is taken as 4 bundles --
// NOT VERIFIED per divisor (estimate from the instruction sequences; measure with -apara-div-cheap what-ifs).
constexpr unsigned DivNativeDepth = 1, DivExpandedDepth = 4;
// A5 latency: every result is usable in the NEXT bundle (no same-bundle forwarding); loads too. MEASURED P1a
// 2026-12-05: all 432 integer instruction x type rows (apara-macros/docs/steps/P1a_price_list.md)
constexpr unsigned Latency = 1;
// A6 registers: 28 allocatable (r1-r25, r29-r31); r0 = 0, r26 FP, r27 SP, r28 GP
constexpr unsigned PoolRegs = 28;
// word size
constexpr unsigned WordBits = 64, WordBytes = WordBits / 8;
// A7 / A15 code size: IMEM 4,096 words; every bundle of the final image takes 8 words -> 512 bundles
constexpr unsigned ImemWords = 4096, WordsPerBundle = 8, ImemBundles = ImemWords / WordsPerBundle;
// A8 immediates: imm10 on ALU / ld / st; branch reach in words
constexpr int Imm10Min = -512, Imm10Max = 511, JumpMin = -2048, JumpMax = 2047;
// A10 wide accesses: $u128 needs a 16-byte aligned address, $u256 a 32-byte aligned one
constexpr unsigned U128Bytes = 16, U256Bytes = 32;
// ceil(a / b) for the bundle model: bundles needed by N instructions / M memory operations
constexpr unsigned ceilDiv(unsigned A, unsigned B) { return (A + B - 1) / B; }
} // namespace APARAFacts
} // namespace llvm

#endif
