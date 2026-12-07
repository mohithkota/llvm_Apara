# compile-1 report: h052_softmax_int.c  kernel lines 13-44  kernel ticks 1475  (outside any loop: 0)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 14 `for (int r = 0; r < ROWS; r++) {` | 14-43 | 57.9 % | 854 | 0 | 43 | no | yes | yes | **YES** | instruction cannot be vectorized |
| 36 `for (int j = 0; j < N; j++) {` | 36-42 | 26.3 % | 388 | 0 | 20 | no | yes | yes | **YES** | - |
| 26 `for (int j = 0; j < N; j++) {` | 26-30 | 15.8 % | 233 | 0 | 12 | no | yes | yes | **YES** | - |
