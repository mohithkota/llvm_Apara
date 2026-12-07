# compile-1 report: s2_acc_unr.c  kernel lines 136-159  kernel ticks 8455  (outside any loop: 0)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 151 `for (j = 0; j <= i; j++) {` | 151-157 | 70.1 % | 5,929 | 0 | 2,441 | no | yes | yes | **YES** | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; the cost-model indicates that inter |
| 154 `for (k = 0; k < _PB_M; k++)` | 154-155 | 26.9 % | 2,276 | 0 | 814 | no | yes | yes | **YES** | - |
| 150 `for (i = 0; i < _PB_N; i++) {` | 150-158 | 1.1 % | 90 | 0 | 60 | no |  | yes |  | - |
| 147 `for (i = 0; i < n; i++)` | 147-149 | 0.8 % | 65 | 0 | 0 | no |  | yes |  | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; the cost-model indicates that inter |
| 148 `for (j = 0; j < n; j++)` | 148-149 | 0.8 % | 65 | 0 | 0 | no |  | yes |  | - |
| 144 `for (i = 0; i < n; i++)` | 144-146 | 0.2 % | 15 | 0 | 0 | no |  | yes |  | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; interleaved loop (interleaved count |
| 145 `for (j = 0; j < m; j++)` | 145-146 | 0.2 % | 15 | 0 | 0 | no |  | yes |  | - |
