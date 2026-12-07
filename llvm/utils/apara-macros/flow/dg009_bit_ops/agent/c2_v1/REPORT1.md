# compile-1 report: dg009_bit_ops.c  kernel lines 23-61  kernel ticks 4229  (outside any loop: 5)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 25 `for (int32_t k = 0; k < N / 2; k++) {` | 25-59 | 99.9 % | 4,224 | 512 | 640 | no | yes |  |  | - |
