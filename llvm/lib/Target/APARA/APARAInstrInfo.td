//===-- APARAInstrInfo.td - APARA instructions (isa.txt) ----*- tablegen -*-===//
//
// T1 subset of the fixed APARA ISA. AsmStrings document the .mcode spelling;
// APARAAsmPrinter prints each opcode in exactly the form the existing codegen /
// bundler / assembler use (one instruction per `||` ... `;` bundle).
//
//===----------------------------------------------------------------------===//

// ---- operands -------------------------------------------------------------
def simm10 : ImmLeaf<i64, [{ return isInt<10>(Imm); }]>;       // ALU / ld / st immediate (isa.txt l.221, l.378)
def nsimm10 : ImmLeaf<i64, [{ return isInt<10>(-Imm) && Imm != 0; }]>;
def NEG_IMM : SDNodeXForm<imm, [{
  return CurDAG->getTargetConstant(-N->getSExtValue(), SDLoc(N), MVT::i64);
}]>;
def brtarget   : Operand<OtherVT>;
def calltarget : Operand<i64>;
def MEMri : Operand<i64> { let MIOperandInfo = (ops GPR, i64imm); }   // [base + imm10]
def ADDRri : ComplexPattern<i64, 2, "SelectAddrRI", [frameindex], []>;
def MEMrr : Operand<i64> { let MIOperandInfo = (ops GPR, GPR); }    // [rs1 + rs2] (isa.txt l.351)
def ADDRrr : ComplexPattern<i64, 2, "SelectAddrRR", [], []>;

// ---- bundle resources (isa.txt; APARA_ISA_VERIFIED.md row 11): 8 instructions per bundle (IssueWidth), at most 4
// loads / stores, 1 control transfer, 1 divide. Itinerary classes feed LLVM's VLIW resource automaton (DFA) used by
// the VLIW machine scheduler; latencies stay 1 (every result usable one bundle later).
def SLOT0 : FuncUnit; def SLOT1 : FuncUnit; def SLOT2 : FuncUnit; def SLOT3 : FuncUnit;
def SLOT4 : FuncUnit; def SLOT5 : FuncUnit; def SLOT6 : FuncUnit; def SLOT7 : FuncUnit;
def MEM0 : FuncUnit; def MEM1 : FuncUnit; def MEM2 : FuncUnit; def MEM3 : FuncUnit;
def CTI0 : FuncUnit; def DIV0 : FuncUnit;
def IIC_ALU : InstrItinClass;
def IIC_MEM : InstrItinClass;
def IIC_CTI : InstrItinClass;
def IIC_DIV : InstrItinClass;

class APARAInst<dag outs, dag ins, string asm, list<dag> pattern> : Instruction {
  let Namespace = "APARA";
  let Itinerary = IIC_ALU;
  let OutOperandList = outs;
  let InOperandList = ins;
  let AsmString = asm;
  let Pattern = pattern;
  let Size = 4;                                                    // 32-bit instructions (isa.txt l.103)
}
class APARAPseudo<dag outs, dag ins, list<dag> pattern> : APARAInst<outs, ins, "", pattern> {
  let isPseudo = 1;
  let isCodeGenOnly = 1;
}

// ---- target nodes -----------------------------------------------------------
def SDT_APARABrCC   : SDTypeProfile<0, 3, [SDTCisVT<0, i64>, SDTCisVT<1, i64>, SDTCisVT<2, OtherVT>]>;
def SDT_APARASelCC  : SDTypeProfile<1, 4, [SDTCisVT<0, i64>, SDTCisVT<1, i64>, SDTCisVT<2, i64>,
                                           SDTCisVT<3, i64>, SDTCisVT<4, i64>]>;
def SDT_APARACall   : SDTypeProfile<0, -1, [SDTCisVT<0, i64>]>;
def SDT_APARAWrap   : SDTypeProfile<1, 1, [SDTCisVT<0, i64>, SDTCisVT<1, i64>]>;
def SDT_CallSeqStart : SDCallSeqStart<[SDTCisVT<0, i64>, SDTCisVT<1, i64>]>;
def SDT_CallSeqEnd   : SDCallSeqEnd<[SDTCisVT<0, i64>, SDTCisVT<1, i64>]>;

def APARAbrcc     : SDNode<"APARAISD::BRCC", SDT_APARABrCC, [SDNPHasChain]>;
def APARAselectcc : SDNode<"APARAISD::SELECT_CC", SDT_APARASelCC>;
def APARAgaddr    : SDNode<"APARAISD::GADDR", SDT_APARAWrap>;
def APARAcall     : SDNode<"APARAISD::CALL", SDT_APARACall,
                           [SDNPHasChain, SDNPOptInGlue, SDNPOutGlue, SDNPVariadic]>;
def APARAret      : SDNode<"APARAISD::RET", SDTNone, [SDNPHasChain, SDNPOptInGlue, SDNPVariadic]>;
def callseq_start : SDNode<"ISD::CALLSEQ_START", SDT_CallSeqStart, [SDNPHasChain, SDNPOutGlue]>;
def callseq_end   : SDNode<"ISD::CALLSEQ_END", SDT_CallSeqEnd,
                           [SDNPHasChain, SDNPOptInGlue, SDNPOutGlue]>;

// ---- ALU (isa.txt l.192-231): `op rd (type) rs1 rs2|imm10`, result i64 ----------
multiclass ALU_rr<string op, string ty, SDPatternOperator node> {
  def rr : APARAInst<(outs GPR:$rd), (ins GPR:$rs1, GPR:$rs2),
                     op # " $rd (" # ty # ") $rs1 $rs2",
                     [(set GPR:$rd, (node GPR:$rs1, GPR:$rs2))]>;
}
defm ADD  : ALU_rr<"+",  "$i64", add>;
defm SUB  : ALU_rr<"-",  "$i64", sub>;
defm MUL  : ALU_rr<"*",  "$i64", mul>;
let Itinerary = IIC_DIV in {                       // at most 1 divide per bundle
defm SDIV : ALU_rr<"/",  "$i64", sdiv>;
defm UDIV : ALU_rr<"/",  "$u64", udiv>;
}
defm AND  : ALU_rr<"&",  "$i64", and>;
defm OR   : ALU_rr<"|",  "$i64", or>;
defm XOR  : ALU_rr<"^",  "$i64", xor>;
defm SHL  : ALU_rr<"<<", "$i64", shl>;
defm SRA  : ALU_rr<">>", "$i64", sra>;
defm SRL  : ALU_rr<">>", "$u64", srl>;

// P2 (Part C, 2026-11-18): the ISA's nand / nor / xnor (`~& ~| ~^`, int types) and the imm10 forms of & | ^ * and of
// the three (ISA section 4: every ALU op takes a signed 10-bit immediate). Semantics checked on the simulator with
// PostConditions (12 ~& 10 = ~8, ~| = ~14, ~^ = ~6; -300 & 255, | -16, ^ 511, * -5, ~| 7, ~^ -512).
// Before: the constant was built by its own instruction, and ~(a op b) took two.
def HasALUNand : Predicate<"APARAALUNand">;   // -apara-alu-nand (opt-in: measured mixed, PARTC)
def HasALUImm  : Predicate<"APARAALUImm">;    // -apara-alu-imm
let Predicates = [HasALUNand] in {
def NANDrr : APARAInst<(outs GPR:$rd), (ins GPR:$rs1, GPR:$rs2), "~& $rd ($i64) $rs1 $rs2",
                       [(set GPR:$rd, (not (and GPR:$rs1, GPR:$rs2)))]>;
def NORrr  : APARAInst<(outs GPR:$rd), (ins GPR:$rs1, GPR:$rs2), "~| $rd ($i64) $rs1 $rs2",
                       [(set GPR:$rd, (not (or GPR:$rs1, GPR:$rs2)))]>;
def XNORrr : APARAInst<(outs GPR:$rd), (ins GPR:$rs1, GPR:$rs2), "~^ $rd ($i64) $rs1 $rs2",
                       [(set GPR:$rd, (not (xor GPR:$rs1, GPR:$rs2)))]>;
}
let Predicates = [HasALUImm] in {
// not rematerializable: they read a register, and rematerialising them made the allocator recompute values in
// every block (HELDOUT-A 20060905_1: +245 executed instructions, x1.10)
let isReMaterializable = 0 in {
def ANDri  : APARAInst<(outs GPR:$rd), (ins GPR:$rs1, i64imm:$imm), "& $rd ($i64) $rs1 $imm",
                       [(set GPR:$rd, (and GPR:$rs1, simm10:$imm))]>;
def ORri   : APARAInst<(outs GPR:$rd), (ins GPR:$rs1, i64imm:$imm), "| $rd ($i64) $rs1 $imm",
                       [(set GPR:$rd, (or GPR:$rs1, simm10:$imm))]>;
def XORri  : APARAInst<(outs GPR:$rd), (ins GPR:$rs1, i64imm:$imm), "^ $rd ($i64) $rs1 $imm",
                       [(set GPR:$rd, (xor GPR:$rs1, simm10:$imm))]>;
}
def MULri  : APARAInst<(outs GPR:$rd), (ins GPR:$rs1, i64imm:$imm), "* $rd ($i64) $rs1 $imm",
                       [(set GPR:$rd, (mul GPR:$rs1, simm10:$imm))]>;
}
let Predicates = [HasALUNand, HasALUImm] in {
def NANDri : APARAInst<(outs GPR:$rd), (ins GPR:$rs1, i64imm:$imm), "~& $rd ($i64) $rs1 $imm",
                       [(set GPR:$rd, (not (and GPR:$rs1, simm10:$imm)))]>;
def NORri  : APARAInst<(outs GPR:$rd), (ins GPR:$rs1, i64imm:$imm), "~| $rd ($i64) $rs1 $imm",
                       [(set GPR:$rd, (not (or GPR:$rs1, simm10:$imm)))]>;
}

let isReMaterializable = 1, isAsCheapAsAMove = 1 in
def ADDri : APARAInst<(outs GPR:$rd), (ins GPR:$rs1, i64imm:$imm), "+ $rd ($i64) $rs1 $imm",
                      [(set GPR:$rd, (add GPR:$rs1, simm10:$imm))]>;
def : Pat<(sub GPR:$rs1, nsimm10:$imm), (ADDri GPR:$rs1, (NEG_IMM imm:$imm))>;
def SHLri : APARAInst<(outs GPR:$rd), (ins GPR:$rs1, i64imm:$imm), "<< $rd ($i64) $rs1 $imm",
                      [(set GPR:$rd, (shl GPR:$rs1, (i64 imm:$imm)))]>;
def SRAri : APARAInst<(outs GPR:$rd), (ins GPR:$rs1, i64imm:$imm), ">> $rd ($i64) $rs1 $imm",
                      [(set GPR:$rd, (sra GPR:$rs1, (i64 imm:$imm)))]>;
def SRLri : APARAInst<(outs GPR:$rd), (ins GPR:$rs1, i64imm:$imm), ">> $rd ($u64) $rs1 $imm",
                      [(set GPR:$rd, (srl GPR:$rs1, (i64 imm:$imm)))]>;

// ---- SET (isa.txt l.499-524): 16-bit field at a byte index, rest cleared ----------
// No selection pattern (built in APARADAGToDAGISel::Select), so TableGen would assume unmodeled side effects and
// MachineLICM would never hoist it: packed / 32-bit constants were rebuilt on every loop trip.
let isReMaterializable = 1, isAsCheapAsAMove = 1, hasSideEffects = 0 in
def SETi : APARAInst<(outs GPR:$rd), (ins i64imm:$idx, i64imm:$val), "$set $rd $idx $val", []>;

// ---- CAST scalar->scalar (isa.txt l.413-438): extend by the SOURCE type ----------
class CASTI<string from, list<dag> pat>
  : APARAInst<(outs GPR:$rd), (ins GPR:$rs), "$cast ($i64) $rd (" # from # ") $rs", pat>;
def CAST_I8  : CASTI<"$i8",  [(set GPR:$rd, (sext_inreg GPR:$rs, i8))]>;
def CAST_I16 : CASTI<"$i16", [(set GPR:$rd, (sext_inreg GPR:$rs, i16))]>;
def CAST_I32 : CASTI<"$i32", [(set GPR:$rd, (sext_inreg GPR:$rs, i32))]>;
def CAST_U8  : CASTI<"$u8",  [(set GPR:$rd, (and GPR:$rs, 255))]>;
def CAST_U16 : CASTI<"$u16", [(set GPR:$rd, (and GPR:$rs, 65535))]>;
def CAST_U32 : CASTI<"$u32", [(set GPR:$rd, (and GPR:$rs, 4294967295))]>;

// ---- LOAD / STORE (isa.txt l.348-411): byte addresses, aligned, [rs1 + imm10] ------
let mayLoad = 1, Itinerary = IIC_MEM in
class LDI<string ty, PatFrag ld>
  : APARAInst<(outs GPR:$rd), (ins MEMri:$addr), "$ld (" # ty # ") $rd [$addr]",
              [(set GPR:$rd, (ld ADDRri:$addr))]>;
def LD_I8  : LDI<"$i8",  sextloadi8>;
def LD_U8  : LDI<"$u8",  zextloadi8>;
def LD_I16 : LDI<"$i16", sextloadi16>;
def LD_U16 : LDI<"$u16", zextloadi16>;
def LD_I32 : LDI<"$i32", sextloadi32>;
def LD_U32 : LDI<"$u32", zextloadi32>;
def LD_I64 : LDI<"$i64", load>;
let mayLoad = 1, Itinerary = IIC_MEM in
class LDR<string ty, PatFrag ld>
  : APARAInst<(outs GPR:$rd), (ins MEMrr:$addr), "$ld (" # ty # ") $rd [$addr]",
              [(set GPR:$rd, (ld ADDRrr:$addr))]>;
def LDR_I8  : LDR<"$i8",  sextloadi8>;
def LDR_U8  : LDR<"$u8",  zextloadi8>;
def LDR_I16 : LDR<"$i16", sextloadi16>;
def LDR_U16 : LDR<"$u16", zextloadi16>;
def LDR_I32 : LDR<"$i32", sextloadi32>;
def LDR_U32 : LDR<"$u32", zextloadi32>;
def LDR_I64 : LDR<"$i64", load>;
def : Pat<(extloadi8  ADDRrr:$a), (LDR_U8  ADDRrr:$a)>;
def : Pat<(extloadi16 ADDRrr:$a), (LDR_U16 ADDRrr:$a)>;
def : Pat<(extloadi32 ADDRrr:$a), (LDR_U32 ADDRrr:$a)>;
def : Pat<(extloadi8  ADDRri:$a), (LD_U8  ADDRri:$a)>;
def : Pat<(extloadi16 ADDRri:$a), (LD_U16 ADDRri:$a)>;
def : Pat<(extloadi32 ADDRri:$a), (LD_U32 ADDRri:$a)>;

let mayStore = 1, Itinerary = IIC_MEM in
class STI<string ty, PatFrag st>
  : APARAInst<(outs), (ins GPR:$rv, MEMri:$addr), "$st (" # ty # ") [$addr] $rv",
              [(st GPR:$rv, ADDRri:$addr)]>;
def ST_8  : STI<"$i8",  truncstorei8>;
def ST_16 : STI<"$i16", truncstorei16>;
def ST_32 : STI<"$i32", truncstorei32>;
def ST_64 : STI<"$i64", store>;
// $ld / $st ($u256): 4 consecutive words <-> a register quad, 32-byte aligned address (the ISA allows aligned
// accesses only; NOTE the simulator checks only bit 0 for 32-byte transfers, so it would not catch a violation --
// APARALoadStoreMerge forms these only where LLVM proves 32-byte alignment). No patterns: built by that pass.
let mayLoad = 1, hasSideEffects = 0, Itinerary = IIC_MEM in
def LD128 : APARAInst<(outs DPR:$rd), (ins MEMri:$addr), "$ld ($u128) $rd [$addr]", []>;
let mayStore = 1, hasSideEffects = 0, Itinerary = IIC_MEM in
def ST128 : APARAInst<(outs), (ins DPR:$rv, MEMri:$addr), "$st ($u128) [$addr] $rv", []>;
let mayStore = 1, hasSideEffects = 0, Itinerary = IIC_MEM in
def DSPILL : APARAPseudo<(outs), (ins DPR:$rv, MEMri:$addr), []>;
let mayLoad = 1, hasSideEffects = 0, Itinerary = IIC_MEM in
def DRELOAD : APARAPseudo<(outs DPR:$rd), (ins MEMri:$addr), []>;
let mayLoad = 1, hasSideEffects = 0, Itinerary = IIC_MEM in
def LD256 : APARAInst<(outs QPR:$rd), (ins MEMri:$addr), "$ld ($u256) $rd [$addr]", []>;
// Quad spill / reload: ONE instruction each (the spiller requires a reload to be a single def of the register),
// expanded after register allocation into 4 word accesses (APARAInstrInfo::expandPostRAPseudo).
let mayStore = 1, hasSideEffects = 0, Itinerary = IIC_MEM in
def QSPILL : APARAPseudo<(outs), (ins QPR:$rv, MEMri:$addr), []>;
let mayLoad = 1, hasSideEffects = 0, Itinerary = IIC_MEM in
def QRELOAD : APARAPseudo<(outs QPR:$rd), (ins MEMri:$addr), []>;
let mayStore = 1, hasSideEffects = 0, Itinerary = IIC_MEM in
def ST256 : APARAInst<(outs), (ins QPR:$rv, MEMri:$addr), "$st ($u256) [$addr] $rv", []>;

// $dot rd (type) rs1 rs2: sum of lane products, 64-bit (signed for $vi*, unsigned for $vu*; APARA_ISA_VERIFIED.md
// rows 7-8, hardware: lanes <= 16 bits). $dot $accumulate adds the old rd (read-modify-write: tied). Built by
// APARATargetLowering::LowerCall from the `const` functions __apara_dot_* / __apara_dot_acc_* of apara.h.
def SDT_APARADot    : SDTypeProfile<1, 2, [SDTCisVT<0, i64>, SDTCisVT<1, i64>, SDTCisVT<2, i64>]>;
def SDT_APARADotAcc : SDTypeProfile<1, 3, [SDTCisVT<0, i64>, SDTCisVT<1, i64>, SDTCisVT<2, i64>, SDTCisVT<3, i64>]>;
multiclass DOTI<string ty> {
  def NAME : APARAInst<(outs GPR:$rd), (ins GPR:$rs1, GPR:$rs2), "$dot $rd (" # ty # ") $rs1 $rs2",
                       [(set GPR:$rd, (!cast<SDNode>("APARAdot" # NAME) GPR:$rs1, GPR:$rs2))]>;
  let Constraints = "$rd = $acc" in
  def NAME # _ACC : APARAInst<(outs GPR:$rd), (ins GPR:$acc, GPR:$rs1, GPR:$rs2),
                              "$dot $accumulate $rd (" # ty # ") $rs1 $rs2",
                              [(set GPR:$rd, (!cast<SDNode>("APARAdotacc" # NAME) GPR:$acc, GPR:$rs1, GPR:$rs2))]>;
}
def APARAdotDOT_VI8     : SDNode<"APARAISD::DOT_VI8", SDT_APARADot>;
def APARAdotDOT_VU8     : SDNode<"APARAISD::DOT_VU8", SDT_APARADot>;
def APARAdotDOT_VI16    : SDNode<"APARAISD::DOT_VI16", SDT_APARADot>;
def APARAdotDOT_VU16    : SDNode<"APARAISD::DOT_VU16", SDT_APARADot>;
def APARAdotaccDOT_VI8  : SDNode<"APARAISD::DOTACC_VI8", SDT_APARADotAcc>;
def APARAdotaccDOT_VU8  : SDNode<"APARAISD::DOTACC_VU8", SDT_APARADotAcc>;
def APARAdotaccDOT_VI16 : SDNode<"APARAISD::DOTACC_VI16", SDT_APARADotAcc>;
def APARAdotaccDOT_VU16 : SDNode<"APARAISD::DOTACC_VU16", SDT_APARADotAcc>;
defm DOT_VI8  : DOTI<"$vi8">;
defm DOT_VU8  : DOTI<"$vu8">;
defm DOT_VI16 : DOTI<"$vi16">;
defm DOT_VU16 : DOTI<"$vu16">;

// $slice rd hi lo rs: rd = rs[hi:lo], zero-extended (measured 2026-11-17, handwrite/u256_probe slice: 7 ranges incl.
// 63..0). Reading lane k of a packed word (big-endian lanes: lane 0 = most significant bits, the order
// lowerBUILD_VECTOR packs constants in) is one $slice instead of a word store + narrow load through the stack.
def SLICEri : APARAInst<(outs GPR:$rd), (ins GPR:$rs, i64imm:$hi, i64imm:$lo), "$slice $rd $hi $lo $rs", []>;
foreach k = 0-7 in
  def : Pat<(i64 (vector_extract (v8i8 VPR:$v), (i64 k))),
            (SLICEri (COPY_TO_REGCLASS VPR:$v, GPR), !sub(63, !mul(8, k)), !sub(56, !mul(8, k)))>;
foreach k = 0-3 in
  def : Pat<(i64 (vector_extract (v4i16 VPR:$v), (i64 k))),
            (SLICEri (COPY_TO_REGCLASS VPR:$v, GPR), !sub(63, !mul(16, k)), !sub(48, !mul(16, k)))>;
foreach k = 0-1 in
  def : Pat<(i64 (vector_extract (v2i32 VPR:$v), (i64 k))),
            (SLICEri (COPY_TO_REGCLASS VPR:$v, GPR), !sub(63, !mul(32, k)), !sub(32, !mul(32, k)))>;

// $pack 64 rd W rs (2026-12-05, simulator MachineRun.cpp McodePackInstruction): rd = the low W bits of rs, rs+1, ...
// (64/W consecutive registers) concatenated, rs in the MOST significant field = lane 0 (big-endian lanes, as
// lowerBUILD_VECTOR packs constants). The assembler allows at most 2 input registers (McodeInstructions.cpp
// "Pack: number of input regs > 2"), and the simulator writes total/64 outputs (none for total < 64): the only
// usable form is `$pack 64 rd 32 rs` on a register pair -- the one the hand-written kernels use.
// -apara-pack: non-constant BUILD_VECTOR (v4i16: two 32-bit halves e0<<16 | e1&0xffff first).
def PACK32 : APARAInst<(outs VPR:$rd), (ins DPR:$rs), "$pack 64 $rd 32 $rs", []>;

// v4i64 / v2i64 (the quad / pair as LLVM vector types): only load, store, element extract and build exist.
// Loads / stores reach these patterns only when APARATargetLowering proved them aligned (else it splits them).
def : Pat<(v4i64 (load ADDRri:$a)), (LD256 ADDRri:$a)>;
def : Pat<(store (v4i64 QPR:$v), ADDRri:$a), (ST256 QPR:$v, ADDRri:$a)>;
def : Pat<(v2i64 (load ADDRri:$a)), (LD128 ADDRri:$a)>;
def : Pat<(store (v2i64 DPR:$v), ADDRri:$a), (ST128 DPR:$v, ADDRri:$a)>;
// any other address ([reg + reg], ...): computed into a register, used as [reg + 0] (lower priority than ADDRri)
let AddedComplexity = -10 in {
def : Pat<(v4i64 (load GPR:$a)), (LD256 GPR:$a, (i64 0))>;
def : Pat<(store (v4i64 QPR:$v), GPR:$a), (ST256 QPR:$v, GPR:$a, (i64 0))>;
def : Pat<(v2i64 (load GPR:$a)), (LD128 GPR:$a, (i64 0))>;
def : Pat<(store (v2i64 DPR:$v), GPR:$a), (ST128 DPR:$v, GPR:$a, (i64 0))>;
}
def : Pat<(i64 (extractelt (v4i64 QPR:$q), (i64 0))), (EXTRACT_SUBREG QPR:$q, sub0)>;
def : Pat<(i64 (extractelt (v4i64 QPR:$q), (i64 1))), (EXTRACT_SUBREG QPR:$q, sub1)>;
def : Pat<(i64 (extractelt (v4i64 QPR:$q), (i64 2))), (EXTRACT_SUBREG QPR:$q, sub2)>;
def : Pat<(i64 (extractelt (v4i64 QPR:$q), (i64 3))), (EXTRACT_SUBREG QPR:$q, sub3)>;
def : Pat<(i64 (extractelt (v2i64 DPR:$q), (i64 0))), (EXTRACT_SUBREG DPR:$q, sub0)>;
def : Pat<(i64 (extractelt (v2i64 DPR:$q), (i64 1))), (EXTRACT_SUBREG DPR:$q, sub1)>;
let mayStore = 1, Itinerary = IIC_MEM in
class STR<string ty, PatFrag st>
  : APARAInst<(outs), (ins GPR:$rv, MEMrr:$addr), "$st (" # ty # ") [$addr] $rv",
              [(st GPR:$rv, ADDRrr:$addr)]>;
def STR_8  : STR<"$i8",  truncstorei8>;
def STR_16 : STR<"$i16", truncstorei16>;
def STR_32 : STR<"$i32", truncstorei32>;
def STR_64 : STR<"$i64", store>;

// ---- control flow (isa.txt l.526-597) ----------------------------------------------
// `? ($i64) rs <cond> $goto L`: the predicate is rs compared with ZERO.
let isBranch = 1, isTerminator = 1, Itinerary = IIC_CTI in
def BCC : APARAInst<(outs), (ins GPR:$rs, i64imm:$cc, brtarget:$dst), "? ($i64) $rs $cc $goto $dst",
                    [(APARAbrcc GPR:$rs, timm:$cc, bb:$dst)]>;
// Q6 (2026-11-21): the decrementing branch `? rs cc --1 $goto L` tests the OLD value of rs against 0, then rs -= 1
// whether or not the branch is taken (ISA_VERIFIED section 5). Formed after register allocation only
// (APARADecBranch.cpp); never selected from the DAG.
let isBranch = 1, isTerminator = 1, Itinerary = IIC_CTI, Constraints = "$rd = $rs" in
def BCCDEC : APARAInst<(outs GPR:$rd), (ins GPR:$rs, i64imm:$cc, brtarget:$dst), "? ($$i64) $rs $cc --1 $$goto $dst", []>;
let isBranch = 1, isTerminator = 1, isBarrier = 1, Itinerary = IIC_CTI in
def BR : APARAInst<(outs), (ins brtarget:$dst), "? ($i64) $$r0 == $goto $dst", [(br bb:$dst)]>;

let isCall = 1, Itinerary = IIC_CTI in
def CALL : APARAInst<(outs), (ins calltarget:$dst, variable_ops), "$call $dst", []>;
def : Pat<(APARAcall tglobaladdr:$dst), (CALL tglobaladdr:$dst)>;
def : Pat<(APARAcall texternalsym:$dst), (CALL texternalsym:$dst)>;
// Indirect call (APARA_ISA_VERIFIED.md row 17: `$call $rs` jumps to pc + rs, PC-RELATIVE). The call site computes
// target - pc: ICALLPC prints production's placeholder `$set rd 0 __icall_K`, which compiler/bundler.py
// resolve_code_labels replaces by the bundle address of the NEXT register `$call` once the layout is final.
// hasSideEffects keeps it in program order with other calls (it must not be hoisted, sunk or CSE'd).
let isCall = 1, Itinerary = IIC_CTI in
def CALLr : APARAInst<(outs), (ins GPR:$rs, variable_ops), "$call $rs", []>;
def : Pat<(APARAcall GPR:$rs), (CALLr GPR:$rs)>;
let hasSideEffects = 1 in
def ICALLPC : APARAInst<(outs GPR:$rd), (ins i64imm:$k), "$set $rd 0 __icall_$k", []>;

let isReturn = 1, isTerminator = 1, isBarrier = 1, Itinerary = IIC_CTI in
def RET : APARAInst<(outs), (ins variable_ops), "$return", [(APARAret)]>;

// ---- pseudos -------------------------------------------------------------------------
// Global address: printed as `$set rd 0 <byte address>` once the AsmPrinter has laid out
// the globals from 0x400 (DATA_TYPES.md section 3: globals from byte 0x400).
let isReMaterializable = 1 in
def LADDR : APARAPseudo<(outs GPR:$rd), (ins i64imm:$sym), []>;
def : Pat<(APARAgaddr tglobaladdr:$g), (LADDR tglobaladdr:$g)>;

// select = $cmov (isa.txt l.440-458; codegen.py form `$cmov ? ($i64) chk cond dest tru`): dest holds the false
// value and becomes `tru` when `chk <cond> 0` -- a tied operand; no branch, so the bundler packs across it.
def CMOV : APARAInst<(outs GPR:$rd), (ins GPR:$fv, GPR:$t, i64imm:$cc, GPR:$tv),
                     "$cmov ? ($i64) $t $cc $rd $tv",
                     [(set GPR:$rd, (APARAselectcc GPR:$t, timm:$cc, GPR:$tv, GPR:$fv))]> {
  let Constraints = "$rd = $fv";
}

let Defs = [R27], Uses = [R27] in {
def ADJCALLSTACKDOWN : APARAPseudo<(outs), (ins i64imm:$a, i64imm:$b), [(callseq_start timm:$a, timm:$b)]>;
def ADJCALLSTACKUP   : APARAPseudo<(outs), (ins i64imm:$a, i64imm:$b), [(callseq_end timm:$a, timm:$b)]>;
}

// ---- packed vectors (M3a): word load / store, $v + - * (isa.txt l.250-293), bitwise ops on the whole word ----
class VALU<string op, string ty, ValueType vt, SDNode node>
  : APARAInst<(outs VPR:$rd), (ins VPR:$rs1, VPR:$rs2), "$v " # op # " $rd (" # ty # ") $rs1 $rs2",
              [(set VPR:$rd, (vt (node (vt VPR:$rs1), (vt VPR:$rs2))))]>;
def VADD8  : VALU<"+", "$vi8",  v8i8,  add>;
def VADD16 : VALU<"+", "$vi16", v4i16, add>;
def VADD32 : VALU<"+", "$vi32", v2i32, add>;
def VSUB8  : VALU<"-", "$vi8",  v8i8,  sub>;
def VSUB16 : VALU<"-", "$vi16", v4i16, sub>;
def VSUB32 : VALU<"-", "$vi32", v2i32, sub>;
def VMUL8  : VALU<"*", "$vi8",  v8i8,  mul>;
def VMUL16 : VALU<"*", "$vi16", v4i16, mul>;
def VMUL32 : VALU<"*", "$vi32", v2i32, mul>;
// Q4: per-lane signed absolute value (simulator: |lane|, the most negative lane value unchanged, as ISD::ABS)
def VABS8  : APARAInst<(outs VPR:$rd), (ins VPR:$rs), "$abs $rd ($vi8) $rs",  [(set VPR:$rd, (v8i8 (abs VPR:$rs)))]>;
def VABS16 : APARAInst<(outs VPR:$rd), (ins VPR:$rs), "$abs $rd ($vi16) $rs", [(set VPR:$rd, (v4i16 (abs VPR:$rs)))]>;
def VABS32 : APARAInst<(outs VPR:$rd), (ins VPR:$rs), "$abs $rd ($vi32) $rs", [(set VPR:$rd, (v2i32 (abs VPR:$rs)))]>;
// vector $cast with register pairs (first register = first half of the lanes); selected in APARAISelDAGToDAG
def CASTW_S8  : APARAInst<(outs DPR:$rd), (ins VPR:$rs), "$cast ($vi16) $rd ($vi8) $rs", []>;
def CASTW_U8  : APARAInst<(outs DPR:$rd), (ins VPR:$rs), "$cast ($vu16) $rd ($vu8) $rs", []>;
def CASTW_S16 : APARAInst<(outs DPR:$rd), (ins VPR:$rs), "$cast ($vi32) $rd ($vi16) $rs", []>;
def CASTW_U16 : APARAInst<(outs DPR:$rd), (ins VPR:$rs), "$cast ($vu32) $rd ($vu16) $rs", []>;
def CASTN_16  : APARAInst<(outs VPR:$rd), (ins DPR:$rs), "$cast ($vi8) $rd ($vi16) $rs", []>;
def CASTN_32  : APARAInst<(outs VPR:$rd), (ins DPR:$rs), "$cast ($vi16) $rd ($vi32) $rs", []>;
// Q3: $replicate forms (rs2 = a scalar register; its low lane is used in every lane)
def SDT_VREP : SDTypeProfile<1, 2, [SDTCisVec<0>, SDTCisSameAs<0, 1>, SDTCisVT<2, i64>]>;
def APARAvrepadd : SDNode<"APARAISD::VREP_ADD", SDT_VREP>;
def APARAvrepsub : SDNode<"APARAISD::VREP_SUB", SDT_VREP>;
def APARAvrepmul : SDNode<"APARAISD::VREP_MUL", SDT_VREP>;
class VALUR<string op, string ty, ValueType vt, SDNode node>
  : APARAInst<(outs VPR:$rd), (ins VPR:$rs1, GPR:$rs2), "$v " # op # " $rd (" # ty # ") $rs1 $rs2 $replicate",
              [(set VPR:$rd, (vt (node (vt VPR:$rs1), GPR:$rs2)))]>;
def VADD8R  : VALUR<"+", "$vi8",  v8i8,  APARAvrepadd>;
def VADD16R : VALUR<"+", "$vi16", v4i16, APARAvrepadd>;
def VADD32R : VALUR<"+", "$vi32", v2i32, APARAvrepadd>;
def VSUB8R  : VALUR<"-", "$vi8",  v8i8,  APARAvrepsub>;
def VSUB16R : VALUR<"-", "$vi16", v4i16, APARAvrepsub>;
def VSUB32R : VALUR<"-", "$vi32", v2i32, APARAvrepsub>;
def VMUL8R  : VALUR<"*", "$vi8",  v8i8,  APARAvrepmul>;
def VMUL16R : VALUR<"*", "$vi16", v4i16, APARAvrepmul>;
def VMUL32R : VALUR<"*", "$vi32", v2i32, APARAvrepmul>;

foreach vt = [v8i8, v4i16, v2i32] in {
  def : Pat<(vt (load ADDRri:$a)), (COPY_TO_REGCLASS (LD_I64 ADDRri:$a), VPR)>;
  def : Pat<(vt (load ADDRrr:$a)), (COPY_TO_REGCLASS (LDR_I64 ADDRrr:$a), VPR)>;
  def : Pat<(store (vt VPR:$v), ADDRri:$a), (ST_64 (COPY_TO_REGCLASS VPR:$v, GPR), ADDRri:$a)>;
  def : Pat<(store (vt VPR:$v), ADDRrr:$a), (STR_64 (COPY_TO_REGCLASS VPR:$v, GPR), ADDRrr:$a)>;
  def : Pat<(vt (and VPR:$a, VPR:$b)),
            (COPY_TO_REGCLASS (ANDrr (COPY_TO_REGCLASS VPR:$a, GPR), (COPY_TO_REGCLASS VPR:$b, GPR)), VPR)>;
  def : Pat<(vt (or VPR:$a, VPR:$b)),
            (COPY_TO_REGCLASS (ORrr (COPY_TO_REGCLASS VPR:$a, GPR), (COPY_TO_REGCLASS VPR:$b, GPR)), VPR)>;
  def : Pat<(vt (xor VPR:$a, VPR:$b)),
            (COPY_TO_REGCLASS (XORrr (COPY_TO_REGCLASS VPR:$a, GPR), (COPY_TO_REGCLASS VPR:$b, GPR)), VPR)>;
  def : Pat<(vt (bitconvert (i64 GPR:$a))), (COPY_TO_REGCLASS GPR:$a, VPR)>;
  def : Pat<(i64 (bitconvert (vt VPR:$a))), (COPY_TO_REGCLASS VPR:$a, GPR)>;
}
def : Pat<(v8i8 (bitconvert (v4i16 VPR:$a))), (v8i8 VPR:$a)>;
def : Pat<(v8i8 (bitconvert (v2i32 VPR:$a))), (v8i8 VPR:$a)>;
def : Pat<(v4i16 (bitconvert (v8i8 VPR:$a))), (v4i16 VPR:$a)>;
def : Pat<(v4i16 (bitconvert (v2i32 VPR:$a))), (v4i16 VPR:$a)>;
def : Pat<(v2i32 (bitconvert (v8i8 VPR:$a))), (v2i32 VPR:$a)>;
def : Pat<(v2i32 (bitconvert (v4i16 VPR:$a))), (v2i32 VPR:$a)>;
include "APARAMacroInstrs.td"   // APARA-C macro layer: one instruction per intrinsic (instruction x type)
