# Part 1 close-out: the APARA-C macro layer (2026-12-06)
Scope: every APARA instruction usable from C as a macro (ap_<op>_<type>), one instruction each, correct against the
gcc reference of the documented meaning (compiler/include/apara_c.h, big-endian), on the simulator.

## Results
| check | result | how |
|---|---|---|
| EMIT: each macro -> exactly its instruction + type tags | 704 / 704 (alu 149, bits 5, cast 195, cmov 84, dot 20, mem 41, valu 60, vcast 90, vreduce 39) | tests/emit_all.c + check_emit.py (pair forms included, no SKIP_PAIR) |
| addressing modes | [base + imm], [base + reg], post-increment (ldpi), loads and stores | probe (scratch modes.c) + emit test |
| 128 / 256-bit | ld/st u128, ld/st u256, pack_128_32 one instruction each; u256 by value as argument; u128 return in r1/r2, u256 return via memory | emit test, val_mem PASS |
| VALUE, integers (clean operands) | 0 wrong (all ALU, shifts, div, addi, cmov, casts, lane ops, vreduce, dot, vcast, set/slice/pack_64_32) | tests/flat_split -> canon_val.py -> flat_clean, 14 runs, oracle word by word |
| VALUE, memory | PASS (val_mem incl. u128 / u256) | |
| regression (68 programs: 54 macro set + 14 designed) | 41 plain-C identical image; 27 macro programs changed, all PASS; 68/68 align_audit ok | tests/regress_part1_20261206 |

## Fixes made today (all in ~/llvm_src, branch apara-c-macros-20261205, uncommitted)
1. Widening vcast (all 27 forms) crashed (illegal v2i64): DAG combine -> XI_vcast_* table (APARAISD::VCASTW_XI).
2. Macro ld/st had no memory operand: getTgtMemIntrinsic + SDNPMemOperand (IntrinsicsAPARA.td); alignment = access
   size (ISA: aligned only). Stores now pack several per bundle (macro set up to x0.847).
3. Pair macros ld/st_u128, pack_128_32 crashed: word-sized intrinsic forms selected by hand to LD128 / ST128 / XI_pack_128_32.
4. Calling convention: u256 arguments on the stack (8-byte slot, split into words), u128 returns in r1/r2, larger
   returns through memory (CanLowerReturn).
5. Test tools: wide_align_check.py (false ldpi alarm, slot counting), flow/align_audit.py (every access aligned),
   split_val.py (IMEM-sized parts), canon_val.py (clean operands).

## OPEN -- owner / professor decisions (not compiler bugs)
A. $pack with more than 2 input registers (pack_64_16: 4 -> 1, pack_128_32: 4 -> 2): the ISA document lists them, the
   APARA assembler refuses them ("Pack: number of input regs > 2"). Emitted as documented; cannot be assembled. Choice:
   (a) assembler is right -> macros become 2+ legal instructions (pack_128_32 = 2 x pack_64_32), or (b) fix the assembler.
B. "Dirty" operands (upper bits not sign / zero-extended) on $i8/$i16/$i32 ALU ops and cmov tests: document = both
   operands extended first; simulator differs (e.g. ($i8) 0x8000000000000001 + 2: doc 3, simulator 0x8000000000000003).
   Plain C never produces dirty operands; macro contract = clean operands (then 0 wrong).
C. Floats (out of scope by owner decision): f4 casts / arithmetic (simulator inf/NaN vs E2M1) and vcast vf8 from
   vi16 / vu16 differ from the reference.

## UPDATE (same day): owner decision "we move as the engine behaves" -- open items A and B resolved, C (floats) untouched
A. $pack with > 2 input registers: assembler is right. pack_64_16 = pack_64_32((q0&0xffff)<<16|(q1&0xffff),
   (q2&0xffff)<<16|(q3&0xffff)); pack_128_32 = 2 x pack_64_32 (APARAISelLowering pairMacros). EMIT 704/704 (check_emit
   expects $pack 64 .. 32 for these two), val_bits_p01 with both packs PASS.
B. Dirty operands: the gcc reference now models the SIMULATOR (compiler/include/apara_c.h ap__sxo; original archived
   in ~/llvm_src/archive_apara/kernel_fix_20261206/apara_c.h.pre_engine_rules). Measured with hand mcode, no compiler:
   price/dirty_probe.py (120 integer ALU instruction x type, all fit) and price/cmov_probe.py (54 integer cmov, all fit):
   - signed ($i*) operand / cmov test: ones OR-ed in above the width if the sign bit is 1, else upper bits kept as they are
   - unsigned ($u*): raw (no masking); cmov compares the raw word as signed 64-bit; ALU result raw 64-bit
   Dirty-input value tests (tests/flat_split, original inputs): 0 integer arrays wrong (was 70). Clean-input: 0 wrong.
   Regression 68 programs (54 macro set + 14 designed): 68 PASS, 68 aligned.
   Probe pitfalls fixed on the way (my mistakes): $set writes one field into a zeroed register (use OR of parts);
   signed division reference must be exact integer division (float division lost precision).
C. Floats: untouched (owner: later).
STATUS: Part 1 complete for integers. Remaining: commit (needs owner approval).

## BLIND TEST (owner: "I don't believe you, deploy a blind agent") -- 2026-12-06
Independent Sonnet agent, given only the reference header (spec), compile.sh, align_audit.py and the C rules; told not
to read any report. 120 own programs (tests/blind_agent_20261206/). It found 4 REAL defects my tests did not cover:
| # | defect | cause | fix |
|---|---|---|---|
| A | u256 returned from a non-inlined function: 32-byte $st at an 8-aligned stack slot | demoted return slot is in the caller's frame (not realignable, 8-aligned) but the callee assumed the type's 32 | LLVM SelectionDAGBuilder::visitRet: clamp the slot alignment to the stack alignment when the stack is not realignable |
| B | ap_addi_*: wrong values for some immediates (i4 / i8), backend crash for |imm| >= 512 | engine applies the operand width rule to the immediate too; ISA immediate field is 10-bit signed | reference: addi = x(a) + x(imm); APARAISelLowering addiRange: out-of-range immediate -> ap_add_<t> register form |
| C | ap_ldpi_* with negative step: index gets +2^32 per step (loads right) | engine adds the step as an unsigned 32-bit amount; address uses the low 32 bits of the index (signed) | reference models both (compiler never emits ldpi from plain C -- macro-only) |
| D | "Cannot select llvm.apara.ld.u256" for a register-computed address | LD256 / ST256 had only [reg + imm] patterns | APARAMacroInstrs.td: [reg + 0] fallback patterns |
After the fixes: all 120 tester programs re-run (tests/blind_rerun_20261206): 119 PASS + aligned, 1 (fv5.c) is invalid C
written by the tester (undeclared variable q; neither gcc nor our compiler can compile it). Every defect repro passes.
Full re-check: EMIT 704/704; dirty-input integer value tests 0 wrong; regression 68/68 PASS + aligned.
Lesson (mine): my tests checked what I thought of; the blind tester found function-boundary, immediate-range and
negative-step cases. Blind adversarial testing is required before calling a layer done.
