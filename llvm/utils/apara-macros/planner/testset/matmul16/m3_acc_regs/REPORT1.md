# compile-1 report: m3_acc_regs.c  kernel lines 6-28  kernel ticks 699  (outside any loop: 3)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 15 `for (k = 0; k < 16; k++) {` | 15-21 | 82.4 % | 576 | 0 | 1,024 | no | yes | yes | **YES** | value that could not be identified as reduction is used outside the loop; instruction cannot be vectorized |
| 13 `for (i = 0; i < 16; i++) {` | 13-23 | 11.4 % | 80 | 0 | 0 | no | yes | yes | **YES** | - |
| 8 `for (i = 0; i < 256; i++) {` | 8-12 | 5.7 % | 40 | 0 | 0 | yes |  |  |  | the cost-model indicates that interleaving is not beneficial; vectorized loop (vectorization width: 4, interleaved count: 1); vectorization and interleaving are |
