# compile-1 report: g007_merge_sort_bottomup.c  kernel lines 1-81  kernel ticks 801425  (outside any loop: 8)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 57 `while (j > 0 && g_r[j - 1] > key) {` | 57-60 | 89.8 % | 719,420 | 0 | 0 | no | yes | yes | **YES** | could not determine number of loop iterations |
| 32 `while (i < mid && j < hi) {` | 32-37 | 7.6 % | 61,242 | 0 | 0 | no | yes | yes | **YES** | value that could not be identified as reduction is used outside the loop; could not determine number of loop iterations; Cannot SLP vectorize list: vectorizatio |
| 38 `while (i < mid)` | 38-39 | 0.8 % | 6,348 | 0 | 0 | yes |  |  |  | the cost-model indicates that interleaving is not beneficial; vectorized loop (vectorization width: 4, interleaved count: 1); vectorization and interleaving are |
| 40 `while (j < hi)` | 40-41 | 0.6 % | 4,523 | 0 | 0 | yes |  |  |  | the cost-model indicates that interleaving is not beneficial; vectorized loop (vectorization width: 4, interleaved count: 1); vectorization and interleaving are |
| 28 `for (int lo = 0; lo < N; lo += 2 * width` | 28-42 | 0.4 % | 3,447 | 0 | 0 | no |  | yes |  | - |
| 54 `while (i < N) {` | 54-63 | 0.4 % | 2,994 | 0 | 0 | no |  | yes |  | - |
| 76 `for (int i = 0; i < N; i++)` | 76-78 | 0.2 % | 1,960 | 0 | 0 | no |  | yes |  | could not determine number of loop iterations |
| 14 `for (int i = 0; i < N; i++) {` | 14-18 | 0.1 % | 1,200 | 0 | 375 | no |  | yes |  | the cost-model indicates that vectorization is not beneficial; interleaved loop (interleaved count: 4); vectorization and interleaving are explicitly disabled,  |
| 73 `for (int i = 0; i < N; i++)` | 73-74 | 0.0 % | 253 | 0 | 362 | yes |  |  |  | vectorized loop (vectorization width: 4, interleaved count: 4); vectorization and interleaving are explicitly disabled, or the loop has already been vectorized |
| 27 `for (int width = 1; width < N; width *= ` | 27-47 | 0.0 % | 30 | 0 | 0 | no |  | yes |  | - |
