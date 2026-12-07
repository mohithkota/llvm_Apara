# agg_09  (metric: total ticks)

| candidate | blocks | families in machine code / source | types | correct | ticks | IPB |
|---|---|---|---|---|---|---|
| c1 | ? | - | - | yes | 14 | 4.43 |
| a1_unroll_xor | B10 | - | - | yes | 14 | 4.43 |
| a2_xor_straight | B10 | - | - | yes | 14 | 4.36 |
| a3_inline_helpers | B2 | - | - | yes | 14 | 4.43 |
| a4_const_B18 **BEST** | B18 | - | - | yes | 13 | 4.23 |

Best: a4_const_B18 (13 vs c1 14, x1.08). Families added over c1: []

Within 5%: ['a4_const_B18']
