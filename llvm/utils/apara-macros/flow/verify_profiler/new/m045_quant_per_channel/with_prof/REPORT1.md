# compile-1 report: m045_quant_per_channel.c  kernel lines 1-90  kernel ticks 9942  (outside any loop: 6)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 28 `for (int n = 0; n < N; n++) {` | 28-36 | 24.2 % | 2,411 | 0 | 8 | no | yes | yes | **YES** | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is beneficial but is explicitly disabled or interleave |
| 82 `for (int n = 0; n < N; n++) {` | 82-85 | 24.1 % | 2,400 | 0 | 0 | no | yes | yes | **YES** | value that could not be identified as reduction is used outside the loop; could not determine number of loop iterations |
| 55 `for (n = N - 1; n >= 0; n--) {` | 55-64 | 23.4 % | 2,326 | 0 | 1,140 | no | yes | yes | **YES** | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is beneficial but is explicitly disabled or interleave |
| 73 `for (int n = 0; n < N; n++)` | 73-74 | 9.7 % | 960 | 0 | 0 | no | yes | yes | **YES** | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial and is explicitly disabled or interl |
| 21 `for (int n = 0; n < N; n++) {` | 21-24 | 9.6 % | 952 | 0 | 0 | no | yes | yes | **YES** | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is beneficial but is explicitly disabled or interleave |
| 46 `while (n < N) {` | 46-50 | 5.3 % | 522 | 0 | 6 | no |  | yes |  | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is beneficial but is explicitly disabled or interleave |
| 43 `for (int c = C - 1; c >= 0; c--) {` | 43-66 | 1.6 % | 160 | 0 | 30 | no |  | yes |  | - |
| 19 `for (int c = 0; c < C; c++) {` | 19-38 | 1.2 % | 117 | 0 | 56 | no |  | yes |  | - |
| 79 `for (int c = 0; c < C; c++) {` | 79-86 | 0.6 % | 64 | 0 | 0 | no |  | yes |  | - |
| 72 `for (int c = 0; c < C; c++)` | 72-74 | 0.2 % | 24 | 0 | 0 | no |  | yes |  | - |
