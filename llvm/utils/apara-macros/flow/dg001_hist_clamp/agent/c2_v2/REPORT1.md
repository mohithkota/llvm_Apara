# compile-1 report: dg001_hist_clamp.c  kernel lines 38-114  kernel ticks 2875  (outside any loop: 28)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 61 `for (int32_t i = 0; i < NPIX; i += 8) {` | 61-103 | 89.0 % | 2,560 | 0 | 384 | no | yes | yes | **YES** | instruction cannot be vectorized |
| 110 `for (int32_t b = 1; b < NB; b++)` | 110-112 | 6.3 % | 180 | 0 | 0 | no | yes | yes | **YES** | value that could not be identified as reduction is used outside the loop |
| 104 `for (int32_t k = 0; k < 40; k += 4) {` | 104-108 | 2.4 % | 70 | 0 | 80 | no |  | yes |  | instruction cannot be vectorized |
| 51 `for (int32_t b = 0; b < 40; b++) {` | 51-60 | 1.0 % | 30 | 0 | 0 | no |  | yes |  | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; interleaved loop (interleaved count |
| 39 `for (int32_t b = 0; b < NB; b++)` | 39-40 | 0.2 % | 7 | 0 | 0 | no |  | yes |  | - |
