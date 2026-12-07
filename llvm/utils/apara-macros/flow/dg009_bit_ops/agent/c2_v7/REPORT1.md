# compile-1 report: dg009_bit_ops.c  kernel lines 23-199  kernel ticks 1271  (outside any loop: 7)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 25 `for (int32_t k = 0; k < N / 2; k += 8) {` | 25-196 | 99.4 % | 1,264 | 528 | 640 | no | yes |  |  | value that could not be identified as reduction is used outside the loop |
