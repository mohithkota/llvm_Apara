# compile-1 report: dg009_bit_ops.c  kernel lines 23-141  kernel ticks 1991  (outside any loop: 7)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 25 `for (int32_t k = 0; k < N / 2; k += 4) {` | 25-138 | 99.6 % | 1,984 | 512 | 1,280 | no | yes |  |  | - |
