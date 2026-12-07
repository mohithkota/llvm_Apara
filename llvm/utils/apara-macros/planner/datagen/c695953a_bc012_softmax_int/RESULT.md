# RESULT .

| candidate | blocks | families in machine code | types | correct | kernel ticks | IPB |
|---|---|---|---|---|---|---|
| c1 | compile 1 (inlined original) | $cmov | as source | CORRECT (baseline) | 8,450 | 1.64 |
| K1 | closed form of the repeated-halving loop in the reference: v >> q (v >= 0, q < 24 proven) | $cmov | i32 shift | yes | 1,841 | 2.22 |
| K2 | K1 + unsigned nd: q = nd>>4, rr = nd&15 (nd >= 0 since mx is the row max), compute and reference | $cmov | u32 shift/mask | yes | 1,626 | 2.27 |
| K3 | K1 + B4 exact reciprocal for the 255/sum divides (m = 2^48/sum + 1), compute and reference | $cmov | u64 mul/shift | yes | 1,816 | 2.37 |
| K4 | K1 + B6-style branch-free clamp: shift by min(q,31) instead of q>=24 test, compute and reference | $cmov | i32 min/shift | yes | 1,781 | 2.61 |
| K5 | K1 + K2 + K3 + K4 combined (shift closed form, unsigned div16, B4 reciprocal, min-shift) | $cmov | u32/u64 | yes | 1,381 | 2.92 |
| K6 | B4 reciprocal alone (c1 repeated-halving loop kept) | $cmov | u64 mul/shift | yes | 8,425 | 1.66 |
| K7 **BEST** | K5 + B3/B6 final loop: branch-free OR-accumulated mismatch + 4-block checksum with powers of 31 | $cmov | u32/u64 | yes | 1,019 | 4.00 |
| K8 | B3/B6 final loop alone (c1 otherwise) | $cmov | u32 | yes | 8,158 | 1.70 |
| K9 | planner top-1 legal subset: B6 $cmov (ap_cmov_lt_i32) for the two row-max loops only (vreduce/slice/dot not legal: rows start at r*11, unaligned int16) | $cmov | i32 cmov | yes | 8,480 | 1.92 |

c1 kernel ticks 8,450; best K7 1,019 (x8.29); families added over c1: []

Planner comparison: planner top-3 built as far as legal = K9 8,480 ticks; best K7 1,019; gap 732.2 %. top3_hit = false (strict: best not within 5 % of the best top-3-family-only build). top-3 families (dot/vector/vreduce/wide_load/slice/cmov) not legal on unaligned rows of 11 int16; top-1 legal subset (B6 cmov for max) = K9 8,480 (x1.00). 73 % of c1 was a data-dependent while loop; best is an algebraic closed form (not in the menu), B4 alone = x1.00
Hand inlining: c695953a_bc012_softmax_int helpers init/compute/reference inlined by hand into main (baseline); others had no helpers (a03/a07 sources already contain the earlier R1x PACK rewrite as supplied).
