# RESULT .

| candidate | blocks | families in machine code | types | correct | kernel ticks | IPB |
|---|---|---|---|---|---|---|
| c1 | compile 1 (inlined original) | $cmov | as source | CORRECT (baseline) | 5,878 | 4.78 |
| S1 | B1 word windows + B12 lane $v + B14 $abs lanes (clamp via lane trick), loops not unrolled | $cmov, lane $v, $abs lanes | vi16 lanes (4/word) | yes | 5,991 | 3.97 |
| S1u **BEST** | S1 + B10 full unroll of the word loops | $cmov, lane $v, $abs lanes | vi16 lanes (4/word) | yes | 4,030 | 5.21 |
| S2 | B2 load once: scalar sliding 3x3 window | $cmov | i32 scalar | yes | 6,004 | 4.50 |
| S3 | B10 full unroll of check-loop k (compute = c1) | $cmov | i32 scalar | yes | 5,878 | 4.78 |
| S4 | S1u + B10 unroll of check loop | $cmov, lane $v, $abs lanes | vi16 lanes | yes | 4,030 | 5.21 |
| S5 | B1 word windows (shift-built) + B13 $dot/$accumulate, scalar abs/clamp | $dot, $cmov | vi16 dot lanes | yes | 10,288 | 3.11 |
| S6 | S2 + B10 unroll of check loop | $cmov | i32 scalar | yes | 6,004 | 4.50 |

c1 kernel ticks 5,878; best S1u 4,030 (x1.46); families added over c1: ['$abs lanes', 'lane $v']

Planner comparison: planner top-3 built as far as legal = S1 5,991 ticks; best S1u 4,030; gap 48.7 %. top3_hit = false (strict: best not within 5 % of the best top-3-family-only build). planner top-3 families (B1+B12 [+B14 inside]) realised as S1 = 5,991 (x0.98, WORSE than c1); the win needs B10 full unroll (listed only under always-consider); S1u 4,030 x1.46. B13 dot (top-2) = 10,288 (x0.57)
