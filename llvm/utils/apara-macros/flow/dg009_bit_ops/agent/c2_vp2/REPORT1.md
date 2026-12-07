# compile-1 report: dg009_bit_ops.c  kernel lines 23-85  kernel ticks 2566  (outside any loop: 6)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 25 `for (int32_t k = 0; k < N / 2; k += 2) {` | 25-82 | 99.8 % | 2,560 | 512 | 832 | no | yes |  |  | - |
