# compile-1 report: dg001_hist_clamp.c  kernel lines 37-56  kernel ticks 16148  (outside any loop: 2)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 40 `for (int32_t i = 0; i < NPIX; i++) {` | 40-50 | 98.7 % | 15,945 | 0 | 0 | no | yes | yes | **YES** | - |
| 52 `for (int32_t b = 1; b < NB; b++)` | 52-54 | 1.1 % | 180 | 0 | 0 | no |  | yes |  | value that could not be identified as reduction is used outside the loop |
| 38 `for (int32_t b = 0; b < NB; b++)` | 38-39 | 0.1 % | 21 | 0 | 0 | yes |  |  |  | the cost-model indicates that interleaving is not beneficial and is explicitly disabled or interleave count is set to 1; vectorized loop (vectorization width: 4 |
