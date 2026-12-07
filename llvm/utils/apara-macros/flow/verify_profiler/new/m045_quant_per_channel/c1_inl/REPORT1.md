# compile-1 report: m045_quant_per_channel.c  kernel lines 1-90  kernel ticks 9670  (outside any loop: 6)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 82 `for (int n = 0; n < N; n++) {` | 82-85 | 25.6 % | 2,480 | 0 | 40 | no | yes | yes | **YES** | value that could not be identified as reduction is used outside the loop; could not determine number of loop iterations |
| 28 `for (int n = 0; n < N; n++) {` | 28-36 | 24.9 % | 2,411 | 0 | 5 | no | yes | yes | **YES** | the cost-model indicates that vectorization is not beneficial; interleaved loop (interleaved count: 4); vectorization and interleaving are explicitly disabled,  |
| 55 `for (n = N - 1; n >= 0; n--) {` | 55-64 | 21.8 % | 2,110 | 0 | 911 | no | yes | yes | **YES** | the cost-model indicates that vectorization is not beneficial; interleaved loop (interleaved count: 4); vectorization and interleaving are explicitly disabled,  |
| 73 `for (int n = 0; n < N; n++)` | 73-74 | 9.3 % | 896 | 0 | 184 | no | yes | yes | **YES** | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; interleaved loop (interleaved count |
| 21 `for (int n = 0; n < N; n++) {` | 21-24 | 8.3 % | 800 | 0 | 8 | no | yes | yes | **YES** | the cost-model indicates that vectorization is not beneficial; interleaved loop (interleaved count: 2); vectorization and interleaving are explicitly disabled,  |
| 46 `while (n < N) {` | 46-50 | 6.2 % | 596 | 0 | 6 | no | yes | yes | **YES** | the cost-model indicates that vectorization is not beneficial; interleaved loop (interleaved count: 2); vectorization and interleaving are explicitly disabled,  |
| 43 `for (int c = C - 1; c >= 0; c--) {` | 43-66 | 1.5 % | 142 | 0 | 27 | no |  | yes |  | - |
| 19 `for (int c = 0; c < C; c++) {` | 19-38 | 1.0 % | 101 | 0 | 27 | no |  | yes |  | - |
| 79 `for (int c = 0; c < C; c++) {` | 79-86 | 0.7 % | 72 | 0 | 8 | no |  | yes |  | - |
| 72 `for (int c = 0; c < C; c++)` | 72-74 | 0.6 % | 56 | 0 | 72 | no |  | yes |  | - |
