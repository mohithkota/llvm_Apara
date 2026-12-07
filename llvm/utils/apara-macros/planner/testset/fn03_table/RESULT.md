# fn03_table  (metric: total ticks)

| candidate | blocks | families in machine code / source | types | correct | ticks | IPB |
|---|---|---|---|---|---|---|
| c1 **BEST** | ? | - | - | yes | 7 | 2.86 |
| f1_direct | B10 | - | - | yes | 7 | 2.86 |
| f2_unrolled_table | B10 | - | - | yes | 7 | 2.86 |
| f3_inline_arith | B10 | - | - | yes | 7 | 2.86 |
| f4_cmov_min | B6 | $cmov | - | yes | 8 | 2.75 |
| f5_const_B18 | B18 | - | - | yes | 7 | 2.86 |

Best: c1 (7 vs c1 7, x1.00). Families added over c1: []

Within 5%: ['c1', 'f1_direct', 'f2_unrolled_table', 'f3_inline_arith', 'f5_const_B18']
