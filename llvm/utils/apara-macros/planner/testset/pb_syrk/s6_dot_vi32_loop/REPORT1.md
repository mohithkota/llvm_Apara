# compile-1 report: s6_dot_vi32_loop.c  kernel lines 137-159  kernel ticks 4555  (outside any loop: 0)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 152 `for (j = 0; j <= i; j++) {` | 152-157 | 61.3 % | 2,790 | 3,100 | 3,100 | no | yes |  |  | instruction cannot be vectorized |
| 154 `for (int w = 0; w < _PB_M / 2; w++)` | 154-155 | 33.9 % | 1,545 | 1,550 | 1,850 | no | yes |  |  | - |
| 148 `for (i = 0; i < n; i++)` | 148-150 | 1.4 % | 65 | 0 | 0 | no |  | yes |  | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; the cost-model indicates that inter |
| 149 `for (j = 0; j < n; j++)` | 149-150 | 1.4 % | 65 | 0 | 0 | no |  | yes |  | - |
| 151 `for (i = 0; i < _PB_N; i++) {` | 151-158 | 1.3 % | 60 | 0 | 0 | no |  | yes |  | - |
| 145 `for (i = 0; i < n; i++)` | 145-147 | 0.3 % | 15 | 0 | 0 | no |  | yes |  | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; interleaved loop (interleaved count |
| 146 `for (j = 0; j < m; j++)` | 146-147 | 0.3 % | 15 | 0 | 0 | no |  | yes |  | - |
