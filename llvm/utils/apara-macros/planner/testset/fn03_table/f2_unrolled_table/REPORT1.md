# compile-1 report: f2_unrolled_table.c  kernel lines 10-16  kernel ticks 4  (outside any loop: 0)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 14 `for (int i = 0; i < 4; i++)` | 14-15 | 100.0 % | 4 | 0 | 1 | no | yes | yes | **YES** | - |
