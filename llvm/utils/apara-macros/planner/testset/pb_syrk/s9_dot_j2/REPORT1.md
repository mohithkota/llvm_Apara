# compile-1 report: s9_dot_j2.c  kernel lines 137-173  kernel ticks 5125  (outside any loop: 0)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 155 `for (j = 0; j + 1 <= i; j += 2) {` | 155-164 | 53.0 % | 2,715 | 2,700 | 4,200 | no | yes |  |  | instruction cannot be vectorized |
| 158 `for (int w = 0; w < 10; w++) {` | 158-161 | 33.4 % | 1,710 | 1,800 | 2,700 | no | yes |  |  | - |
| 165 `for (; j <= i; j++) {` | 165-171 | 4.8 % | 245 | 100 | 225 | no | yes |  |  | instruction cannot be vectorized |
| 154 `for (int w = 0; w < 10; w++) ra[w] = ap_` | 154-154 | 2.9 % | 150 | 0 | 150 | no |  | yes |  | - |
| 151 `for (i = 0; i < _PB_N; i++) {` | 151-172 | 1.8 % | 90 | 0 | 120 | no |  | yes |  | - |
| 148 `for (i = 0; i < n; i++)` | 148-150 | 1.3 % | 65 | 0 | 0 | no |  | yes |  | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; the cost-model indicates that inter |
| 149 `for (j = 0; j < n; j++)` | 149-150 | 1.3 % | 65 | 0 | 0 | no |  | yes |  | - |
| 168 `for (int w = 0; w < 10; w++)` | 168-169 | 1.1 % | 55 | 50 | 75 | no |  |  |  | - |
| 145 `for (i = 0; i < n; i++)` | 145-147 | 0.3 % | 15 | 0 | 0 | no |  | yes |  | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; interleaved loop (interleaved count |
| 146 `for (j = 0; j < m; j++)` | 146-147 | 0.3 % | 15 | 0 | 0 | no |  | yes |  | - |
