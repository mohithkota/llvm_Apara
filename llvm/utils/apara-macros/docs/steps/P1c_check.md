# P1c  Check: do the corrected prices make the existing passes use APARA's lanes on real programs?
- Date: 2026-12-05. Branch: ~/llvm_src apara-c-macros-20261205 (uncommitted). Build of P1b-2 (cttz fix on; switches
  -apara-vreduce and -apara-price-table opt-in). Compiles: flow/compile.sh (production flags of the scorecard) + XFLAGS.
- Goal: with -apara-vreduce and / or -apara-price-table, do the loop vectorizer / SLP stop refusing; are programs
  faster; still correct?
- Programs: the 5 studied today (dm001, dg001, dg009, h052, dg003), then the 20 scorecard programs (HIL testdata set 1).

## Method
- Configurations: c1 = production (compile 1); vr = +vreduce; pt = +price-table; both; tt = +vectorizer-min-trip-count=2
  (LLVM's tiny-trip-count threshold, 16 by default, never tested on APARA); all = both + tt.
- Per run: check2.py (correct = PASS + gcc golden values identical to c1), kernel2.py (kernel ticks / IPB), kernel-line
  remarks of loop-vectorize / slp-vectorizer, counts of $vreduce / $dot / $v in m.mcode, byte comparison of m.mcode.
- LLVM's own decision trace: clang -mllvm -debug-only=loop-vectorize.
- Scripts / outputs: flow/P1c/collect.sh, P1c_table.tsv; flow/P1c/{vr,pt,both,tt,all}/<prog>/; flow/P1c/sc20/{base,new,vr,pt}/.

## Results
### 5 studied programs (P1c_table.tsv): every run CORRECT
| program | c1 | vr | pt | both | tt | all |
|---|---|---|---|---|---|---|
| dm001 | 2,879 | 2,879 | 2,879 | 2,879 | 3,382 (1 loop vectorized, slower) | 2,879 |
| dg001 | 13,053 | = | = | = | = | = |
| dg009 | 3,652 | = | = | = | = | = |
| h052 | 2,275 | = | = | = | = | = |
| dg003 | 3,138 | = | = | = | = | = |
Machine code byte-identical to c1 for vr / pt / both in all 5.
Why (LLVM's decision trace):
1. Loops with fewer than 16 iterations (h052: 10, dm001: 14 / 16): LLVM refuses a scalar tail, so it would mask every
   memory access; APARA has no masked load -> LLVM's built-in penalty 3,000,000 per load (useEmulatedMaskMemRefHack).
   No price correction can win against it.
2. With the threshold lowered (tt) the vectorizer still refuses h052 -- correctly now: 8 lanes cost 80 per element vs
   18 scalar (32-bit lanes, variable shifts, a divide: APARA lanes have no shift and no divide).
3. dm001 with tt alone vectorizes one loop and gets 17 % slower; with the corrected prices (all) it does not -> the
   honest prices prevented a bad decision.
4. These 5 programs' gains (blind agents) come from restructuring (windows + $pack, independent copies, reciprocal,
   tables, interleaving), not from loops the vectorizer can take.

### 20 scorecard programs, base vs both switches: 3 of 20 changed, every run CORRECT
| program | base | both | which switch | cause |
|---|---|---|---|---|
| h010 GEMM i8 | 3,471 | 8,333 (x2.40 slower) | price table | inner loop now vectorized 8 wide: the column of g_b is gathered byte by byte and built THROUGH THE STACK (stack stores 30 -> 194, stack loads 33 -> 204; executed instructions 22,126 -> 46,657) |
| dm009 embed bag | 2,324 | 3,154 (x1.36 slower) | price table | a loop the base vectorizes 4 wide is now refused ("not beneficial") |
| h092 bigint | 2,528 | 2,528 | - | code changed, ticks equal |
-apara-vreduce alone: no change in any of the 20 (no one-register add reduction reaches instruction selection there).

## Findings
1. -apara-vreduce is correct and cheap but fires on none of these 25 programs. Keep opt-in; it needs vectorized sums to
   exist first.
2. -apara-price-table is HARMFUL as built: 2 of 20 programs slower (x2.40, x1.36), 0 faster. Keep OFF.
3. The flaw is the method, not one number: prices measured operation by operation in isolation do not add up to the
   cost of the combination the back end really produces. Example: "build a vector from 8 bytes" costs 10 alone, but in
   h010's loop (with widening + split + $dot) the same build goes through the stack and doubles the executed
   instructions. Also an instruction COUNT is not ticks: h010's scalar loop has IPB 6.37 (independent work); the
   vector version adds memory round trips that serialise.
4. My mistake on the way: I first blamed the benchmark (2 alternating input values in the build test). Fixed the test
   (8 distinct inputs): the price stayed 10 -- the number was right, my explanation was wrong. Real cause = finding 3.
5. Owner rule "combination cost is CALCULATED by the compiler" needs more than a sum of single prices: it must see how
   the back end legalises the combination (splits, stack round trips) and the dependence chain -- or measure.

## Decisions
- Both switches stay off. cttz fix (P1b-2a) stays on (bug fix, correct).
- The price table is not deleted (kept opt-in, documented as harmful) -- archive rule; history for later attempts.

## Open / next (for owner review)
- Option A: cost the CANDIDATE, not the operations -- compile both versions of a hot loop (scalar vs vector) and keep
  the faster (the measured best-of that worked before: DEV -23.5 %), limited to loops the report flags.
- Option B: price table measured IN CONTEXT (operations inside small loops, with the legalisation they really get).
- Option C: go to Part 2 (missing tools: restructuring) -- where the measured gains of today are.
- Not covered: 10/10/30, 855 gate (nothing is being flipped).

## Files
- flow/P1c/collect.sh, P1c_table.tsv, {vr,pt,both,tt,all}/, sc20/{base,new,vr,pt}/
- price/bench_ops.py (build test with distinct inputs), price/runs/ops_P1b2a (re-measured; only build rows changed: none)
- archive: bench_ops.py.v2_build_2values, ops_P1b2a_build2values, ops_P1b2a_parse_error
