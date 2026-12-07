# compile-1 report: m040_linear_grad_outer.c  kernel lines 1-78  kernel ticks 8818  (outside any loop: 13)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 46 `for (int i = g_i - 1; i >= 0; i--)` | 46-47 | 59.9 % | 5,285 | 0 | 1,226 | yes | yes |  |  | the cost-model indicates that interleaving is not beneficial; vectorized loop (vectorization width: 8, interleaved count: 1); vectorization and interleaving are |
| 70 `for (int i = 0; i < g_i; i++) {` | 70-73 | 14.7 % | 1,296 | 0 | 0 | no | yes | yes | **YES** | value that could not be identified as reduction is used outside the loop; could not determine number of loop iterations |
| 61 `for (int i = 0; i < MAXI; i++)` | 61-62 | 8.6 % | 760 | 0 | 600 | yes | yes |  |  | the cost-model indicates that interleaving is not beneficial; vectorized loop (vectorization width: 8, interleaved count: 1); vectorization and interleaving are |
| 59 `for (int o = 0; o < MAXO; o++)` | 59-60 | 5.4 % | 480 | 0 | 480 | yes | yes |  |  | the cost-model indicates that interleaving is not beneficial; vectorized loop (vectorization width: 8, interleaved count: 1); vectorization and interleaving are |
| 22 `for (int i = 0; i < g_i; i++) {` | 22-27 | 3.7 % | 329 | 0 | 148 | yes | yes |  |  | the cost-model indicates that interleaving is not beneficial; vectorized loop (vectorization width: 8, interleaved count: 1); vectorization and interleaving are |
| 42 `for (int o = 0; o < g_o; o++) {` | 42-48 | 3.1 % | 270 | 0 | 34 | no |  | yes |  | - |
| 24 `for (int b = 0; b < g_b; b++)` | 24-25 | 2.2 % | 194 | 0 | 104 | no |  | yes |  | - |
| 67 `for (int o = 0; o < g_o; o++) {` | 67-74 | 0.8 % | 72 | 0 | 0 | no |  | yes |  | - |
| 21 `for (int o = 0; o < g_o; o++) {` | 21-31 | 0.4 % | 36 | 0 | 72 | no |  | yes |  | - |
| 58 `for (int b = 0; b < MAXB; b++) {` | 58-63 | 0.3 % | 24 | 0 | 56 | no |  | yes |  | - |
| 36 `for (int o = 0; o < MAXO; o++) {` | 36-39 | 0.2 % | 21 | 0 | 0 | yes |  |  |  | the cost-model indicates that interleaving is not beneficial; vectorized loop (vectorization width: 8, interleaved count: 1); vectorization and interleaving are |
| 29 `for (int b = 0; b < g_b; b++) s += Err[b` | 29-29 | 0.2 % | 18 | 0 | 36 | no |  | yes |  | - |
| 38 `for (int i = 0; i < MAXI; i++) DWR[o][i]` | 38-38 | 0.1 % | 11 | 0 | 0 | no |  | yes |  | Stores SLP vectorized with cost -2 and with tree size 2 |
| 41 `while (b < g_b) {` | 41-50 | 0.1 % | 10 | 0 | 0 | no |  | yes |  | - |
