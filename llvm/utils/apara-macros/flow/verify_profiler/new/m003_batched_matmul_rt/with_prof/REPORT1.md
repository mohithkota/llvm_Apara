# compile-1 report: m003_batched_matmul_rt.c  kernel lines 1-61  kernel ticks 5889  (outside any loop: 13)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 50 `for (int i = 0; i < g_d; i++) {` | 50-57 | 29.7 % | 1,750 | 0 | 0 | no | yes | yes | **YES** | value that could not be identified as reduction is used outside the loop; could not determine number of loop iterations |
| 18 `for (int j = 0; j < g_d; j++) {` | 18-21 | 23.0 % | 1,353 | 0 | 233 | no | yes | yes | **YES** | - |
| 52 `for (int k = g_d - 1; k >= 0; k--)` | 52-53 | 20.8 % | 1,225 | 0 | 0 | no | yes | yes | **YES** | - |
| 17 `for (int i = 0; i < g_d; i++)` | 17-21 | 11.5 % | 677 | 0 | 117 | yes | yes |  |  | the cost-model indicates that interleaving is not beneficial; vectorized loop (vectorization width: 8, interleaved count: 1); vectorization and interleaving are |
| 28 `for (int j = 0; j < d; j++) {` | 28-33 | 6.2 % | 368 | 0 | 438 | yes | yes |  |  | the cost-model indicates that interleaving is not beneficial; vectorized loop (vectorization width: 8, interleaved count: 1); vectorization and interleaving are |
| 27 `for (int i = 0; i < d; i++)` | 27-33 | 3.1 % | 184 | 0 | 219 | no |  | yes |  | - |
| 30 `for (int k = 0; k < d; k++)` | 30-31 | 3.1 % | 184 | 0 | 219 | no |  | yes |  | - |
| 49 `for (int j = 0; j < g_d; j++)` | 49-57 | 1.8 % | 105 | 0 | 70 | no |  | yes |  | List vectorization was possible but not beneficial with cost 0 >= 0 |
| 26 `for (int b = 0; b < nb; b++)` | 26-33 | 0.3 % | 15 | 0 | 10 | no |  | yes |  | - |
| 16 `for (int b = 0; b < g_batch; b++)` | 16-21 | 0.2 % | 10 | 0 | 0 | no |  | yes |  | - |
| 48 `for (int b = g_batch - 1; b >= 0; b--)` | 48-57 | 0.1 % | 6 | 0 | 0 | no |  | yes |  | - |
