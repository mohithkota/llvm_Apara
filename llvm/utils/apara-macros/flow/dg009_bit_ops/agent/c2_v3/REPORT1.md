# compile-1 report: dg009_bit_ops.c  kernel lines 23-63  kernel ticks 3846  (outside any loop: 6)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 26 `for (int32_t k = 0; k < N / 2; k++) {` | 26-61 | 99.8 % | 3,840 | 512 | 896 | no | yes |  |  | - |
