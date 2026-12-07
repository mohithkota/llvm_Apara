//===-- APARARegisterInfo.td - r0..r31, 64-bit (isa.txt l.1-6) -*- tablegen -*-===//
class APARAReg<bits<5> num, string n> : Register<n> {
  let HWEncoding{4-0} = num;
  let Namespace = "APARA";
}
let isConstant = true in
def R0 : APARAReg<0, "$r0">, DwarfRegNum<[0]>;          // reads 0 (isa.txt l.6): lets LLVM rematerialise `+ rd $r0 imm`
foreach i = 1-31 in
  def R#i : APARAReg<i, "$r"#i>, DwarfRegNum<[i]>;

// One 64-bit register file. Allocation order = codegen.py POOL_REGS; r0 (zero),
// r26 (FP), r27 (SP), r28 (GBASE) are reserved (APARARegisterInfo::getReservedRegs).
def GPR : RegisterClass<"APARA", [i64], 64,
  (add (sequence "R%u", 1, 25), R29, R30, R31, R0, R26, R27, R28)>;

// Packed vectors in the SAME 64-bit registers ($vi8 8x, $vi16 4x, $vi32 2x; isa.txt l.38-45). A separate class
// so the scalar patterns keep their single type; copies between the two are free (same registers).
def VPR : RegisterClass<"APARA", [v8i8, v4i16, v2i32], 64,
  (add (sequence "R%u", 1, 25), R29, R30, R31, R0, R26, R27, R28)>;

// $ld / $st ($u256) move rd..rd+3 (APARA_ISA_VERIFIED.md: "$u256 fills rd..rd+3"; measured 2026-11-17 in
// handwrite/u256_probe: rd = the lowest-address word, and rd need NOT be a multiple of 4). Quads of 4 consecutive
// POOL registers: r1-r4 .. r22-r25 (r26 FP, r27 SP, r28 GBASE never inside one). sub0 = rd = lowest address.
let Namespace = "APARA" in {
def sub0 : SubRegIndex<64>;
def sub1 : SubRegIndex<64, 64>;
def sub2 : SubRegIndex<64, 128>;
def sub3 : SubRegIndex<64, 192>;
}
def QRegs : RegisterTuples<[sub0, sub1, sub2, sub3],
                           [(sequence "R%u", 1, 22), (sequence "R%u", 2, 23),
                            (sequence "R%u", 3, 24), (sequence "R%u", 4, 25)]>;
// spill alignment 64 bits (4 word slots; the stack is 8-byte aligned, a quad spill is 4 x $st ($i64))
def QPR : RegisterClass<"APARA", [v4i64], 64, (add QRegs)> {
  let Size = 256;
}

// $ld / $st ($u128) move rd..rd+1 (measured 2026-11-17, handwrite/u256_probe p128: rd = lowest-address word, rd may be
// odd; the simulator does check 16-byte alignment). Pairs of 2 consecutive pool registers r1-r2 .. r24-r25.
def DRegs : RegisterTuples<[sub0, sub1], [(sequence "R%u", 1, 24), (sequence "R%u", 2, 25)]>;
def DPR : RegisterClass<"APARA", [v2i64], 64, (add DRegs)> {
  let Size = 128;
}
