# compile-1 report: x002_dense_int8_lut_act.c  kernel lines 1-73  kernel ticks 1198  (outside any loop: 63)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 41 `for (i = 0; i < IN; i++)` | 41-42 | 53.4 % | 640 | 0 | 0 | no | yes | yes | **YES** | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; interleaved loop (interleaved count |
| 54 `for (i = IN - 1; i >= 0; i--) {` | 54-58 | 17.8 % | 213 | 0 | 0 | no | yes | yes | **YES** | - |
| 56 `for (o = 0; o < OUT; o++)` | 56-57 | 9.3 % | 112 | 0 | 0 | no | yes | yes | **YES** | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; interleaved loop (interleaved count |
| 59 `for (o = 0; o < OUT; o++) {` | 59-63 | 4.7 % | 56 | 0 | 0 | no | yes | yes | **YES** | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; interleaved loop (interleaved count |
| 40 `for (o = 0; o < OUT; o++)` | 40-42 | 4.0 % | 48 | 0 | 64 | no | yes | yes | **YES** | - |
| 44 `for (o = 0; o < OUT; o++) {` | 44-49 | 1.9 % | 23 | 18 | 18 | no | yes |  |  | - |
| 46 `for (i = 0; i < IN; i++)` | 46-47 | 1.0 % | 11 | 9 | 9 | yes |  |  |  | the cost-model indicates that interleaving is not beneficial; vectorized loop (vectorization width: 8, interleaved count: 1); vectorization and interleaving are |
| 65 `for (o = 0; o < OUT; o++)` | 65-66 | 0.7 % | 9 | 0 | 0 | no |  | yes |  | - |
| 68 `for (o = 0; o < OUT; o++)` | 68-70 | 0.7 % | 9 | 0 | 0 | no |  | yes |  | - |
| 38 `for (i = 0; i < IN; i++)` | 38-39 | 0.6 % | 7 | 0 | 0 | no |  | yes |  | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; interleaved loop (interleaved count |
| 52 `for (o = 0; o < OUT; o++)` | 52-53 | 0.6 % | 7 | 0 | 0 | no |  | yes |  | - |
