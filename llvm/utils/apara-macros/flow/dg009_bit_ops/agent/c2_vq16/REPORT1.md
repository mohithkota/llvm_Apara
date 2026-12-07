# compile-1 report: dg009_bit_ops.c  kernel lines 23-349  kernel ticks 1336  (outside any loop: 6)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 25 `for (int32_t k = 0; k < N / 2; k += 16) ` | 25-346 | 99.6 % | 1,330 | 640 | 896 | no | yes |  |  | value that could not be identified as reduction is used outside the loop |
