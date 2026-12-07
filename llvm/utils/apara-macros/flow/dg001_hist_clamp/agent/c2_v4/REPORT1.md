# compile-1 report: dg001_hist_clamp.c  kernel lines 38-103  kernel ticks 2734  (outside any loop: 31)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 61 `for (int32_t i = 0; i < NPIX; i += 8) {` | 61-95 | 84.3 % | 2,304 | 0 | 128 | no | yes | yes | **YES** | instruction cannot be vectorized |
| 99 `for (int32_t b = 1; b < NB; b++)` | 99-101 | 6.6 % | 180 | 0 | 0 | no | yes | yes | **YES** | value that could not be identified as reduction is used outside the loop |
| 96 `for (int32_t b = 0; b < NB; b++)` | 96-97 | 6.2 % | 170 | 0 | 0 | no |  | yes |  | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; the cost-model indicates that inter |
| 51 `for (int32_t b = 0; b < 40; b++) {` | 51-60 | 1.6 % | 44 | 0 | 0 | no |  | yes |  | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; interleaved loop (interleaved count |
| 39 `for (int32_t b = 0; b < NB; b++)` | 39-40 | 0.2 % | 5 | 0 | 0 | no |  | yes |  | - |
