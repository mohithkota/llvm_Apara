# APARA planner v1 plan: m047_sat_int16.c

nearest hand programs (APARA hand code): h052_softmax_int, h047_lstm_cell_q7, h091_union_find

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
| B3 independent copies / chain split / split accumulators | S-BOUND serial at line 71; S-REDUCE at line 71 |
| B5 table of the function | S-SMALLDOM at line 71 |
| B4 exact reciprocal (or B5 table) | S-DIV at line 65 |
| B8 fuse loops over the same range (+ B2 load once) | loops at lines [71, 65] share the range < N |

## candidates to build and measure (8; judge: simulator, check2 big-endian; keep the fastest)
1. B6 cmov + B12 vector_arith + B11 vreduce + B1 wide_load + B7 slice + B8 fuse loops over the same range + B3 independent copies / chain split / split accumulators + B4 exact reciprocal + B5 table of the function
2. B6 cmov + B12 vector_arith + B11 vreduce + B1 wide_load + B8 fuse loops over the same range + B3 independent copies / chain split / split accumulators + B4 exact reciprocal + B5 table of the function
3. B6 cmov + B12 vector_arith + B11 vreduce + B7 slice + B8 fuse loops over the same range + B3 independent copies / chain split / split accumulators + B4 exact reciprocal + B5 table of the function
4. B6 cmov + B12 vector_arith + B1 wide_load + B7 slice + B8 fuse loops over the same range + B3 independent copies / chain split / split accumulators + B4 exact reciprocal + B5 table of the function
5. B6 cmov + B11 vreduce + B1 wide_load + B7 slice + B8 fuse loops over the same range + B3 independent copies / chain split / split accumulators + B4 exact reciprocal + B5 table of the function
6. B12 vector_arith + B11 vreduce + B1 wide_load + B7 slice + B8 fuse loops over the same range + B3 independent copies / chain split / split accumulators + B4 exact reciprocal + B5 table of the function
7. B6 cmov + B12 vector_arith + B11 vreduce + B1 wide_load + B7 slice + B3 independent copies / chain split / split accumulators + B4 exact reciprocal + B5 table of the function
8. B6 cmov + B12 vector_arith + B11 vreduce + B1 wide_load + B7 slice + B8 fuse loops over the same range + B4 exact reciprocal + B5 table of the function

notes (APARA measurements): pieces can hurt when added (B6 $cmov, word $slice, $dot vs lanes), so every candidate is measured; apply the pieces to every hot loop.
