# compile-1 report: dg009_bit_ops.c  kernel lines 23-477  kernel ticks 255  (outside any loop: 7)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 25 `for (int32_t k = 0; k < N / 2; k += 16) ` | 25-474 | 97.3 % | 248 | 0 | 80 | no | yes | yes | **YES** | - |
