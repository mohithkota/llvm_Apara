# P1b-2  Price list corrections (back end uses the missed instructions; prices follow what is emitted)
- Date: 2026-12-05. Branch: ~/llvm_src apara-c-macros-20261205 (UNCOMMITTED). Build: ~/llvm_src/build (llc / clang /
  opt rebuilt after each sub-step; log ~/llvm_src/build_P1b2.log).
- Goal: remove the mismatches P1b-1 measured (docs/steps/P1b_tti_prices.md), one sub-step at a time; every sub-step
  re-measured on the 291-operation table and value-tested on the simulator against gcc.
- Rule (P1b-1): a price must equal what the back end really emits. Where the back end misses an ISA instruction,
  fix the lowering first; the price then follows the new count.

## Sub-steps
| id | what | switch | status |
|---|---|---|---|
| 2a | cttz i32 / i64 back-end crash (Cannot select ConstantPool) | none (bug fix, always on) | DONE, value-tested |
| 2b | one-register vector sums -> ONE $vreduce + (price 1) | -apara-vreduce (opt-in while being proven) | DONE, value-tested; P1c pending |
| 2c | price table generated from the measured counts (TTI hooks) | -apara-price-table (opt-in while being proven) | DONE; P1c pending |
| 2d | vector $cast widen / narrow, two-register forms ($dot: -apara-dot-wide exists, $abs, $v), $slice lane reads | - | DEFERRED to after P1c (owner review): needs the v2i64-pair design for widening |

## 2a  cttz crash fix
Cause: LLVM expands an i32 / i64 count-trailing-zeros through a 32 / 64-entry constant lookup table (de Bruijn,
TargetLowering::expandCTTZ -> CTTZTableLookup) because APARA has no popcount instruction; APARA cannot address a
constant pool -> "LLVM ERROR: Cannot select ConstantPool". Any program with cttz on 32 / 64 bits failed to compile.
Fix (APARAISelLowering.cpp, cttzNoTable, a DAG combine before type legalization): only i32 / i64 cttz are rewritten
as ctpop(~x & (x - 1)); popcount is expanded as before. i8 / i16 untouched (LLVM's narrow expansion, no table).
Two earlier tries, both REVERTED (kept in the archive, numbers below):
| try | idea | result |
|---|---|---|
| 1 | CTPOP "Custom" (same expansion) so LLVM avoids the table | every narrow popcount widened to 64 bits: ctpop i8 10 -> 33, ctlz i32 55 -> 66, price 4 -> 2 (wrong direction); cttz i32 still crashed |
| 2 | CTTZ "Custom" on i64 | crash gone, but i8 / i16 cttz 17 / 23 -> 47: "Custom" on i64 switches off LLVM's early narrow expansion (LegalizeIntegerTypes.cpp PromoteIntRes_CTTZ) |
| 3 (kept) | combine on i32 / i64 cttz only | only the 2 crashing rows change: cttz i32 CRASH -> 33, i64 CRASH -> 46; all other 289 rows identical |
Value test: price/tests/val_P1b2.c (cttz on all 32 / 64 bit positions + 0; 24 cttz calls reach the machine, checked
in m.ll) -> PASS against gcc (run_base). Note: cttz now emits 33 / 46 instructions while TTI says 10 -> price too low
(2c).

## 2b  $vreduce + for one-register vector sums (-apara-vreduce)
Cause: TTI::shouldExpandReduction kept only $dot trees; every other llvm.vector.reduce.add was broken into shuffles +
adds before instruction selection (ExpandReductions) -> 16 / 11 / 6 instructions for 8 x i8 / 4 x i16 / 2 x i32, and
BasicTTI priced it 414 / 125 / 30 -> the vectorizer and SLP refused every lane sum.
Change (opt-in -apara-vreduce, APARATargetMachine.cpp):
- APARATargetTransformInfo.h: shouldExpandReduction keeps add reductions of one-register integer vectors;
  getArithmeticReductionCost(Add, one-register vector) = 1.
- APARAISelLowering.cpp vreduceFromReduce: VECREDUCE_ADD of v8i8 / v4i16 / v2i32 -> llvm.apara.vreduce.add.vi8 / vi16 /
  vi32 (the macro-layer instruction, selected by APARAMacroInstrs.td) + truncate. Signed lane forms only: the low bits
  of the 64-bit sum equal the wrapping sum of any width, so the held question about unsigned $vreduce sign-extension
  does not matter here.
Measured (ops table, BENCH_FLAGS=-apara-vreduce): only these 3 rows change:
| operation | TTI before -> after | emitted before -> after | ISA ideal |
|---|---|---|---|
| reduce add 8 x i8 | 414 -> 1 | 16 -> 1 | 1 |
| reduce add 4 x i16 | 125 -> 1 | 11 -> 1 | 1 |
| reduce add 2 x i32 | 30 -> 1 | 6 -> 1 | 1 |
Value test: val_P1b2.c with -mllvm -apara-vreduce -> PASS against gcc; 16 $vreduce in the machine code (18 reductions in
the IR); ticks 405 -> 374 on this test.
Not yet: effect on real programs (P1c), 10/10/30, 855 gate -> stays opt-in.

## 2c  Price table from the measured counts (-apara-price-table)
Idea: every price = what the back end really emits, measured (bench_ops.py) and GENERATED into C++ -- nothing typed by
hand. The old opt-in -apara-calib-costs held the same kind of measured numbers for a few scalar operations (ctpop
10 / 16 / 26 / 40, i64 max / min, abs) and they equal today's measurements; 2c generalises it.
- price/gen_price_table.py: ops.tsv (EMIT column) -> llvm/lib/Target/APARA/APARAPriceTable.inc, 214 entries,
  key "kind:op:type[:type2]": arith (vector + - * & | ^ << >>), intr (abs, smax, smin, umax, umin, ctpop, ctlz, cttz,
  bitreverse), red (vector reduce add / or / and / xor / max / min), cast (vector sext / zext / trunc), splat, insert,
  extract, build (a whole vector from scalars). Source table: price/runs/ops_P1b2a/ops.tsv (back end with 2a).
- APARATargetTransformInfo.h aparaPrice(): StringMap lookup; used in getVectorInstrCost, getShuffleCost (broadcast),
  getArithmeticInstrCost (vector), getCastInstrCost (vector), getIntrinsicInstrCost, getArithmeticReductionCost,
  getMinMaxReductionCost (new), getScalarizationOverhead (new: whole-vector build). Exact hooks keep priority ($dot,
  $vreduce, vector shift by a constant = multiply). Rule added: a value put into lane 0 of an empty vector costs 0
  (lane 0 = the register's low bits) -- without it a splat was priced 24 (14 + 10) vs 10 emitted.
Measured (291 operations, TTI within 50 % of emitted):
| build | agreeing | emitted code changed |
|---|---|---|
| before (2a only) | 148 / 291 | - |
| -apara-price-table | 283 / 291 | 0 (prices only) |
| -apara-price-table -apara-vreduce | 283 / 291 | 3 reductions -> $vreduce + |
| default (switches off) | identical to before | 0 |
Left (8): build_* rows (the benchmark writes a build as single inserts priced one by one; SLP's gather question uses the
new getScalarizationOverhead = 10 / 6 / 4), multiply-add of 16 x i8 (two-register $dot, 2d), i64 compare + select (two
IR instructions; -apara-calib-costs prices the compare 5), 2 load rows (benchmark baseline artefact).
Before -> after examples: reduce smax 8 x i8 1,131 -> 24; abs 8 x i8 241 -> 1; splat 8 x i8 129 -> 10; shl 8 x i8 168 ->
36; sext 8 x i8 -> 8 x i32 1 -> 23; ctpop i32 4 -> 26; ctlz i32 10 -> 55; cttz i64 10 -> 46; bitreverse i64 10 -> 60.
Not yet: the effect on real programs (P1c). A price change moves vectorizer / SLP / unroll decisions everywhere ->
opt-in until P1c + 10/10/30 + 855 gate.

## Checks
- ops table re-run after each change: price/runs/ops_P1b2a (2a), ops_P1b2b (2a + -apara-vreduce); diff vs ops_20261205
  printed in the session; 0 crashes now (was 2).
- Value tests PASS (gcc oracle compares every global). First version of the test had signed-overflow UB (oracle refused,
  B43) -> fixed to unsigned arithmetic (archive val_P1b2.c.v1_ub).

## Decisions + owner rules
- Integer only; ISA untouched (existing $vreduce instruction); no program used for the decision.
- 2a is a crash fix: always on. 2b is a new optimization: opt-in until P1c + 10/10/30 + 855 gate (default-flip rule).

## Open
- cttz / ctpop / ctlz / bitreverse emit 26-60 instructions; TTI says 2-10 (too low) -> 2c (price) and Part 2 (APARA
  lowering from lane ops).
- $vreduce max / min (held: correctness question) not used.

## Files
- llvm/lib/Target/APARA/APARAISelLowering.cpp (cttzNoTable, vreduceFromReduce), APARATargetTransformInfo.h
  (shouldExpandReduction, getArithmeticReductionCost, isOneRegIntVector), APARATargetMachine.cpp (-apara-vreduce)
- price/gen_price_table.py, llvm/lib/Target/APARA/APARAPriceTable.inc (generated), price/runs/ops_P1b2c_{default,table,both}
- price/bench_ops.py (BENCH_FLAGS), price/runs/ops_P1b2a, ops_P1b2b; price/tests/val_P1b2.c, run_base, run_vreduce
- archive (~/llvm_src/archive_apara): *.pre_P1b2 (sources before), ops_P1b2a_ctpopcustom_reverted,
  ops_P1b2b_with_ctpopcustom, ops_P1b2a/b_cttz_all_widths, ops_P1b2a/b_knownbits_noeffect, val_run_*_ub
