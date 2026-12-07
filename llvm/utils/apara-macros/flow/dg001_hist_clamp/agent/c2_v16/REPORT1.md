# compile-1 report: dg001_hist_clamp.c  kernel lines 38-223  kernel ticks 2325  (outside any loop: 146)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 55 `for (int32_t i = 0; i < NPIX; i += 16) {` | 55-74 | 79.8 % | 1,856 | 0 | 128 | no | yes | yes | **YES** | instruction cannot be vectorized |
| 45 `for (int32_t v = 0; v < 256; v++) {` | 45-50 | 13.4 % | 312 | 0 | 0 | no | yes | yes | **YES** | - |
| 51 `for (int32_t b = 0; b < 160; b++) {` | 51-54 | 0.5 % | 11 | 0 | 0 | yes |  |  |  | the cost-model indicates that interleaving is not beneficial; vectorized loop (vectorization width: 8, interleaved count: 1); vectorization and interleaving are |
