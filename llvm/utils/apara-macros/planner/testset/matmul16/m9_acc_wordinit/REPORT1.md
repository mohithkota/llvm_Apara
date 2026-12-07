# compile-1 report: m9_acc_wordinit.c  kernel lines 6-28  kernel ticks 851  (outside any loop: 3)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 15 `for (k = 0; k < 16; k++) {` | 15-21 | 67.7 % | 576 | 0 | 1,024 | no | yes | yes | **YES** | value that could not be identified as reduction is used outside the loop; instruction cannot be vectorized |
| 8 `for (i = 0; i < 64; i++) {` | 8-12 | 22.6 % | 192 | 0 | 0 | no | yes | yes | **YES** | instruction cannot be vectorized; List vectorization was possible but not beneficial with cost 0 >= 0 |
| 13 `for (i = 0; i < 16; i++) {` | 13-23 | 9.4 % | 80 | 0 | 0 | no |  | yes |  | - |
