# Macro fix verification set (2026-12-06) -- 54 programs, each with both fixes OFF and ON
Prediction (written before running): vcast programs crash off / PASS on; memory programs PASS both ways, on never
slower; plain C (N*) image identical.

Run 2 (after SDNPMemOperand in IntrinsicsAPARA.td; run 1 archived in ~/llvm_src/archive_apara/macro_fix_set_gen1/run1):
- vcast fix: 26 programs crash OFF -> PASS ON (12 Fvc, Fmm13, 13 blind).
- memory fix: every program that passes OFF also passes ON (simulator = gcc reference), ON never slower:
  Fmm09 x0.847, Fmm10 x0.864, Fmm02/03 overlap x0.918, Fmm00 x0.960, blind x0.897..x0.977; order-critical cases
  (store-then-load same word, byte/half store then word load, C store + macro load, overlapping shifts, maybe-alias
  pointers) all PASS.
- must not fire: 8 plain C programs identical image ON/OFF.
- pre-existing, same ON and OFF (not caused by the fixes): ap_ld_u128/ap_st_u128 crash (SplitVectorResult, same family
  as vcast); ldpi programs FAIL (WIDE_ALIGN).
Verdict: both fixes correct on this set and never worse; defaults stay ON. Open: u128 crash, ldpi WIDE_ALIGN.
