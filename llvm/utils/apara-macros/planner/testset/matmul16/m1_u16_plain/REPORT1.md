# compile-1 report: m1_u16_plain.c  kernel lines 6-23  kernel ticks 843  (outside any loop: 3)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 14 `for (k = 0; k < 16; k++) {` | 14-18 | 60.7 % | 512 | 0 | 171 | no | yes | yes | **YES** | - |
| 16 `for (j = 0; j < 16; j++)` | 16-17 | 32.3 % | 272 | 0 | 85 | yes | yes |  |  | the cost-model indicates that interleaving is not beneficial; vectorized loop (vectorization width: 4, interleaved count: 1); vectorization and interleaving are |
| 8 `for (i = 0; i < 256; i++) {` | 8-12 | 4.7 % | 40 | 0 | 0 | yes |  |  |  | the cost-model indicates that interleaving is not beneficial; vectorized loop (vectorization width: 4, interleaved count: 1); vectorization and interleaving are |
| 13 `for (i = 0; i < 16; i++)` | 13-18 | 1.9 % | 16 | 0 | 0 | no |  | yes |  | - |
