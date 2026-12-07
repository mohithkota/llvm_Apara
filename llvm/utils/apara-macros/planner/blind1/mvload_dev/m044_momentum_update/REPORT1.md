# compile-1 report: m044_momentum_update.c  kernel lines 51-71  kernel ticks 22071  (outside any loop: 4410)

kernel = work helpers only: train; NOTE: left out of the kernel (reference / check / setup by name): reference; NOTE: main lines between the markers left out (setup / check loops)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 23 `for (int i = 0; i < g_n; i++) {` | 23-27 | 79.9 % | 17,640 | 0 | 0 | no | yes | yes | **YES** | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; interleaved loop (interleaved count |
| 22 `for (int t = 0; t < g_steps; t++)` | 22-27 | 0.1 % | 21 | 0 | 28 | no | yes | yes | **YES** | - |
