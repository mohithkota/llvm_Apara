# compile-1 report: dg001_hist_clamp.c  kernel lines 38-88  kernel ticks 2156  (outside any loop: 23)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 70 `for (int32_t i = 0; i < NPIX; i += 8) {` | 70-80 | 60.9 % | 1,312 | 0 | 128 | no | yes | yes | **YES** | instruction cannot be vectorized |
| 53 `for (int32_t v = 0; v < 256; v++) {` | 53-58 | 19.5 % | 421 | 0 | 0 | no | yes | yes | **YES** | - |
| 84 `for (int32_t b = 1; b < NB; b++)` | 84-86 | 8.3 % | 180 | 0 | 0 | no | yes | yes | **YES** | value that could not be identified as reduction is used outside the loop |
| 81 `for (int32_t b = 0; b < NB; b++)` | 81-82 | 7.9 % | 170 | 0 | 0 | no | yes | yes | **YES** | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; the cost-model indicates that inter |
| 59 `for (int32_t b = 0; b < 40; b++) {` | 59-68 | 2.0 % | 44 | 0 | 0 | no |  | yes |  | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; interleaved loop (interleaved count |
| 39 `for (int32_t b = 0; b < NB; b++)` | 39-40 | 0.2 % | 5 | 0 | 0 | no |  | yes |  | - |
