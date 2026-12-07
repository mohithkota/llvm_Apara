//===-- APARA.h - APARA target top-level declarations ----------*- C++ -*-===//
#ifndef LLVM_LIB_TARGET_APARA_APARA_H
#define LLVM_LIB_TARGET_APARA_APARA_H
#include "MCTargetDesc/APARAMCTargetDesc.h"
#include "llvm/CodeGen/ISDOpcodes.h"
#include "llvm/Support/CodeGen.h"
#include "llvm/Support/CommandLine.h"

namespace llvm {
class Function;
class Module;
class Twine;
class APARATargetMachine;
class FunctionPass;
class PassRegistry;
FunctionPass *createAPARAISelDag(APARATargetMachine &TM, CodeGenOptLevel OL);
FunctionPass *createAPARALoadStoreMerge();     // 4 aligned word accesses -> $u256 (pre-RA)
FunctionPass *createAPARAPacketizer();
FunctionPass *createAPARACountdownLoops();
FunctionPass *createAPARAWidenNSW();
FunctionPass *createAPARAAliasVersion();
FunctionPass *createAPARAOptTypedTest();
FunctionPass *createAPARALoopCost(bool PreEmit = false);   // analysis only (APARALoopCost.cpp)
FunctionPass *createAPARARebase();                       // L1 (APARARebase.cpp)
extern cl::opt<bool> APARARebaseOpt;
extern cl::opt<bool> APARAIfCvtStores;
extern cl::opt<bool> APARABorderVersion;
extern cl::opt<bool> APARAAccumPlan;
extern cl::opt<bool> APARAWholeProgram;
extern cl::opt<bool> APARANarrowMul;
extern cl::opt<bool> APARASafeLoadIfCvt;
extern cl::opt<bool> APARAPadCopy;
extern cl::opt<bool> APARALoopReverse;
extern cl::opt<bool> APARAJamPlan;
extern cl::opt<bool> APARATypedTest;
FunctionPass *createAPARAWordGather();   // HIL 3b (opt-in -apara-word-gather)
FunctionPass *createAPARAMisalignedVLoad();   // 2026-12-06 (-apara-misaligned-vload)
FunctionPass *createAPARANonNegCmp(bool NonNeg = true, bool Range = false);
FunctionPass *createAPARADecBranch();             // Q6: copy + decrement + branch -> `? r != --1` (post-RA)
// A program the APARA target cannot compile (a refusal, md/APARA_REJECTIONS.md): an ordinary error diagnostic
// (clang prints `error: APARA: ...`, no crash report or stack dump), compilation runs on with a placeholder and fails
// at the end, so no image is written. Compiler faults keep report_fatal_error.
void aparaRefuse(const Function &F, const Twine &Msg);
void aparaRefuse(const Module &M, const Twine &Msg);   // module-level: attached to main (else the first body)       // Q6: HardwareLoops counters in the TC - 1 form of `? r != --1`
FunctionPass *createAPARARename();            // Q2: post-RA renaming against register reuse         // B1: bundles in LLVM (bundler.py rules), -apara-packetize
FunctionPass *createAPARAIncHoist();
class MachineSchedContext;
class ScheduleDAGInstrs;
ScheduleDAGInstrs *createAPARAPostScheduler(MachineSchedContext *C);   // B1: APARAPostSched.cpp
extern cl::opt<bool> APARAPacketize;
extern cl::opt<bool> APARAEarlyIfCvt;          // Q5: EarlyIfConversion with $cmov
extern cl::opt<bool> APARAInterleaveRed;       // L3
extern cl::opt<bool> APARAReassoc;             // L2: MachineCombiner reassociation
extern cl::opt<bool> APARAFarFree;             // fix 1: greedy RA prefers the longest-idle free register
extern cl::opt<bool> APARASWP;                 // B10: LLVM MachinePipeliner
extern cl::opt<bool> APARADivCheap;
extern cl::opt<bool> APARATeachT2;       // teach T2: branch vs select from APARAFacts (fix by integrator: declaration was missing in T2.diff)
extern cl::opt<bool> APARATeachT3;           // teach T3: per-site native divide (APARAISelLowering.cpp)
extern cl::opt<bool> APARAALUNand, APARAALUImm;   // P2 opt-in selections            // what-if: isIntDivCheap (hardware `/`, 1 per bundle)           // APARAPacketizer.cpp
extern cl::opt<bool> APARAPostSched;           // APARATargetMachine.cpp: LLVM's post-RA machine scheduler
void initializeAPARADAGToDAGISelPass(PassRegistry &);

namespace APARAISD {
enum NodeType : unsigned {
  FIRST_NUMBER = ISD::BUILTIN_OP_END,
  BRCC,       // chain, t, cc, dest:  `? ($i64) t <cc> $goto dest` (t compared with 0)
  SELECT_CC,  // t, cc, tv, fv
  GADDR,      // global address -> `$set rd 0 <byte address>`
  CALL,
  RET,
  DOT_VI8, DOT_VU8, DOT_VI16, DOT_VU16,             // $dot rd (type) a b        (__apara_dot_*)
  DOTACC_VI8, DOTACC_VU8, DOTACC_VI16, DOTACC_VU16, // $dot $accumulate rd ... (__apara_dot_acc_*)
  VREP_ADD, VREP_SUB, VREP_MUL,                      // Q3: $v op rd (t) v x $replicate (x's low lane in every lane)
  VCASTW_S8, VCASTW_U8, VCASTW_S16, VCASTW_U16,       // vector $cast widening: v -> (first half, second half)
  VCASTW_XI,                                          // 2026-12-06: any widening vcast macro: (XI opcode, v) -> (half, half)
  VCASTN_16, VCASTN_32                               // vector $cast narrowing: (first half, second half) -> v
};
} // namespace APARAISD

// Branch predicates of isa.txt l.536-551 (register compared with zero).
namespace APARACC {
enum CondCode : unsigned { EQ = 0, NE = 1, LT = 2, GT = 3, LE = 4, GE = 5 };
// Bits 4-5 of a branch condition operand: the TEST TYPE of `? (type) rs cc` (2026-11-21, typed branch tests):
// 0 = ($i64), 1 = ($i32), 2 = ($i16), 3 = ($i8). The simulator tests Sign_Extend_64(Nbits-1, rs) for signed types
// (McodeExecute.cpp ___execute_branch_operation___); unsigned types are never used (they test the raw register).
inline unsigned cond(unsigned C) { return C & 15; }
inline unsigned width(unsigned C) { return (C >> 4) & 3; }
inline unsigned withWidth(unsigned C, unsigned W) { return (C & 15) | (W << 4); }
inline const char *typeName(unsigned C) {
  static const char *T[] = {"$i64", "$i32", "$i16", "$i8"};
  return T[width(C)];
}
inline const char *name(unsigned C) {
  static const char *N[] = {"==", "!=", "<", ">", "<=", ">="};
  return cond(C) < 6 ? N[cond(C)] : "??";
}
inline unsigned reverse(unsigned C) {
  static const unsigned R[] = {NE, EQ, GE, LE, GT, LT};
  return R[cond(C)] | (C & ~15u);                // the test type stays
}
} // namespace APARACC
} // namespace llvm
#endif
