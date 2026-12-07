# compile-1 report: dg009_bit_ops.c  kernel lines 23-186  kernel ticks 1091  (outside any loop: 19)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 25 `for (int32_t k = 0; k < N / 2; k += 8) {` | 25-170 | 98.3 % | 1,072 | 256 | 304 | no | yes |  |  | - |
| 173 `for (int32_t m = 0; m < N / 8; m += 8) {` | 173-182 | 0.0 % | 0 | 0 | 0 | no |  | yes |  | - |
