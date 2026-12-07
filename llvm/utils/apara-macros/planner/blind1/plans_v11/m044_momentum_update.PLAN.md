# APARA planner v1 plan: m044_momentum_update.c

nearest hand programs (APARA hand code): dm006_attn_scores, dg000_shell_sort, h037_avgpool_ceil_3x3s2

removed (program has no work for them): dot

| family | probability | building block |
|---|---|---|
| wide_load | 0.67 | B1 word / wide loads |
| vector_arith | 0.55 | B12 lane $v (+ $replicate) |
| vreduce | 0.55 | B11 $vreduce on word lanes |
| cmov | 0.50 | B6 $cmov instead of branches |

| reshaping | triggered by (compile-1 signals / loop headers) |
|---|---|
| B3 independent copies / chain split / split accumulators | S-RMW at line 23 |
| B4 exact reciprocal (or B5 table) | S-DIV at line 23 |

## candidates to build and measure (7; judge: simulator, check2 big-endian; keep the fastest)
1. B1 wide_load + B12 vector_arith + B11 vreduce + B6 cmov + B3 independent copies / chain split / split accumulators + B4 exact reciprocal
2. B1 wide_load + B12 vector_arith + B11 vreduce + B3 independent copies / chain split / split accumulators + B4 exact reciprocal
3. B1 wide_load + B12 vector_arith + B6 cmov + B3 independent copies / chain split / split accumulators + B4 exact reciprocal
4. B1 wide_load + B11 vreduce + B6 cmov + B3 independent copies / chain split / split accumulators + B4 exact reciprocal
5. B12 vector_arith + B11 vreduce + B6 cmov + B3 independent copies / chain split / split accumulators + B4 exact reciprocal
6. B1 wide_load + B12 vector_arith + B11 vreduce + B6 cmov + B4 exact reciprocal
7. B1 wide_load + B12 vector_arith + B11 vreduce + B6 cmov + B3 independent copies / chain split / split accumulators

notes (APARA measurements): pieces can hurt when added (B6 $cmov, word $slice, $dot vs lanes), so every candidate is measured; apply the pieces to every hot loop.
