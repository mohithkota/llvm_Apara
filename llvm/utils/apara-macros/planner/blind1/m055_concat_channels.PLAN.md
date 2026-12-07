# APARA planner v1 plan: m055_concat_channels.c

nearest hand programs (APARA hand code): h091_union_find, h092_bigint_mul, h031_conv2d_5x5_reflect

| family | probability | building block |
|---|---|---|
| dot | 0.63 | B13 $dot/$accumulate + B1 word windows (+ B2 load once; rearranged copies when read by column = rewrite.py R1c) |
| vector_arith | 0.55 | B12 lane $v (+ $replicate) |
| wide_load | 0.55 | B1 word / wide loads |
| cmov | 0.50 | B6 $cmov instead of branches |
| pack | 0.31 | B1 $pack windows across words |

| reshaping | triggered by (compile-1 signals / loop headers) |
|---|---|
| B3 independent copies / chain split / split accumulators | S-REDUCE at line 65; S-BOUND serial at line 69; S-REDUCE at line 69 |
| B8 fuse loops over the same range (+ B2 load once) | loops at lines [65, 56, 69] share the range < HW |

## candidates to build and measure (8; judge: simulator, check2 big-endian; keep the fastest)
1. B13 dot + B1 wide_load + B6 cmov + B8 fuse loops over the same range + B3 independent copies / chain split / split accumulators
2. B12 vector_arith + B1 wide_load + B6 cmov + B8 fuse loops over the same range + B3 independent copies / chain split / split accumulators
3. B13 dot + B1 wide_load + B8 fuse loops over the same range + B3 independent copies / chain split / split accumulators
4. B13 dot + B6 cmov + B8 fuse loops over the same range + B3 independent copies / chain split / split accumulators
5. B1 wide_load + B6 cmov + B8 fuse loops over the same range + B3 independent copies / chain split / split accumulators
6. B13 dot + B1 wide_load + B6 cmov + B3 independent copies / chain split / split accumulators
7. B13 dot + B1 wide_load + B6 cmov + B8 fuse loops over the same range
8. B12 vector_arith + B1 wide_load + B8 fuse loops over the same range + B3 independent copies / chain split / split accumulators

notes (APARA measurements): pieces can hurt when added (B6 $cmov, word $slice, $dot vs lanes), so every candidate is measured; apply the pieces to every hot loop.
