# compile-1 report: m028_syr_lower_mirror_rt.c  kernel lines 1-59  kernel ticks 19538  (outside any loop: 11)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 49 `for (int e = 0; e < g_n * g_n; e++) {` | 49-55 | 68.9 % | 13,456 | 0 | 0 | no | yes | yes | **YES** | value that could not be identified as reduction is used outside the loop; could not determine number of loop iterations |
| 17 `for (int j = 0; j <= i; j++) {` | 17-21 | 13.0 % | 2,546 | 0 | 195 | no | yes | yes | **YES** | - |
| 24 `for (int j = 0; j < n; j++)` | 24-25 | 6.7 % | 1,305 | 0 | 406 | yes | yes |  |  | the cost-model indicates that interleaving is not beneficial and is explicitly disabled or interleave count is set to 1; vectorized loop (vectorization width: 2 |
| 32 `for (int j = 0; j <= i; j++)` | 32-33 | 4.7 % | 916 | 0 | 106 | yes | yes |  |  | the cost-model indicates that interleaving is not beneficial and is explicitly disabled or interleave count is set to 1; vectorized loop (vectorization width: 8 |
| 36 `for (int j = i + 1; j < n; j++)` | 36-37 | 4.6 % | 898 | 0 | 0 | no |  | yes |  | - |
| 15 `for (int i = 0; i < n; i++) {` | 15-22 | 0.9 % | 174 | 0 | 0 | no |  | yes |  | - |
| 30 `for (int i = 0; i < n; i++) {` | 30-34 | 0.4 % | 87 | 0 | 0 | no |  | yes |  | - |
| 35 `for (int i = 0; i < n; i++)` | 35-37 | 0.4 % | 87 | 0 | 0 | no |  | yes |  | - |
| 23 `for (int i = 0; i < n; i++)` | 23-25 | 0.3 % | 58 | 0 | 0 | no |  | yes |  | - |
