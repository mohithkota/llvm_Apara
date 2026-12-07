# compile-1 report: m2_vrep.c  kernel lines 6-26  kernel ticks 4171  (outside any loop: 3)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 14 `for (k = 0; k < 16; k++) {` | 14-21 | 98.2 % | 4,096 | 0 | 2,048 | no | yes | yes | **YES** | instruction cannot be vectorized |
| 8 `for (i = 0; i < 256; i++) {` | 8-12 | 1.0 % | 40 | 0 | 0 | yes |  |  |  | the cost-model indicates that interleaving is not beneficial; vectorized loop (vectorization width: 4, interleaved count: 1); vectorization and interleaving are |
| 13 `for (i = 0; i < 16; i++)` | 13-21 | 0.8 % | 32 | 0 | 0 | no |  | yes |  | - |
| 16 `for (j = 0; j < 4; j++) {` | 16-20 | 0.0 % | 0 | 0 | 0 | no |  | yes |  | - |
