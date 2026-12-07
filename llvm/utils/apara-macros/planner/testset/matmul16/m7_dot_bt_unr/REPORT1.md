# compile-1 report: m7_dot_bt_unr.c  kernel lines 6-30  kernel ticks 619  (outside any loop: -125)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 15 `for (i = 0; i < 16; i++) {` | 15-25 | 36.2 % | 224 | 512 | 456 | no | yes |  |  | instruction cannot be vectorized |
| 18 `for (j = 0; j < 16; j++) {` | 18-24 | 36.2 % | 224 | 512 | 456 | no | yes |  |  | - |
| 14 `for (k = 0; k < 16; k++) for (j = 0; j <` | 14-14 | 20.7 % | 128 | 0 | 0 | no | yes | yes | **YES** | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; interleaved loop (interleaved count |
| 14 `for (k = 0; k < 16; k++) for (j = 0; j <` | 14-14 | 20.7 % | 128 | 0 | 0 | no |  | yes |  | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; interleaved loop (interleaved count |
| 8 `for (i = 0; i < 256; i++) {` | 8-12 | 6.5 % | 40 | 0 | 0 | yes |  |  |  | the cost-model indicates that interleaving is not beneficial; vectorized loop (vectorization width: 4, interleaved count: 1); vectorization and interleaving are |
