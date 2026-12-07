//===-- APARACallingConv.td - codegen.py convention ---------*- tablegen -*-===//
// Return in r1, arguments in r2-r5 (frame_plan.REG_ARGS = 4), the rest on the
// stack at FP + 8 upward (frame_plan.INCOMING_ARG_BASE); every pool register is
// caller-saved; r26 (FP) is saved by the callee's prologue.
def CC_APARA : CallingConv<[
  CCIfType<[i1, i8, i16, i32], CCPromoteToType<i64>>,
  CCIfType<[i64], CCAssignToReg<[R2, R3, R4, R5]>>,
  CCIfType<[i64], CCAssignToStack<8, 8>>,
  // 2026-12-06: a 256-bit value (ap_u256, legal v4i64 quad) by value goes on the stack, 32 bytes at an 8-byte slot
  // (lowerWideLoad / lowerWideStore split stack quads into words). <2 x i64> (ap_u128) is illegal and arrives here
  // already split into two i64 parts (registers / stack slots above).
  CCIfType<[v4i64], CCAssignToStack<32, 8>>
]>;
// Variadic calls: the variadic (non-fixed) arguments always go on the stack, one 8-byte slot each, after the fixed
// stack arguments, so the callee finds them contiguous at FP + 8 + (fixed stack bytes): __va_start() / va_start.
// APARAISelLowering::LowerCall picks this function for every non-fixed argument (TableGen has no IsFixed test).
def CC_APARA_VarArgSlot : CallingConv<[
  CCIfType<[i1, i8, i16, i32], CCPromoteToType<i64>>,
  CCIfType<[i64], CCAssignToStack<8, 8>>
]>;
def RetCC_APARA : CallingConv<[
  CCIfType<[i1, i8, i16, i32], CCPromoteToType<i64>>,
  // 2026-12-06: a returned ap_u128 arrives split into two i64 parts -> r1, r2 (a plain scalar return still uses r1 only);
  // anything larger (ap_u256) does not fit: CanLowerReturn fails and LLVM returns it through memory (hidden pointer)
  CCIfType<[i64], CCAssignToReg<[R1, R2]>>
]>;
def CSR_APARA : CalleeSavedRegs<(add)>;
// Experiment 2026-11-21 (-apara-csr=4 / 8): callee-saved registers, so values live across a call stay in registers
// instead of being reloaded (and constants rebuilt) at every call (packing experiment E1: pr45034)
def CSR_APARA4 : CalleeSavedRegs<(add R22, R23, R24, R25)>;
def CSR_APARA8 : CalleeSavedRegs<(add R18, R19, R20, R21, R22, R23, R24, R25)>;
