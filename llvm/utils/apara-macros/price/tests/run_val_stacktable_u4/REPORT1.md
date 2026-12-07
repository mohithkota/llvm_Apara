# compile-1 report: val_stacktable_u4.c  kernel lines 13-28  kernel ticks 661  (outside any loop: 8)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 20 `for (int i = 0; i < N; i++) {` | 20-27 | 96.8 % | 640 | 0 | 176 | no | yes | yes | **YES** | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial and is explicitly disabled or interl |
| 15 `for (int c = 1; c < 10; c++) { m[c] = (K` | 15-15 | 0.6 % | 4 | 0 | 0 | no |  | yes |  | Stores SLP vectorized with cost -1 and with tree size 2 |
| 17 `for (int k = 0; k < 16; k++) t8[k] = (ui` | 17-17 | 0.6 % | 4 | 0 | 0 | no |  | yes |  | - |
| 18 `for (int k = 0; k < 4; k++) t64[k] = (in` | 18-18 | 0.6 % | 4 | 0 | 0 | no |  | yes |  | - |
