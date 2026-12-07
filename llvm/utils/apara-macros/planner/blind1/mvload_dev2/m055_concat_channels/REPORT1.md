# compile-1 report: m055_concat_channels.c  kernel lines 53-74  kernel ticks 735  (outside any loop: 0)

kernel = work helpers only: concat; NOTE: left out of the kernel (reference / check / setup by name): reference; NOTE: main lines between the markers left out (setup / check loops)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 27 `for (int p = 0; p < HW; p++) {` | 27-32 | 31.5 % | 232 | 0 | 0 | no | yes | yes | **YES** | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; interleaved loop (interleaved count |
| 22 `for (int p = 0; p < HW; p++)` | 22-23 | 27.8 % | 204 | 0 | 108 | yes | yes |  |  | the cost-model indicates that interleaving is not beneficial; vectorized loop (vectorization width: 4, interleaved count: 1); vectorization and interleaving are |
| 25 `for (int p = 0; p < HW; p++)` | 25-26 | 24.8 % | 182 | 0 | 66 | yes | yes |  |  | the cost-model indicates that interleaving is not beneficial; vectorized loop (vectorization width: 4, interleaved count: 1); vectorization and interleaving are |
| 29 `for (int c = 0; c < CO; c++)` | 29-30 | 16.0 % | 118 | 0 | 0 | no | yes | yes | **YES** | - |
| 21 `for (int c = 0; c < C1; c++)` | 21-23 | 0.0 % | 0 | 0 | 0 | no |  | yes |  | - |
| 24 `for (int c = 0; c < C2; c++)` | 24-26 | 0.0 % | 0 | 0 | 0 | no |  | yes |  | - |
