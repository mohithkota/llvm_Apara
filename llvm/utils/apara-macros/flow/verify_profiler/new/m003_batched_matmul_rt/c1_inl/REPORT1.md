# compile-1 report: m003_batched_matmul_rt.c  kernel lines 1-61  kernel ticks 5317  (outside any loop: 11)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 50 `for (int i = 0; i < g_d; i++) {` | 50-57 | 32.6 % | 1,732 | 0 | 70 | no | yes | yes | **YES** | value that could not be identified as reduction is used outside the loop; could not determine number of loop iterations |
| 52 `for (int k = g_d - 1; k >= 0; k--)` | 52-53 | 23.4 % | 1,242 | 0 | 70 | no | yes | yes | **YES** | - |
| 28 `for (int j = 0; j < d; j++) {` | 28-33 | 12.7 % | 677 | 0 | 0 | no | yes | yes | **YES** | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; the cost-model indicates that inter |
| 18 `for (int j = 0; j < g_d; j++) {` | 18-21 | 11.0 % | 583 | 0 | 467 | no | yes | yes | **YES** | - |
| 30 `for (int k = 0; k < d; k++)` | 30-31 | 10.3 % | 548 | 0 | 35 | no | yes | yes | **YES** | - |
| 17 `for (int i = 0; i < g_d; i++)` | 17-21 | 5.5 % | 292 | 0 | 233 | no | yes | yes | **YES** | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; the cost-model indicates that inter |
| 27 `for (int i = 0; i < d; i++)` | 27-33 | 2.0 % | 105 | 0 | 70 | no |  | yes |  | - |
| 49 `for (int j = 0; j < g_d; j++)` | 49-57 | 1.4 % | 75 | 0 | 140 | no |  | yes |  | List vectorization was possible but not beneficial with cost 0 >= 0 |
| 16 `for (int b = 0; b < g_batch; b++)` | 16-21 | 0.6 % | 30 | 0 | 95 | no |  | yes |  | - |
| 26 `for (int b = 0; b < nb; b++)` | 26-33 | 0.3 % | 15 | 0 | 10 | no |  | yes |  | - |
| 48 `for (int b = g_batch - 1; b >= 0; b--)` | 48-57 | 0.1 % | 6 | 0 | 0 | no |  | yes |  | - |
