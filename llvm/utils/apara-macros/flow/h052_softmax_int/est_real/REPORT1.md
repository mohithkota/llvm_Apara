# compile-1 report: h052_softmax_int.c  kernel lines 12-30  kernel ticks 6525  (outside any loop: 0)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 23 `for (int j = 0; j < N; j++) {` | 23-28 | 53.6 % | 3,500 | 0 | 0 | no | yes | yes | **YES** | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial and is explicitly disabled or interl |
| 18 `for (int j = 0; j < N; j++) {` | 18-22 | 34.5 % | 2,250 | 0 | 0 | no | yes | yes | **YES** | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial and is explicitly disabled or interl |
| 15 `for (int j = 1; j < N; j++)` | 15-16 | 10.3 % | 675 | 0 | 0 | no | yes | yes | **YES** | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial and is explicitly disabled or interl |
| 13 `for (int r = 0; r < ROWS; r++) {` | 13-29 | 1.5 % | 100 | 0 | 0 | no |  | yes |  | - |
