# compile-1 report: dg001_hist_clamp.c  kernel lines 38-252  kernel ticks 2366  (outside any loop: 18)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 84 `for (int32_t i = 0; i < NPIX; i += 16) {` | 84-103 | 71.8 % | 1,699 | 0 | 144 | no | yes | yes | **YES** | instruction cannot be vectorized |
| 65 `for (int32_t b = 0; b < 40; b++) {` | 65-82 | 14.8 % | 351 | 0 | 0 | no | yes | yes | **YES** | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; the cost-model indicates that inter |
| 59 `for (int32_t v = 0; v < 256; v++) {` | 59-64 | 12.6 % | 298 | 0 | 32 | no | yes | yes | **YES** | - |
