# compile-1 report: dg001_hist_clamp.c  kernel lines 38-104  kernel ticks 2416  (outside any loop: 32)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 62 `for (int32_t i = 0; i < NPIX; i += 8) {` | 62-96 | 82.1 % | 1,984 | 0 | 128 | no | yes | yes | **YES** | instruction cannot be vectorized |
| 100 `for (int32_t b = 1; b < NB; b++)` | 100-102 | 7.5 % | 180 | 0 | 0 | no | yes | yes | **YES** | value that could not be identified as reduction is used outside the loop |
| 97 `for (int32_t b = 0; b < NB; b++)` | 97-98 | 7.0 % | 170 | 0 | 0 | no | yes | yes | **YES** | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; the cost-model indicates that inter |
| 51 `for (int32_t b = 0; b < 40; b++) {` | 51-60 | 1.8 % | 44 | 0 | 0 | no |  | yes |  | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; interleaved loop (interleaved count |
| 39 `for (int32_t b = 0; b < NB; b++)` | 39-40 | 0.2 % | 6 | 0 | 0 | no |  | yes |  | - |
