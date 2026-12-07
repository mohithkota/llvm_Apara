# compile-1 report: s8_dot_2acc.c  kernel lines 137-162  kernel ticks 5020  (outside any loop: 0)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 155 `for (int w = 0; w < 10; w += 2) {` | 155-158 | 49.3 % | 2,475 | 2,325 | 2,625 | no | yes |  |  | - |
| 152 `for (j = 0; j <= i; j++) {` | 152-160 | 46.3 % | 2,325 | 2,325 | 2,325 | no | yes |  |  | instruction cannot be vectorized |
| 148 `for (i = 0; i < n; i++)` | 148-150 | 1.3 % | 65 | 0 | 0 | no |  | yes |  | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; the cost-model indicates that inter |
| 149 `for (j = 0; j < n; j++)` | 149-150 | 1.3 % | 65 | 0 | 0 | no |  | yes |  | - |
| 151 `for (i = 0; i < _PB_N; i++) {` | 151-161 | 1.2 % | 60 | 0 | 0 | no |  | yes |  | - |
| 145 `for (i = 0; i < n; i++)` | 145-147 | 0.3 % | 15 | 0 | 0 | no |  | yes |  | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; interleaved loop (interleaved count |
| 146 `for (j = 0; j < m; j++)` | 146-147 | 0.3 % | 15 | 0 | 0 | no |  | yes |  | - |
