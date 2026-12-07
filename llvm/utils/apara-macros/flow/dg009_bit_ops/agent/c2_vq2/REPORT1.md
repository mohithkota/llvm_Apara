# compile-1 report: dg009_bit_ops.c  kernel lines 23-69  kernel ticks 2117  (outside any loop: 5)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 25 `for (int32_t k = 0; k < N / 2; k += 2) {` | 25-66 | 99.8 % | 2,112 | 640 | 64 | no | yes |  |  | value that could not be identified as reduction is used outside the loop |
