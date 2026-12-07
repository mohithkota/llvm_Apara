# compile-1 report: x002_dense_int8_lut_act.c  kernel lines 1-73  kernel ticks 2848  (outside any loop: 63)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 40 `for (o = 0; o < OUT; o++)` | 40-42 | 31.2 % | 888 | 0 | 168 | no | yes | yes | **YES** | - |
| 41 `for (i = 0; i < IN; i++)` | 41-42 | 31.2 % | 888 | 0 | 168 | yes | yes |  |  | the cost-model indicates that interleaving is not beneficial; vectorized loop (vectorization width: 8, interleaved count: 1); vectorization and interleaving are |
| 56 `for (o = 0; o < OUT; o++)` | 56-57 | 27.0 % | 768 | 0 | 144 | yes | yes |  |  | the cost-model indicates that interleaving is not beneficial; vectorized loop (vectorization width: 8, interleaved count: 1); vectorization and interleaving are |
| 54 `for (i = IN - 1; i >= 0; i--) {` | 54-58 | 3.4 % | 96 | 0 | 16 | no | yes | yes | **YES** | - |
| 59 `for (o = 0; o < OUT; o++) {` | 59-63 | 2.7 % | 78 | 0 | 38 | yes |  |  |  | the cost-model indicates that interleaving is not beneficial; vectorized loop (vectorization width: 8, interleaved count: 1); vectorization and interleaving are |
| 44 `for (o = 0; o < OUT; o++) {` | 44-49 | 0.8 % | 23 | 18 | 18 | no |  |  |  | - |
| 38 `for (i = 0; i < IN; i++)` | 38-39 | 0.4 % | 12 | 0 | 0 | yes |  |  |  | the cost-model indicates that interleaving is not beneficial; vectorized loop (vectorization width: 8, interleaved count: 1); vectorization and interleaving are |
| 46 `for (i = 0; i < IN; i++)` | 46-47 | 0.4 % | 11 | 9 | 9 | yes |  |  |  | the cost-model indicates that interleaving is not beneficial; vectorized loop (vectorization width: 8, interleaved count: 1); vectorization and interleaving are |
| 65 `for (o = 0; o < OUT; o++)` | 65-66 | 0.3 % | 9 | 0 | 0 | no |  | yes |  | - |
| 68 `for (o = 0; o < OUT; o++)` | 68-70 | 0.3 % | 9 | 0 | 0 | no |  | yes |  | - |
| 52 `for (o = 0; o < OUT; o++)` | 52-53 | 0.1 % | 3 | 0 | 0 | no |  | yes |  | - |
