# compile-1 report: dg009_bit_ops.c  kernel lines 23-181  kernel ticks 1077  (outside any loop: 5)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 25 `for (int32_t k = 0; k < N / 2; k += 8) {` | 25-178 | 99.5 % | 1,072 | 384 | 400 | no | yes |  |  | value that could not be identified as reduction is used outside the loop |
