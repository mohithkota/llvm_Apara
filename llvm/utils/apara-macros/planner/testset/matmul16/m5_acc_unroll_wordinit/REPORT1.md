# compile-1 report: m5_acc_unroll_wordinit.c  kernel lines 6-29  kernel ticks 1075  (outside any loop: 3)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 13 `for (i = 0; i < 16; i++) {` | 13-24 | 40.9 % | 440 | 0 | 408 | no | yes | yes | **YES** | instruction cannot be vectorized |
| 16 `for (k = 0; k < 16; k++) {` | 16-22 | 40.9 % | 440 | 0 | 408 | no | yes | yes | **YES** | - |
| 8 `for (i = 0; i < 64; i++) {` | 8-12 | 17.9 % | 192 | 0 | 0 | no | yes | yes | **YES** | instruction cannot be vectorized; List vectorization was possible but not beneficial with cost 0 >= 0 |
