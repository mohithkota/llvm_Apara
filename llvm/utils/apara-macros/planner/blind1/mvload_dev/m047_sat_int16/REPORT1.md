# compile-1 report: m047_sat_int16.c  kernel lines 63-79  kernel ticks 12611  (outside any loop: 4)

kernel = work helpers only: narrow; NOTE: main lines between the markers left out (setup / check loops)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 20 `for (int i = 0; i < N; i++) {` | 20-30 | 100.0 % | 12,607 | 0 | 0 | no | yes | yes | **YES** | value that could not be identified as reduction is used outside the loop |
