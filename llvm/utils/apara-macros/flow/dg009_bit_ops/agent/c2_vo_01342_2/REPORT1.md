# compile-1 report: dg009_bit_ops.c  kernel lines 23-176  kernel ticks 1095  (outside any loop: 39)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 25 `for (int32_t k = 0; k < N / 2; k += 8) {` | 25-170 | 96.4 % | 1,056 | 256 | 304 | no | yes |  |  | - |
| 172 `for (int32_t m = 0; m < N / 8; m++)` | 172-173 | 0.0 % | 0 | 0 | 0 | no |  | yes |  | - |
