# APARA planner v1 plan: m047_sat_int16.c

nearest hand programs (APARA hand code): h052_softmax_int, dg008_tokenizer, h091_union_find

removed (program has no work for them): dot

| family | probability | building block |
|---|---|---|
| cmov | 1.00 | B6 $cmov instead of branches |
| vector_arith | 0.55 | B12 lane $v (+ $replicate) |
| vreduce | 0.55 | B11 $vreduce on word lanes |
| wide_load | 0.55 | B1 word / wide loads |
| slice | 0.50 | B7 word load + $slice |

| reshaping | triggered by (compile-1 signals / loop headers) |
|---|---|
| B4 exact reciprocal (or B5 table) | S-DIV at line 20 |
| B3 independent copies / chain split / split accumulators | S-REDUCE at line 20 |

## candidates to build and measure (8; judge: simulator, check2 big-endian; keep the fastest)
1. B6 cmov + B12 vector_arith + B11 vreduce + B1 wide_load + B7 slice + B3 independent copies / chain split / split accumulators + B4 exact reciprocal
2. B6 cmov + B12 vector_arith + B11 vreduce + B1 wide_load + B3 independent copies / chain split / split accumulators + B4 exact reciprocal
3. B6 cmov + B12 vector_arith + B11 vreduce + B7 slice + B3 independent copies / chain split / split accumulators + B4 exact reciprocal
4. B6 cmov + B12 vector_arith + B1 wide_load + B7 slice + B3 independent copies / chain split / split accumulators + B4 exact reciprocal
5. B6 cmov + B11 vreduce + B1 wide_load + B7 slice + B3 independent copies / chain split / split accumulators + B4 exact reciprocal
6. B12 vector_arith + B11 vreduce + B1 wide_load + B7 slice + B3 independent copies / chain split / split accumulators + B4 exact reciprocal
7. B6 cmov + B12 vector_arith + B11 vreduce + B1 wide_load + B7 slice + B4 exact reciprocal
8. B6 cmov + B12 vector_arith + B11 vreduce + B1 wide_load + B7 slice + B3 independent copies / chain split / split accumulators

notes (APARA measurements): pieces can hurt when added (B6 $cmov, word $slice, $dot vs lanes), so every candidate is measured; apply the pieces to every hot loop.
