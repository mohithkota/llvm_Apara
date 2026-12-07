# compile-1 report: g011_running_minmax_window.c  kernel lines 1-84  kernel ticks 114809  (outside any loop: 7)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 63 `for (int k = WIN - 2; k >= 0; k--)` | 63-65 | 39.5 % | 45,405 | 0 | 0 | no | yes | yes | **YES** | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial and is explicitly disabled or interl |
| 50 `while (i < N) {` | 50-60 | 16.1 % | 18,432 | 0 | 0 | no | yes | yes | **YES** | value that could not be identified as reduction is used outside the loop; could not determine number of loop iterations |
| 36 `while (tail > head && g_x[g_dq[tail - 1]` | 36-37 | 14.5 % | 16,616 | 0 | 0 | no | yes | yes | **YES** | could not determine number of loop iterations; Cannot SLP vectorize list: vectorization was impossible with available vectorization factors |
| 35 `for (int i = 0; i < N; i++) {` | 35-43 | 14.2 % | 16,294 | 0 | 0 | no | yes | yes | **YES** | - |
| 61 `for (int s = 0; s + WIN <= N; s++) {` | 61-68 | 7.0 % | 8,072 | 0 | 0 | no | yes | yes | **YES** | - |
| 26 `for (int i = 0; i < N; i++) {` | 26-33 | 4.5 % | 5,120 | 0 | 0 | no |  | yes |  | value that could not be identified as reduction is used outside the loop |
| 77 `for (int i = 0; i < N; i++)` | 77-78 | 2.0 % | 2,306 | 0 | 0 | no |  | yes |  | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is beneficial but is explicitly disabled or interleave |
| 17 `for (int i = 0; i < N; i++) {` | 17-20 | 1.3 % | 1,536 | 0 | 1,152 | no |  | yes |  | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is beneficial but is explicitly disabled or interleave |
| 79 `for (int s = 0; s + WIN <= N; s++)` | 79-80 | 0.9 % | 1,021 | 0 | 506 | yes |  |  |  | the cost-model indicates that interleaving is beneficial but is explicitly disabled or interleave count is set to 1; vectorized loop (vectorization width: 2, in |
