# APARA planner v1 plan: g011_running_minmax_window.c

nearest hand programs (APARA hand code): h064_sortnet8, h037_avgpool_ceil_3x3s2, h052_softmax_int

removed (program has no work for them): dot, vreduce

| family | probability | building block |
|---|---|---|
| cmov | 0.66 | B6 $cmov instead of branches |
| vector_arith | 0.55 | B12 lane $v (+ $replicate) |
| wide_load | 0.55 | B1 word / wide loads |
| pack | 0.34 | B1 $pack windows across words |

| reshaping | triggered by (compile-1 signals / loop headers) |
|---|---|
| B4 exact reciprocal (or B5 table) | S-DIV at line 79 |

## candidates to build and measure (5; judge: simulator, check2 big-endian; keep the fastest)
1. B6 cmov + B12 vector_arith + B1 wide_load + B4 exact reciprocal
2. B6 cmov + B12 vector_arith + B4 exact reciprocal
3. B6 cmov + B1 wide_load + B4 exact reciprocal
4. B12 vector_arith + B1 wide_load + B4 exact reciprocal
5. B6 cmov + B12 vector_arith + B1 wide_load

notes (APARA measurements): pieces can hurt when added (B6 $cmov, word $slice, $dot vs lanes), so every candidate is measured; apply the pieces to every hot loop.
