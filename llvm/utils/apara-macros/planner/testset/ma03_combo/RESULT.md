# ma03_combo  (metric: total ticks)

| candidate | blocks | families in machine code / source | types | correct | ticks | IPB |
|---|---|---|---|---|---|---|
| c1 | ? | - | - | yes | 79 | 2.16 |
| v1_unroll_loop | B10 (FAILED: simulator abort, RAS full) | - | - | NO | None | - |
| v2_fixed_arity **BEST** | B10 | - | - | yes | 7 | 2.86 |
| v3_const_B18 | B18 | - | - | yes | 7 | 2.86 |
| v4_inline_arith | B10 | - | - | yes | 7 | 2.86 |

Best: v2_fixed_arity (7 vs c1 79, x11.29). Families added over c1: []

Within 5%: ['v2_fixed_arity', 'v3_const_B18', 'v4_inline_arith']
