# compile-1 report: m040_linear_grad_outer.c  kernel lines 1-78  kernel ticks 4125  (outside any loop: 11)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 70 `for (int i = 0; i < g_i; i++) {` | 70-73 | 30.1 % | 1,242 | 0 | 0 | no | yes | yes | **YES** | value that could not be identified as reduction is used outside the loop; could not determine number of loop iterations |
| 46 `for (int i = g_i - 1; i >= 0; i--)` | 46-47 | 25.6 % | 1,058 | 0 | 0 | no | yes | yes | **YES** | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; interleaved loop (interleaved count |
| 22 `for (int i = 0; i < g_i; i++) {` | 22-27 | 14.5 % | 597 | 0 | 0 | no | yes | yes | **YES** | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; interleaved loop (interleaved count |
| 24 `for (int b = 0; b < g_b; b++)` | 24-25 | 8.2 % | 339 | 0 | 0 | no | yes | yes | **YES** | - |
| 42 `for (int o = 0; o < g_o; o++) {` | 42-48 | 6.9 % | 284 | 0 | 0 | no | yes | yes | **YES** | - |
| 61 `for (int i = 0; i < MAXI; i++)` | 61-62 | 6.2 % | 256 | 0 | 0 | no | yes | yes | **YES** | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; interleaved loop (interleaved count |
| 59 `for (int o = 0; o < MAXO; o++)` | 59-60 | 4.3 % | 176 | 0 | 48 | no |  | yes |  | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; interleaved loop (interleaved count |
| 67 `for (int o = 0; o < g_o; o++) {` | 67-74 | 1.7 % | 72 | 0 | 0 | no |  | yes |  | - |
| 58 `for (int b = 0; b < MAXB; b++) {` | 58-63 | 0.8 % | 32 | 0 | 80 | no |  | yes |  | - |
| 36 `for (int o = 0; o < MAXO; o++) {` | 36-39 | 0.5 % | 21 | 0 | 0 | no |  | yes |  | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; the cost-model indicates that inter |
| 21 `for (int o = 0; o < g_o; o++) {` | 21-31 | 0.4 % | 18 | 0 | 0 | no |  | yes |  | - |
| 38 `for (int i = 0; i < MAXI; i++) DWR[o][i]` | 38-38 | 0.3 % | 11 | 0 | 0 | no |  | yes |  | Stores SLP vectorized with cost -2 and with tree size 2 |
| 29 `for (int b = 0; b < g_b; b++) s += Err[b` | 29-29 | 0.2 % | 9 | 0 | 0 | no |  | yes |  | - |
| 41 `while (b < g_b) {` | 41-50 | 0.0 % | 0 | 0 | 0 | no |  | yes |  | - |
