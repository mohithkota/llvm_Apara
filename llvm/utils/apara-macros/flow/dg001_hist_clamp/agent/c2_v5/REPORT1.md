# compile-1 report: dg001_hist_clamp.c  kernel lines 38-87  kernel ticks 4681  (outside any loop: 26)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 45 `for (int32_t i = 0; i < NPIX; i += 8) {` | 45-79 | 93.0 % | 4,352 | 0 | 128 | no | yes | yes | **YES** | instruction cannot be vectorized |
| 83 `for (int32_t b = 1; b < NB; b++)` | 83-85 | 3.8 % | 180 | 0 | 0 | no |  | yes |  | value that could not be identified as reduction is used outside the loop |
| 80 `for (int32_t b = 0; b < NB; b++)` | 80-81 | 2.5 % | 115 | 0 | 0 | no |  | yes |  | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; interleaved loop (interleaved count |
| 39 `for (int32_t b = 0; b < NB; b++)` | 39-40 | 0.1 % | 4 | 0 | 0 | no |  | yes |  | - |
| 44 `for (int32_t b = 0; b < 320; b++) H[b] =` | 44-44 | 0.1 % | 4 | 0 | 0 | yes |  |  |  | vectorized loop (vectorization width: 8, interleaved count: 4); vectorization and interleaving are explicitly disabled, or the loop has already been vectorized |
