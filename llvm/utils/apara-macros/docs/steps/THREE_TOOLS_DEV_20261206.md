# Why the compiler does not do lanes / word windows / chain splits -- dev set m055, m044, m047 (2026-12-06)
Method: LLVM's own decision trace (clang -mllvm -debug-only=loop-vectorize), APARALoopCost, REPORT1 remarks.

| mechanism | m055 concat+mix | m044 momentum | m047 saturate |
|---|---|---|---|
| lanes (LoopVectorizer) | refused: rows start at odd word offsets, misaligned <4 x i16> load priced 10 | refused CORRECTLY: needs /8 /16 %11 smin/smax; APARA lanes have no shift / divide / min-max (VF4 120 vs 104) | refused: counters Sat16++/Sat8++ in if/else = "unidentified PHI"; also /64 /256 (no lane divide), VF4 247 vs 31 |
| word windows | same misaligned-load issue (copy loops) | n/a | n/a |
| chain splits (AccumPlan) | n/a | interleave already, pressure 40 spills; k=1 x1.94 worse | counters not a recognised reduction |

Fix tried (general, behind switches, DEFAULT OFF):
- -apara-misaligned-vload: APARAWordGather.cpp APARAMisalignedVLoad: misaligned one-word vector loads from globals ->
  two aligned words + fshl (safety: APARAAsmPrinter places every global at 8-byte boundaries, next at alignTo(end, 8)).
- -apara-misaligned-vload-cost: vectoriser prices that form at 5 instead of 10.
Dev result (all CORRECT): m044, m047 identical image. m055: both switches 705 -> 754 (mix loop now vectorised with
32-bit lanes: N=107, pressure 35, spills; copy loops faster 164/172 -> 147/143); rewrite only 705 -> 755 (copy loops
164/172 -> 204/182: runtime offset recomputed inside the loop). FAILS never-worse -> not verified further, stays off.

Lessons:
1. The hand win on m055 came from 16-bit lanes legal only by a VALUE-RANGE proof of the inputs (init code); the
   compiler must use 32-bit lanes for general inputs -> its refusal was nearly right. Narrowing by range proof is
   program-input specific (no-program-bias rule): not built.
2. m044: the vectoriser is right; remaining loss = spills of the interleaved scalar loop (pressure 40); the plan-pass
   knobs do not fix it (search1).
3. Open, if pursued: compute the misaligned offset once per loop (SCEV step multiple of 8 -> loop-invariant r);
   m047-type conditional counters (if-convert to select so LV sees a reduction) -- but its divides keep lanes unprofitable.

## Dev matrix (planner/blind1/matrix/TABLE.md; current binary; every cell CORRECT and APARA-aligned)
New tool: flow/align_audit.py = every executed load / store aligned to its size (size from the instruction type in the
build's own m.aligned.mcode, address from the simulator RunLog; self-check: log ld/st kind must equal the mapped
instruction). First version mis-counted bundle slots (skipped lines starting with `/`) -> FALSE "misaligned" results on
forced-lane builds; fixed (every line between `||` and `;` = one slot) in align_audit.py AND t1/wide_align_check.py;
real 16-byte counts unchanged (111/115/12/80), fake misaligned load still caught. Simulator is lenient on alignment:
the audit is the APARA-rule check, not the simulator.

| mechanism (role played) | m055 705 | m047 12,611 | m044 22,071 | verdict |
|---|---|---|---|---|
| lanes forced (-force-vector-width=4) | 863 | 14,836 | 42,854 | LoopVectorizer refusals CORRECT on all 3 |
| word windows (-apara-misaligned-vload, hoisted r) | 755 | = | = | worse; stays OFF |
| + vectoriser price (-apara-misaligned-vload-cost) | 754 | = | = | worse; stays OFF |
| chain split caps (accum-plan-max 4/2/1) | 685 / 717 / 875 | = | = / = / 42,714 | k4 gain only via SETUP loops (k8 there; kernel mix loop k2, model 4.6 vs measured 3.0 bundles/pixel) -> layout effect, not a decision gain |
| no interleave (-force-vector-interleave=1) | 875 | 12,576 | 42,714 | interleaving helps |
| byte gathers / $dot | = | = | = | nothing to act on |
Conclusion: on the 3 dev programs the existing mechanisms decide correctly under APARA rules. The only measured win
(m055 hand 524) needs 16-bit lanes legal only by an input-range proof (program-specific). m044 / m047: no mechanism or
hand version beat compile 1. APARALoopCost "SPILL" (pressure estimate 40) is an estimate: m044's loop had 0 spill ld/st.
