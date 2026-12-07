# compile-1 report: dg009_bit_ops.c  kernel lines 23-179  kernel ticks 1118  (outside any loop: 5)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 25 `for (int32_t k = 0; k < N / 2; k += 8) {` | 25-176 | 99.6 % | 1,113 | 304 | 368 | no | yes |  |  | value that could not be identified as reduction is used outside the loop |
