# compile-1 report: dg009_bit_ops.c  kernel lines 23-109  kernel ticks 1253  (outside any loop: 5)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 25 `for (int32_t k = 0; k < N / 2; k += 4) {` | 25-106 | 99.6 % | 1,248 | 640 | 576 | no | yes |  |  | value that could not be identified as reduction is used outside the loop |
