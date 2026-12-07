//===- APARAMacroInstrs.td - one instruction per APARA-C intrinsic (instruction x type) -*- tablegen -*-===//
// APARA-C macro layer (branch apara-c-macros-20261205): every int_apara_<op>_<type> (llvm/IR/IntrinsicsAPARA.td) is
// selected to exactly its APARA instruction with its type tag. Text form = Tmpl, filled by APARAAsmPrinter::text:
//   {N} register operand N (a pair / quad prints as its first register, sub0 = most significant / lowest address)
//   {iN} immediate operand N   {mN} [reg N + imm N+1]   {pN} [reg N + reg N+1 ++imm N+2] (-- for a negative step)
//===----------------------------------------------------------------------------------------------------------------===//
include "llvm/TableGen/SearchableTable.td"

class APARAMI<dag outs, dag ins, string tmpl, list<dag> pat> : APARAInst<outs, ins, "", pat> {
  Instruction Opcode = !cast<Instruction>(NAME);
  string Tmpl = tmpl;
}
def APARAMacroTable : GenericTable {
  let FilterClass = "APARAMI";
  let CppTypeName = "APARAMacro";
  let Fields = ["Opcode", "Tmpl"];
  let PrimaryKey = ["Opcode"];
  let PrimaryKeyName = "getAPARAMacro";
}

def timm10  : TImmLeaf<i64, [{ return isInt<10>(Imm); }]>;                      // ALU immediate [-512, 511]
def timmpi  : TImmLeaf<i64, [{ return Imm != 0 && Imm >= -16 && Imm <= 15; }]>;  // post-increment step
def timmidx : TImmLeaf<i64, [{ return Imm >= 0 && Imm <= 7; }]>;                 // $set byte index
def timm16  : TImmLeaf<i64, [{ return Imm >= -32768 && Imm <= 65535; }]>;       // $set field
def timm6   : TImmLeaf<i64, [{ return Imm >= 0 && Imm <= 63; }]>;                // $slice bit

defvar M_SI = ["i8", "i16", "i32", "i64"];
defvar M_SU = ["u8", "u16", "u32", "u64"];
defvar M_S4 = ["i4", "u4"];
defvar M_SF = ["f4", "f8", "f16", "f32", "f64"];
defvar M_VI = ["vi4", "vi8", "vi16", "vi32"];
defvar M_VU = ["vu4", "vu8", "vu16", "vu32"];
defvar M_VF = ["vf4", "vf8", "vf16", "vf32"];
defvar M_INT = !listconcat(M_SI, M_SU, M_S4);

class R1<string t, string tmpl, Intrinsic I>
  : APARAMI<(outs GPR:$rd), (ins GPR:$rs1), tmpl, [(set GPR:$rd, (I GPR:$rs1))]>;
class R2<string tmpl, Intrinsic I>
  : APARAMI<(outs GPR:$rd), (ins GPR:$rs1, GPR:$rs2), tmpl, [(set GPR:$rd, (I GPR:$rs1, GPR:$rs2))]>;

// ---- scalar ALU
defvar M_ALU = [["add", "+"], ["sub", "-"], ["mul", "*"], ["div", "/"], ["or", "|"], ["and", "&"], ["xor", "^"],
                ["nor", "~|"], ["nand", "~&"], ["xnor", "~^"], ["shl", "<<"], ["shr", ">>"]];
foreach a = M_ALU in
  foreach t = M_INT in
    let Itinerary = !if(!eq(a[0], "div"), IIC_DIV, IIC_ALU) in
    def XI_ # a[0] # _ # t : R2<a[1] # " {0} ($" # t # ") {1} {2}", !cast<Intrinsic>("int_apara_" # a[0] # "_" # t)>;
foreach a = [["add", "+"], ["sub", "-"], ["mul", "*"]] in
  foreach t = M_SF in
    def XI_ # a[0] # _ # t : R2<a[1] # " {0} ($" # t # ") {1} {2}", !cast<Intrinsic>("int_apara_" # a[0] # "_" # t)>;
foreach t = ["f32", "f64"] in {
  let Itinerary = IIC_DIV in {
  def XI_div_ # t : R2<"/ {0} ($" # t # ") {1} {2}", !cast<Intrinsic>("int_apara_div_" # t)>;
  def XI_fsqrt_ # t : R1<t, "$fsqrt {0} ($" # t # ") {1}", !cast<Intrinsic>("int_apara_fsqrt_" # t)>;
  }
}
foreach t = M_INT in
  def XI_addi_ # t : APARAMI<(outs GPR:$rd), (ins GPR:$rs1, i64imm:$imm), "+ {0} ($" # t # ") {1} {i2}",
                             [(set GPR:$rd, (!cast<Intrinsic>("int_apara_addi_" # t) GPR:$rs1, timm10:$imm))]>;

// ---- $v + - * [$replicate]
foreach a = [["vadd", "+"], ["vsub", "-"], ["vmul", "*"]] in
  foreach t = !listconcat(!tail(M_VI), !tail(M_VU), M_VF) in {
    def XI_ # a[0] # _ # t : R2<"$v " # a[1] # " {0} ($" # t # ") {1} {2}",
                                !cast<Intrinsic>("int_apara_" # a[0] # "_" # t)>;
    def XI_ # a[0] # _rep_ # t : R2<"$v " # a[1] # " {0} ($" # t # ") {1} {2} $replicate",
                                    !cast<Intrinsic>("int_apara_" # a[0] # "_rep_" # t)>;
  }

// ---- $vreduce
foreach t = !listconcat(M_VI, M_VU, M_VF) in {
  def XI_vreduce_add_ # t : R1<t, "$vreduce + {0} ($" # t # ") {1}", !cast<Intrinsic>("int_apara_vreduce_add_" # t)>;
  def XI_vreduce_max_ # t : R1<t, "$vreduce $max {0} ($" # t # ") {1}", !cast<Intrinsic>("int_apara_vreduce_max_" # t)>;
  def XI_vreduce_min_ # t : R1<t, "$vreduce $min {0} ($" # t # ") {1}", !cast<Intrinsic>("int_apara_vreduce_min_" # t)>;
}
foreach t = ["vi32", "vu32", "vf32"] in
  def XI_vreduce_mul_ # t : R1<t, "$vreduce * {0} ($" # t # ") {1}", !cast<Intrinsic>("int_apara_vreduce_mul_" # t)>;

// ---- $dot [$accumulate]
foreach t = !listconcat(M_VI, M_VU, M_VF) in
  def XI_dot_ # t : R2<"$dot {0} ($" # t # ") {1} {2}", !cast<Intrinsic>("int_apara_dot_" # t)>;
foreach t = !listconcat(M_VI, M_VU) in
  let Constraints = "$rd = $acc" in
  def XI_dot_acc_ # t : APARAMI<(outs GPR:$rd), (ins GPR:$acc, GPR:$rs1, GPR:$rs2),
                                "$dot $accumulate {0} ($" # t # ") {2} {3}",
                                [(set GPR:$rd, (!cast<Intrinsic>("int_apara_dot_acc_" # t) GPR:$acc, GPR:$rs1, GPR:$rs2))]>;

// ---- $abs
foreach t = !listconcat(M_VI, M_VU, M_VF, ["u4", "u8", "u16", "u32"], M_SF) in
  def XI_abs_ # t : R1<t, "$abs {0} ($" # t # ") {1}", !cast<Intrinsic>("int_apara_abs_" # t)>;

// ---- scalar $cast
foreach s = !listconcat(M_INT, M_SF) in
  foreach d = !listconcat(M_SI, M_SU, M_SF) in
    def XI_cast_ # d # _from_ # s : R1<d, "$cast ($" # d # ") {0} ($" # s # ") {1}",
                                       !cast<Intrinsic>("int_apara_cast_" # d # "_from_" # s)>;

// ---- vector $cast: same width (1 -> 1), widening (1 -> pair), narrowing (pair -> 1)
foreach fs = ["vi", "vu", "vf"] in
  foreach fd = ["vi", "vu", "vf"] in {
    foreach w = ["4", "8", "16", "32"] in
      def XI_vcast_ # fd # w # _from_ # fs # w : R1<fd # w, "$cast ($" # fd # w # ") {0} ($" # fs # w # ") {1}",
                                                    !cast<Intrinsic>("int_apara_vcast_" # fd # w # "_from_" # fs # w)>;
    foreach p = [["4", "8"], ["8", "16"], ["16", "32"]] in {
      def XI_vcast_ # fd # p[1] # _from_ # fs # p[0]
        : APARAMI<(outs DPR:$rd), (ins GPR:$rs1), "$cast ($" # fd # p[1] # ") {0} ($" # fs # p[0] # ") {1}",
                  [(set DPR:$rd, (!cast<Intrinsic>("int_apara_vcast_" # fd # p[1] # "_from_" # fs # p[0]) GPR:$rs1))]>;
      def XI_vcast_ # fd # p[0] # _from_ # fs # p[1]
        : APARAMI<(outs GPR:$rd), (ins DPR:$rs1), "$cast ($" # fd # p[0] # ") {0} ($" # fs # p[1] # ") {1}", []>;
      def : Pat<(!cast<Intrinsic>("int_apara_vcast_" # fd # p[0] # "_from_" # fs # p[1]) GPR:$a, GPR:$b),
                (!cast<Instruction>("XI_vcast_" # fd # p[0] # "_from_" # fs # p[1])
                   (REG_SEQUENCE DPR, GPR:$a, sub0, GPR:$b, sub1))>;
    }
  }

// ---- memory
foreach t = !listconcat(M_SI, M_SU, ["f8", "f16", "f32", "f64"]) in {
  let mayLoad = 1, Itinerary = IIC_MEM in
  def XI_ld_ # t : APARAMI<(outs GPR:$rd), (ins MEMri:$addr), "$ld ($" # t # ") {0} {m1}",
                           [(set GPR:$rd, (!cast<Intrinsic>("int_apara_ld_" # t) ADDRri:$addr))]>;
  let mayStore = 1, Itinerary = IIC_MEM in
  def XI_st_ # t : APARAMI<(outs), (ins MEMri:$addr, GPR:$rv), "$st ($" # t # ") {m0} {2}",
                           [(!cast<Intrinsic>("int_apara_st_" # t) ADDRri:$addr, GPR:$rv)]>;
  // [reg + reg] forms (isa.txt l.351): an address that is a sum of two registers (e.g. &g[i] = global + i*size)
  let mayLoad = 1, Itinerary = IIC_MEM in
  def XI_ldr_ # t : APARAMI<(outs GPR:$rd), (ins MEMrr:$addr), "$ld ($" # t # ") {0} {M1}",
                            [(set GPR:$rd, (!cast<Intrinsic>("int_apara_ld_" # t) ADDRrr:$addr))]>;
  let mayStore = 1, Itinerary = IIC_MEM in
  def XI_str_ # t : APARAMI<(outs), (ins MEMrr:$addr, GPR:$rv), "$st ($" # t # ") {M0} {2}",
                            [(!cast<Intrinsic>("int_apara_st_" # t) ADDRrr:$addr, GPR:$rv)]>;
  let mayLoad = 1, Itinerary = IIC_MEM, Constraints = "$ix = $ixin" in
  def XI_ldpi_ # t : APARAMI<(outs GPR:$rd, GPR:$ix), (ins GPR:$base, GPR:$ixin, i64imm:$n),
                             "$ld ($" # t # ") {0} {p2}",
                             [(set GPR:$rd, GPR:$ix, (!cast<Intrinsic>("int_apara_ldpi_" # t) GPR:$base, GPR:$ixin, timmpi:$n))]>;
}
def : Pat<(int_apara_ld_u128 ADDRri:$a), (LD128 ADDRri:$a)>;
def : Pat<(int_apara_st_u128 ADDRri:$a, (v2i64 DPR:$v)), (ST128 DPR:$v, ADDRri:$a)>;
def : Pat<(int_apara_ld_u256 ADDRri:$a), (LD256 ADDRri:$a)>;
def : Pat<(int_apara_st_u256 ADDRri:$a, (v4i64 QPR:$v)), (ST256 QPR:$v, ADDRri:$a)>;
// 2026-12-06 (blind test, defect D): an address computed in a register ([reg + reg] has no 256-bit form) -> [reg + 0]
def : Pat<(int_apara_ld_u256 GPR:$p), (LD256 GPR:$p, 0)>;
def : Pat<(int_apara_st_u256 GPR:$p, (v4i64 QPR:$v)), (ST256 QPR:$v, GPR:$p, 0)>;

// ---- untyped
def XI_set : APARAMI<(outs GPR:$rd), (ins i64imm:$idx, i64imm:$imm), "$set {0} {i1} {i2}",
                     [(set GPR:$rd, (int_apara_set timmidx:$idx, timm16:$imm))]>;
def : Pat<(int_apara_slice GPR:$x, timm6:$hi, timm6:$lo), (SLICEri GPR:$x, timm6:$hi, timm6:$lo)>;
def XI_pack_64_32 : APARAMI<(outs GPR:$rd), (ins DPR:$rs1), "$pack 64 {0} 32 {1}", []>;
def : Pat<(int_apara_pack_64_32 GPR:$a, GPR:$b), (XI_pack_64_32 (REG_SEQUENCE DPR, GPR:$a, sub0, GPR:$b, sub1))>;
def XI_pack_64_16 : APARAMI<(outs GPR:$rd), (ins QPR:$rs1), "$pack 64 {0} 16 {1}",
                            [(set GPR:$rd, (int_apara_pack_64_16 (v4i64 QPR:$rs1)))]>;
def XI_pack_128_32 : APARAMI<(outs DPR:$rd), (ins QPR:$rs1), "$pack 128 {0} 32 {1}",
                             [(set DPR:$rd, (int_apara_pack_128_32 (v4i64 QPR:$rs1)))]>;

// ---- $cmov: rd = (test cond 0) ? x : old. The hardware writes the test register back sign-extended to the test
// type (ISA 1 #14), so the test is an in/out operand ($tout tied to $t): its old value is not reused afterwards.
foreach c = [["eq", "=="], ["gt", ">"], ["lt", "<"], ["ge", ">="], ["le", "<="], ["ne", "!="]] in
  foreach t = !listconcat(M_SI, ["u8", "u16", "u32"], M_S4, M_SF) in
    let Constraints = "$rd = $old, $tout = $t" in
    def XI_cmov_ # c[0] # _ # t : APARAMI<(outs GPR:$rd, GPR:$tout), (ins GPR:$t, GPR:$x, GPR:$old),
                                          "$cmov ? ($" # t # ") {2} " # c[1] # " {0} {3}", []>;
foreach c = ["eq", "gt", "lt", "ge", "le", "ne"] in
  foreach t = !listconcat(M_SI, ["u8", "u16", "u32"], M_S4, M_SF) in
    def : Pat<(!cast<Intrinsic>("int_apara_cmov_" # c # "_" # t) GPR:$t, GPR:$x, GPR:$old),
              (!cast<Instruction>("XI_cmov_" # c # "_" # t) GPR:$t, GPR:$x, GPR:$old)>;
