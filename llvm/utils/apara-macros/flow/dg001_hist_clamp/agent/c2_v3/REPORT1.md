# compile-1 report: dg001_hist_clamp.c  kernel lines 38-111  kernel ticks 2847  (outside any loop: 28)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 61 `for (int32_t i = 0; i < NPIX; i += 8) {` | 61-103 | 85.4 % | 2,432 | 0 | 384 | no | yes | yes | **YES** | instruction cannot be vectorized |
| 107 `for (int32_t b = 1; b < NB; b++)` | 107-109 | 6.3 % | 180 | 0 | 0 | no | yes | yes | **YES** | value that could not be identified as reduction is used outside the loop |
| 104 `for (int32_t b = 0; b < NB; b++)` | 104-105 | 6.0 % | 170 | 0 | 0 | no |  | yes |  | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; the cost-model indicates that inter |
| 51 `for (int32_t b = 0; b < 40; b++) {` | 51-60 | 1.1 % | 30 | 0 | 0 | no |  | yes |  | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; interleaved loop (interleaved count |
| 39 `for (int32_t b = 0; b < NB; b++)` | 39-40 | 0.2 % | 7 | 0 | 0 | no |  | yes |  | - |
