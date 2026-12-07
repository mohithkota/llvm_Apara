# compile-1 report: m4_acc_unroll.c  kernel lines 6-29  kernel ticks 923  (outside any loop: 3)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 13 `for (i = 0; i < 16; i++) {` | 13-24 | 47.7 % | 440 | 0 | 408 | no | yes | yes | **YES** | instruction cannot be vectorized |
| 16 `for (k = 0; k < 16; k++) {` | 16-22 | 47.7 % | 440 | 0 | 408 | no | yes | yes | **YES** | - |
| 8 `for (i = 0; i < 256; i++) {` | 8-12 | 4.3 % | 40 | 0 | 0 | yes |  |  |  | the cost-model indicates that interleaving is not beneficial; vectorized loop (vectorization width: 4, interleaved count: 1); vectorization and interleaving are |
