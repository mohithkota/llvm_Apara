# RESULT .

| candidate | blocks | families in machine code | types | correct | kernel ticks | IPB |
|---|---|---|---|---|---|---|
| c1 | compile 1 (inlined original) | $dot, $cmov | as source | CORRECT (baseline) | 1,195 | 3.04 |
| A1 | B2 load once + B3/B10 scalar restructure of the reference loop (nested r/w, no div/mod, d0..d5 hoisted) | $dot, $cmov | u64 scalar products | yes | 465 | 4.21 |
| A2 | B13 $dot/$accumulate + B1 word windows for the reference loop (reuses packed word copies), nested r/w | $dot, $cmov | vu16 dot lanes | yes | 434 | 4.23 |
| A3 | B10 full unroll of the compute w-loop (instead of unroll_count 4) | $dot, $cmov | vu16 dot lanes | yes | 1,062 | 3.20 |
| A4 | A3 + A1 (full unroll + scalar reference restructure) | $dot, $cmov | vu16 dot, u64 scalar | yes | 400 | 6.12 |
| A5 **BEST** | A3 + A2 (full unroll + $dot reference, B13 on both loops) | $dot, $cmov | vu16 dot lanes | yes | 344 | 5.09 |
| A6 | A5 + B3 independent copies: checksum chain split per row with constant powers of 13 | $dot, $cmov | vu16 dot, u32 | yes | 357 | 5.10 |

c1 kernel ticks 1,195; best A5 344 (x3.47); families added over c1: []

Planner comparison: planner top-3 built as far as legal = A2 434 ticks; best A5 344; gap 26.2 %. top3_hit = false (strict: best not within 5 % of the best top-3-family-only build). c1 already had $dot in the compute loop; 64 % of kernel was the scalar reference loop (div/mod idx). top-3 (dot+wide_load) realised as A2 434; best adds B10 unroll
