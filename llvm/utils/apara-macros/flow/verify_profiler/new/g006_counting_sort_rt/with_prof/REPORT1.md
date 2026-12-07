# compile-1 report: g006_counting_sort_rt.c  kernel lines 1-79  kernel ticks 225057  (outside any loop: 21)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 50 `while (i < g_n) {` | 50-54 | 88.2 % | 198,540 | 0 | 0 | no | yes | yes | **YES** | value that could not be identified as reduction is used outside the loop |
| 69 `for (int i = 0; i < g_n; i++) {` | 69-76 | 6.4 % | 14,400 | 0 | 0 | no | yes | yes | **YES** | could not determine number of loop iterations |
| 19 `for (int i = 0; i < g_n; i++) {` | 19-22 | 1.9 % | 4,375 | 0 | 2,912 | yes |  |  |  | the cost-model indicates that interleaving is not beneficial; vectorized loop (vectorization width: 8, interleaved count: 1); vectorization and interleaving are |
| 37 `for (int i = 0; i < g_n; i++) {` | 37-41 | 1.4 % | 3,150 | 0 | 225 | no |  | yes |  | - |
| 29 `for (int i = 0; i < g_n; i++)` | 29-30 | 1.3 % | 3,000 | 0 | 0 | no |  | yes |  | - |
| 66 `for (int i = 0; i < g_n; i++)` | 66-67 | 0.6 % | 1,240 | 0 | 840 | yes |  |  |  | vectorized loop (vectorization width: 8, interleaved count: 2); vectorization and interleaving are explicitly disabled, or the loop has already been vectorized |
| 48 `while (k < NK) {` | 48-56 | 0.1 % | 256 | 0 | 0 | no |  | yes |  | - |
| 32 `for (int k = 0; k < NK; k++) {` | 32-36 | 0.0 % | 72 | 0 | 0 | no |  | yes |  | value that could not be identified as reduction is used outside the loop |
| 27 `for (int k = 0; k < NK; k++)` | 27-28 | 0.0 % | 3 | 0 | 0 | yes |  |  |  | the cost-model indicates that interleaving is not beneficial; vectorized loop (vectorization width: 8, interleaved count: 1); vectorization and interleaving are |
