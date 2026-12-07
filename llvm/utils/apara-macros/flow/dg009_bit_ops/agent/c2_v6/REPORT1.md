# compile-1 report: dg009_bit_ops.c  kernel lines 23-205  kernel ticks 1335  (outside any loop: 7)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 25 `for (int32_t k = 0; k < N / 2; k += 8) {` | 25-202 | 99.5 % | 1,328 | 512 | 704 | no | yes |  |  | - |
