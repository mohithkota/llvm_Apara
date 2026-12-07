# compile-1 report: dg009_bit_ops.c  kernel lines 23-62  kernel ticks 3719  (outside any loop: 7)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 26 `for (int32_t k = 0; k < N / 2; k++) {` | 26-60 | 99.8 % | 3,712 | 512 | 1,408 | no | yes |  |  | - |
