# compile-1 report: dg009_bit_ops.c  kernel lines 23-68  kernel ticks 5485  (outside any loop: 13)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 42 `for (int32_t k = 0; k < N / 2; k++) {` | 42-52 | 38.8 % | 2,128 | 0 | 16 | no | yes | yes | **YES** | - |
| 54 `for (int32_t k = 0; k < N / 2; k++) {` | 54-67 | 31.5 % | 1,728 | 256 | 0 | no | yes |  |  | - |
| 26 `for (int32_t k = 0; k < N / 2; k++) {` | 26-39 | 29.5 % | 1,616 | 256 | 32 | no | yes |  |  | - |
