# compile-1 report: a3_inline_helpers.c  kernel lines 12-24  kernel ticks 11  (outside any loop: 10)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 14 `for (i = 0; i < 5; i++) s ^= arr[i];    ` | 14-14 | 9.1 % | 1 | 0 | 0 | no | yes | yes | **YES** | - |
