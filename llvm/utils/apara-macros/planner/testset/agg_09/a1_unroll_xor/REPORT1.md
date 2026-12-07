# compile-1 report: a1_unroll_xor.c  kernel lines 12-24  kernel ticks 11  (outside any loop: 10)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 14 `_Pragma("clang loop unroll(full)") for (` | 14-14 | 9.1 % | 1 | 0 | 0 | no | yes | yes | **YES** | - |
