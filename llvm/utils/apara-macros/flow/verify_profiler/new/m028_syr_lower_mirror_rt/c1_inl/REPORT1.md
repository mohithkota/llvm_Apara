# compile-1 report: m028_syr_lower_mirror_rt.c  kernel lines 1-59  kernel ticks 18248  (outside any loop: 14)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 49 `for (int e = 0; e < g_n * g_n; e++) {` | 49-55 | 73.8 % | 13,458 | 0 | 0 | no | yes | yes | **YES** | value that could not be identified as reduction is used outside the loop; could not determine number of loop iterations |
| 17 `for (int j = 0; j <= i; j++) {` | 17-21 | 14.2 % | 2,592 | 0 | 527 | no | yes | yes | **YES** | - |
| 32 `for (int j = 0; j <= i; j++)` | 32-33 | 5.0 % | 916 | 0 | 106 | yes | yes |  |  | the cost-model indicates that interleaving is not beneficial; vectorized loop (vectorization width: 8, interleaved count: 1); vectorization and interleaving are |
| 36 `for (int j = i + 1; j < n; j++)` | 36-37 | 4.7 % | 861 | 0 | 0 | no |  | yes |  | - |
| 15 `for (int i = 0; i < n; i++) {` | 15-22 | 1.1 % | 203 | 0 | 91 | no |  | yes |  | - |
| 30 `for (int i = 0; i < n; i++) {` | 30-34 | 0.5 % | 87 | 0 | 0 | no |  | yes |  | - |
| 24 `for (int j = 0; j < n; j++)` | 24-25 | 0.4 % | 72 | 0 | 108 | yes |  |  |  | the cost-model indicates that interleaving is not beneficial; vectorized loop (vectorization width: 2, interleaved count: 1); vectorization and interleaving are |
| 23 `for (int i = 0; i < n; i++)` | 23-25 | 0.2 % | 30 | 0 | 38 | no |  | yes |  | - |
| 35 `for (int i = 0; i < n; i++)` | 35-37 | 0.1 % | 16 | 0 | 0 | no |  | yes |  | - |
