# PLAN (before any compile) -- h052_softmax_int, report = c1/DIAG1.md + REPORT1.md
Original kernel: 2,275 ticks, IPB 3.70.

## Loop line 23 (div/normalise loop, 37.4 %, 850 ticks)
- S-DIV (5 sdiv by the same loop-invariant `sum`) -> replace by ONE division per row + reciprocal multiply.
  Proof: sum in [65536, 655360], n=e*255+sum/2 < 2^25; M=floor((2^32-1)/sum); t=(n*M)>>32 in {q-1,q}; one compare fix-up -> exact.
  (report gave the hint "reciprocal multiply, prove exact for the whole input range"; the proof/range analysis is mine.)
- S-BOUND count (17.6 instr/iter) -> stop recomputing d/base/e: they were computed in loop 18 already; compute e[j] once, keep in
  registers (full unroll of the 10-element row), loop 23 then only does mul/shift/fixup/store.
- S-BRANCH (1 branch) -> the fix-up `t += (r >= sum)` is branch-free (compare result added). No $cmov macro needed.
- S-NARROW (5 i8 loads) -> load each x byte ONCE per row and reuse in both phases (NOT a word load: row start is not 8-aligned).

## Loop line 18 (exp + sum, 36.3 %, 825 ticks)
- S-BOUND serial (3.3 ticks/iter vs 0.9) -> independence: full unroll with 10 independent e[j] chains and a TREE sum
  (e0+e1)+(e2+e3)... instead of a serial accumulator.

## Loop line 15 (max, 12.1 %, 275 ticks)
- S-IDIOM smax x9 + S-NARROW 9 i8 loads -> word load + $vreduce max: row r starts at byte 10r (not 8-aligned; g_x at 1024 aligned),
  so build the first 8 row bytes with a funnel of two aligned words: A=(w0<<s)|((w1>>1)>>(63-s)), s=8*(10r&7);
  mx = max(ap_vreduce_max_vi8(A), g_x[10r+8], g_x[10r+9]). 2 word loads + ~6 ALU + 1 vreduce replace 8 smax (16 instr).
  (funnel/alignment trick: NOT FROM REPORT)

## Loop line 13 (row loop, 14.3 %, 13 ticks/iter vs bound 1)
- S-BOUND serial x13 -> rows are independent; body now large with independent chains, left as a rolled loop (code size, 4096 words).
  Not unrolling the row loop: NOT FROM REPORT (decision on code size).

## NOT FROM REPORT
- exact reciprocal bound proof and 64-bit multiply choice; funnel word load; keeping the row loop rolled; no $dot/$cmov used
  (no dot-product pattern here; select not needed).
## Prediction
Per row ~230 instr at IPB ~5 -> ~45 ticks + one divide latency -> predicted kernel ~1,300 ticks (range 1,000-1,700).
