# compile-1 report: val_stacktable.c  kernel lines 12-27  kernel ticks 855  (outside any loop: 9)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 19 `for (int i = 0; i < N; i++) {` | 19-26 | 97.3 % | 832 | 0 | 64 | no | yes | yes | **YES** | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; the cost-model indicates that inter |
| 14 `for (int c = 1; c < 10; c++) { m[c] = (K` | 14-14 | 0.5 % | 5 | 0 | 0 | no |  | yes |  | Stores SLP vectorized with cost -1 and with tree size 2 |
| 16 `for (int k = 0; k < 16; k++) t8[k] = (ui` | 16-16 | 0.5 % | 5 | 0 | 0 | no |  | yes |  | - |
| 17 `for (int k = 0; k < 4; k++) t64[k] = (in` | 17-17 | 0.5 % | 5 | 0 | 0 | no |  | yes |  | - |
