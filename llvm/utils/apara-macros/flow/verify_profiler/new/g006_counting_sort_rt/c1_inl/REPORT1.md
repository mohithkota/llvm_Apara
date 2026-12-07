# compile-1 report: g006_counting_sort_rt.c  kernel lines 1-79  kernel ticks 218070  (outside any loop: 8)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 50 `while (i < g_n) {` | 50-54 | 88.4 % | 192,780 | 0 | 0 | no | yes | yes | **YES** | value that could not be identified as reduction is used outside the loop |
| 69 `for (int i = 0; i < g_n; i++) {` | 69-76 | 6.2 % | 13,497 | 0 | 0 | no | yes | yes | **YES** | could not determine number of loop iterations |
| 19 `for (int i = 0; i < g_n; i++) {` | 19-22 | 2.1 % | 4,500 | 0 | 675 | no |  | yes |  | the cost-model indicates that vectorization is not beneficial; interleaved loop (interleaved count: 4); vectorization and interleaving are explicitly disabled,  |
| 37 `for (int i = 0; i < g_n; i++) {` | 37-41 | 1.6 % | 3,400 | 0 | 200 | no |  | yes |  | - |
| 29 `for (int i = 0; i < g_n; i++)` | 29-30 | 1.3 % | 2,800 | 0 | 0 | no |  | yes |  | - |
| 66 `for (int i = 0; i < g_n; i++)` | 66-67 | 0.3 % | 751 | 0 | 75 | no |  | yes |  | the cost-model indicates that vectorization is not beneficial; interleaved loop (interleaved count: 4); vectorization and interleaving are explicitly disabled,  |
| 48 `while (k < NK) {` | 48-56 | 0.1 % | 256 | 0 | 0 | no |  | yes |  | - |
| 32 `for (int k = 0; k < NK; k++) {` | 32-36 | 0.0 % | 68 | 0 | 0 | no |  | yes |  | value that could not be identified as reduction is used outside the loop |
| 27 `for (int k = 0; k < NK; k++)` | 27-28 | 0.0 % | 9 | 0 | 0 | yes |  |  |  | the cost-model indicates that interleaving is not beneficial; vectorized loop (vectorization width: 2, interleaved count: 1); vectorization and interleaving are |
