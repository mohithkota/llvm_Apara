# compile-1 report: s1_acc.c  kernel lines 136-158  kernel ticks 10135  (outside any loop: 0)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 151 `for (j = 0; j <= i; j++) {` | 151-156 | 57.8 % | 5,859 | 0 | 3,069 | no | yes | yes | **YES** | - |
| 153 `for (k = 0; k < _PB_M; k++)` | 153-154 | 40.0 % | 4,056 | 0 | 2,346 | yes | yes |  |  | the cost-model indicates that interleaving is not beneficial; vectorized loop (vectorization width: 2, interleaved count: 1); vectorization and interleaving are |
| 147 `for (i = 0; i < n; i++)` | 147-149 | 0.6 % | 65 | 0 | 0 | no |  | yes |  | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; the cost-model indicates that inter |
| 148 `for (j = 0; j < n; j++)` | 148-149 | 0.6 % | 65 | 0 | 0 | no |  | yes |  | - |
| 150 `for (i = 0; i < _PB_N; i++) {` | 150-157 | 0.6 % | 60 | 0 | 0 | no |  | yes |  | - |
| 144 `for (i = 0; i < n; i++)` | 144-146 | 0.1 % | 15 | 0 | 0 | no |  | yes |  | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; interleaved loop (interleaved count |
| 145 `for (j = 0; j < m; j++)` | 145-146 | 0.1 % | 15 | 0 | 0 | no |  | yes |  | - |
