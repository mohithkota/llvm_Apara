# RESULT h052_softmax_int (report-only test)
| | kernel ticks | IPB | instr (kernel) |
|---|---|---|---|
| compile 1 (original) | 2,275 | 3.70 | - |
| v1 (mine, 1 compile) | 1,475 (x1.54) | 4.83 | 7,125 (~285/row) |
CORRECT: yes (PASS_WITH_SKIPS, gcc golden identical). v2 not needed. Predicted ~1,300 (range 1,000-1,700): measured 1,475 (inside range, 13 % above point estimate). Spills=8.
Static mix (whole program, from m.mcode): 1 $vreduce max, 57 $ld, 66 $cast, no $dot/$pack/$cmov/$slice (none fit: no dot pattern, rows unaligned).

## Decisions and origin
| decision | from report? |
|---|---|
| one divide per row + reciprocal multiply + 1 fix-up (replaces 5 sdiv/iter) | YES (S-DIV hint); exactness proof / 64-bit mul choice mine |
| compute e[j] once and reuse in phase 3 (drop recompute) | partly (S-BOUND count 17.6 instr); the redundancy itself I found in the C |
| full unroll + tree sum (independent chains) | YES (S-BOUND serial -> independence) |
| branch-free fix-up via compare-add | YES (S-BRANCH) |
| max via funnel word load + ap_vreduce_max_vi8 | partly (S-IDIOM/S-NARROW said lane ops); funnel for unaligned rows NOT FROM REPORT (needed m.layout.json: g_x at 1024, stride 10) |
| row loop left rolled | NOT FROM REPORT |

## Signals
USEFUL: S-DIV (largest single win; named the fix), S-BOUND serial (-> tree/unroll), per-loop tick shares (told where to spend effort), S-IDIOM smax -> vreduce.
MISSING: (1) row alignment: the report never says rows start at 10r, not 8-aligned, so word loads/vreduce need a funnel; (2) cost of a divide in ticks/slots (no way to know if 1 div/row is cheap enough); (3) redundancy across loops (loops 18 and 23 recompute the same e) -- report is per-loop only; (4) no hint on register pressure (8 spills in v1, 10 live e values + temps); (5) which of vreduce/word-loads actually pays when only 10 elements per row.
MISLEADING: S-NARROW "word load + $slice/$dot" is nearly inapplicable here (unaligned 10-byte rows); "vectorized: no" / "failed: yes" columns suggest vectorization is the lever, but the gain came from scalar restructuring (division, redundancy, independence).
