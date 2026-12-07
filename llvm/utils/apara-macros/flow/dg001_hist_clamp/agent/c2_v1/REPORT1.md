# compile-1 report: dg001_hist_clamp.c  kernel lines 38-91  kernel ticks 11048  (outside any loop: 24)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 43 `for (int32_t i = 0; i < NPIX; i += 8) {` | 43-85 | 98.1 % | 10,838 | 0 | 128 | no | yes | yes | **YES** | instruction cannot be vectorized |
| 87 `for (int32_t b = 1; b < NB; b++)` | 87-89 | 1.6 % | 180 | 0 | 0 | no |  | yes |  | value that could not be identified as reduction is used outside the loop |
| 39 `for (int32_t b = 0; b < NB; b++)` | 39-40 | 0.1 % | 6 | 0 | 0 | no |  | yes |  | - |
