# compile-1 report: s4_dotacc_vi32.c  kernel lines 137-160  kernel ticks 6640  (outside any loop: 0)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 152 `for (j = 0; j <= i; j++) {` | 152-158 | 94.7 % | 6,285 | 4,650 | 4,650 | no | yes |  |  | instruction cannot be vectorized |
| 155 `for (int w = 0; w < _PB_M / 2; w++)` | 155-156 | 1.8 % | 120 | 0 | 225 | no |  | yes |  | - |
| 151 `for (i = 0; i < _PB_N; i++) {` | 151-159 | 1.1 % | 75 | 0 | 75 | no |  | yes |  | - |
| 148 `for (i = 0; i < n; i++)` | 148-150 | 1.0 % | 65 | 0 | 0 | no |  | yes |  | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; the cost-model indicates that inter |
| 149 `for (j = 0; j < n; j++)` | 149-150 | 1.0 % | 65 | 0 | 0 | no |  | yes |  | - |
| 145 `for (i = 0; i < n; i++)` | 145-147 | 0.2 % | 15 | 0 | 0 | no |  | yes |  | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; interleaved loop (interleaved count |
| 146 `for (j = 0; j < m; j++)` | 146-147 | 0.2 % | 15 | 0 | 0 | no |  | yes |  | - |
