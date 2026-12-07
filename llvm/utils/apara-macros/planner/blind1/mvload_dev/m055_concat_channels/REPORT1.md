# compile-1 report: m055_concat_channels.c  kernel lines 53-74  kernel ticks 734  (outside any loop: 0)

kernel = work helpers only: concat; NOTE: left out of the kernel (reference / check / setup by name): reference; NOTE: main lines between the markers left out (setup / check loops)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 27 `for (int p = 0; p < HW; p++) {` | 27-32 | 40.2 % | 295 | 0 | 101 | yes | yes |  |  | the cost-model indicates that interleaving is not beneficial; vectorized loop (vectorization width: 4, interleaved count: 1); vectorization and interleaving are |
| 29 `for (int c = 0; c < CO; c++)` | 29-30 | 20.3 % | 149 | 0 | 51 | no | yes | yes | **YES** | - |
| 22 `for (int p = 0; p < HW; p++)` | 22-23 | 20.0 % | 147 | 0 | 98 | yes | yes |  |  | the cost-model indicates that interleaving is not beneficial; vectorized loop (vectorization width: 4, interleaved count: 1); vectorization and interleaving are |
| 25 `for (int p = 0; p < HW; p++)` | 25-26 | 19.5 % | 143 | 0 | 66 | yes | yes |  |  | the cost-model indicates that interleaving is not beneficial; vectorized loop (vectorization width: 4, interleaved count: 1); vectorization and interleaving are |
| 21 `for (int c = 0; c < C1; c++)` | 21-23 | 0.0 % | 0 | 0 | 0 | no |  | yes |  | - |
| 24 `for (int c = 0; c < C2; c++)` | 24-26 | 0.0 % | 0 | 0 | 0 | no |  | yes |  | - |
