//===- IntrinsicsAPARA.td - APARA-C intrinsics: one per instruction x type -*- tablegen -*-===//
// APARA-C macro layer (branch apara-c-macros-20261205, owner 2026-12-05): EVERY (instruction, data type) pair the APARA
// hardware executes correctly (~/engine_isp/docs/APARA_ISA_VERIFIED.md section 10, only 'Y' cells) is one intrinsic
// int_apara_<op>_<type>, reachable from C as __builtin_apara_<op>_<type> (ClangBuiltin). Register values are the raw
// 64-bit register (i64); the type tag gives the meaning (lanes, float bits). Pairs / quads (u128, u256, widening casts,
// multi-register $pack) are v2i64 / v4i64. Checklist of all pairs + excluded forms: llvm/utils/apara-macros/isa/.
//===----------------------------------------------------------------------------------------------------------------===//

defvar APARA_SI = ["i8", "i16", "i32", "i64"];
defvar APARA_SU = ["u8", "u16", "u32", "u64"];
defvar APARA_S4 = ["i4", "u4"];
defvar APARA_SF = ["f4", "f8", "f16", "f32", "f64"];
defvar APARA_VI = ["vi4", "vi8", "vi16", "vi32"];
defvar APARA_VU = ["vu4", "vu8", "vu16", "vu32"];
defvar APARA_VF = ["vf4", "vf8", "vf16", "vf32"];

let TargetPrefix = "apara" in {
class APARA_R1<string n>  : ClangBuiltin<"__builtin_apara_" # n>,
                            DefaultAttrsIntrinsic<[llvm_i64_ty], [llvm_i64_ty], [IntrNoMem]>;
class APARA_R2<string n>  : ClangBuiltin<"__builtin_apara_" # n>,
                            DefaultAttrsIntrinsic<[llvm_i64_ty], [llvm_i64_ty, llvm_i64_ty], [IntrNoMem]>;
class APARA_R3<string n>  : ClangBuiltin<"__builtin_apara_" # n>,
                            DefaultAttrsIntrinsic<[llvm_i64_ty], [llvm_i64_ty, llvm_i64_ty, llvm_i64_ty], [IntrNoMem]>;

// ---- scalar ALU: + - * / | & ^ ~| ~& ~^ << >> on every integer scalar; + - * on every float; / on f32 f64
foreach op = ["add", "sub", "mul", "div", "or", "and", "xor", "nor", "nand", "xnor", "shl", "shr"] in
  foreach t = !listconcat(APARA_SI, APARA_SU, APARA_S4) in
    def int_apara_ # op # _ # t : APARA_R2<op # "_" # t>;
foreach op = ["add", "sub", "mul"] in
  foreach t = APARA_SF in
    def int_apara_ # op # _ # t : APARA_R2<op # "_" # t>;
foreach t = ["f32", "f64"] in {
  def int_apara_div_ # t : APARA_R2<"div_" # t>;
  def int_apara_fsqrt_ # t : APARA_R1<"fsqrt_" # t>;
}
// + with a 10-bit immediate [-512, 511]
foreach t = !listconcat(APARA_SI, APARA_SU, APARA_S4) in
  def int_apara_addi_ # t : ClangBuiltin<"__builtin_apara_addi_" # t>,
      DefaultAttrsIntrinsic<[llvm_i64_ty], [llvm_i64_ty, llvm_i64_ty], [IntrNoMem, ImmArg<ArgIndex<1>>]>;

// ---- $v + - * (and $replicate) on vi8..vi32, vu8..vu32, vf4..vf32
foreach op = ["vadd", "vsub", "vmul"] in
  foreach t = !listconcat(!tail(APARA_VI), !tail(APARA_VU), APARA_VF) in {
    def int_apara_ # op # _ # t : APARA_R2<op # "_" # t>;
    def int_apara_ # op # _rep_ # t : APARA_R2<op # "_rep_" # t>;
  }

// ---- $vreduce + $max $min on every vector type; * on 32-bit lanes
foreach t = !listconcat(APARA_VI, APARA_VU, APARA_VF) in {
  def int_apara_vreduce_add_ # t : APARA_R1<"vreduce_add_" # t>;
  def int_apara_vreduce_max_ # t : APARA_R1<"vreduce_max_" # t>;
  def int_apara_vreduce_min_ # t : APARA_R1<"vreduce_min_" # t>;
}
foreach t = ["vi32", "vu32", "vf32"] in
  def int_apara_vreduce_mul_ # t : APARA_R1<"vreduce_mul_" # t>;

// ---- $dot on every vector type; $dot $accumulate on integer vectors (float: accumulator ignored by the hardware)
foreach t = !listconcat(APARA_VI, APARA_VU, APARA_VF) in
  def int_apara_dot_ # t : APARA_R2<"dot_" # t>;
foreach t = !listconcat(APARA_VI, APARA_VU) in
  def int_apara_dot_acc_ # t : APARA_R3<"dot_acc_" # t>;     // (acc, a, b)

// ---- $abs on every vector type, u4..u32, every float
foreach t = !listconcat(APARA_VI, APARA_VU, APARA_VF, ["u4", "u8", "u16", "u32"], APARA_SF) in
  def int_apara_abs_ # t : APARA_R1<"abs_" # t>;

// ---- scalar $cast <dest> from <src> (int -> int keeps the SOURCE extension; ISA 10.3)
foreach s = !listconcat(APARA_SI, APARA_SU, APARA_S4, APARA_SF) in
  foreach d = !listconcat(APARA_SI, APARA_SU, APARA_SF) in
    def int_apara_cast_ # d # _from_ # s : APARA_R1<"cast_" # d # "_from_" # s>;

// ---- vector $cast: same lane width, or one width step (widening -> pair, narrowing <- pair); ISA 10.4
// (generated per family pair in the instruction file; the intrinsic shapes are fixed here by width step)
class APARA_VCW<string n> : ClangBuiltin<"__builtin_apara_" # n>,      // widen: 1 register -> pair
                            DefaultAttrsIntrinsic<[llvm_v2i64_ty], [llvm_i64_ty], [IntrNoMem]>;
class APARA_VCN<string n> : ClangBuiltin<"__builtin_apara_" # n>,      // narrow: 2 registers -> 1
                            DefaultAttrsIntrinsic<[llvm_i64_ty], [llvm_i64_ty, llvm_i64_ty], [IntrNoMem]>;
defvar APARA_W = [["4", "8"], ["8", "16"], ["16", "32"]];
foreach fs = ["vi", "vu", "vf"] in
  foreach fd = ["vi", "vu", "vf"] in {
    foreach w = ["4", "8", "16", "32"] in
      def int_apara_vcast_ # fd # w # _from_ # fs # w : APARA_R1<"vcast_" # fd # w # "_from_" # fs # w>;
    foreach p = APARA_W in {
      def int_apara_vcast_ # fd # p[1] # _from_ # fs # p[0] : APARA_VCW<"vcast_" # fd # p[1] # "_from_" # fs # p[0]>;
      def int_apara_vcast_ # fd # p[0] # _from_ # fs # p[1] : APARA_VCN<"vcast_" # fd # p[0] # "_from_" # fs # p[1]>;
    }
  }

// 2026-12-06: ld / st / u128 / u256 carry SDNPMemOperand, so instruction selection keeps the memory operand that
// APARATargetLowering::getTgtMemIntrinsic gives them (before: none -> every macro load / store ordered against all
// others in the bundler). ldpi stays without (no exact offset).
// ---- memory: $ld / $st of 8..64-bit ints and f8..f64 ([base + imm]), post-increment form, u128 pair, u256 quad
foreach t = !listconcat(APARA_SI, APARA_SU, ["f8", "f16", "f32", "f64"]) in {
  def int_apara_ld_ # t : ClangBuiltin<"__builtin_apara_ld_" # t>,
      DefaultAttrsIntrinsic<[llvm_i64_ty], [llvm_ptr_ty], [IntrReadMem, IntrArgMemOnly], "", [SDNPMemOperand]>;
  def int_apara_st_ # t : ClangBuiltin<"__builtin_apara_st_" # t>,
      DefaultAttrsIntrinsic<[], [llvm_ptr_ty, llvm_i64_ty], [IntrWriteMem, IntrArgMemOnly], "", [SDNPMemOperand]>;
  // (value, new index) = ld [base + index ++n]: index advances by n elements (n in [-16, 15], not 0)
  // no ClangBuiltin: the index is passed by pointer, CGBuiltin EmitAPARABuiltinExpr lowers it
  def int_apara_ldpi_ # t :
      DefaultAttrsIntrinsic<[llvm_i64_ty, llvm_i64_ty], [llvm_ptr_ty, llvm_i64_ty, llvm_i64_ty],
                            [IntrReadMem, IntrArgMemOnly, ImmArg<ArgIndex<2>>]>;
}
def int_apara_ld_u128 : ClangBuiltin<"__builtin_apara_ld_u128">,
    DefaultAttrsIntrinsic<[llvm_v2i64_ty], [llvm_ptr_ty], [IntrReadMem, IntrArgMemOnly], "", [SDNPMemOperand]>;
def int_apara_st_u128 : ClangBuiltin<"__builtin_apara_st_u128">,
    DefaultAttrsIntrinsic<[], [llvm_ptr_ty, llvm_v2i64_ty], [IntrWriteMem, IntrArgMemOnly], "", [SDNPMemOperand]>;
def int_apara_ld_u256 : ClangBuiltin<"__builtin_apara_ld_u256">,
    DefaultAttrsIntrinsic<[llvm_v4i64_ty], [llvm_ptr_ty], [IntrReadMem, IntrArgMemOnly], "", [SDNPMemOperand]>;
def int_apara_st_u256 : ClangBuiltin<"__builtin_apara_st_u256">,
    DefaultAttrsIntrinsic<[], [llvm_ptr_ty, llvm_v4i64_ty], [IntrWriteMem, IntrArgMemOnly], "", [SDNPMemOperand]>;

// ---- untyped: $set (one 16-bit field of a register), $slice, $pack
def int_apara_set : ClangBuiltin<"__builtin_apara_set">,                // (byte index 0..7, imm16): rd = imm16 << 8*idx
    DefaultAttrsIntrinsic<[llvm_i64_ty], [llvm_i64_ty, llvm_i64_ty],      // (the WHOLE register is written, ISA 1 #3)
                          [IntrNoMem, ImmArg<ArgIndex<0>>, ImmArg<ArgIndex<1>>]>;
def int_apara_slice : ClangBuiltin<"__builtin_apara_slice">,            // (x, hi, lo)
    DefaultAttrsIntrinsic<[llvm_i64_ty], [llvm_i64_ty, llvm_i64_ty, llvm_i64_ty],
                          [IntrNoMem, ImmArg<ArgIndex<1>>, ImmArg<ArgIndex<2>>]>;
def int_apara_pack_64_32 : APARA_R2<"pack_64_32">;                      // 2 registers -> 1 (first = high half)
def int_apara_pack_64_16 : ClangBuiltin<"__builtin_apara_pack_64_16">,  // 4 registers -> 1
    DefaultAttrsIntrinsic<[llvm_i64_ty], [llvm_v4i64_ty], [IntrNoMem]>;
def int_apara_pack_128_32 : ClangBuiltin<"__builtin_apara_pack_128_32">, // 4 registers -> 2
    DefaultAttrsIntrinsic<[llvm_v2i64_ty], [llvm_v4i64_ty], [IntrNoMem]>;

// ---- $cmov: rd = (test cond 0) ? x : old   (scalar test types; u64 test excluded: W)
foreach c = ["eq", "gt", "lt", "ge", "le", "ne"] in
  foreach t = !listconcat(APARA_SI, ["u8", "u16", "u32"], APARA_S4, APARA_SF) in
    def int_apara_cmov_ # c # _ # t : APARA_R3<"cmov_" # c # "_" # t>;   // (test, x, old)
} // TargetPrefix = "apara"
