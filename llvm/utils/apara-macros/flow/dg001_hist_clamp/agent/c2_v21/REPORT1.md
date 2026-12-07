# compile-1 report: dg001_hist_clamp.c  kernel lines 38-219  kernel ticks 1954  (outside any loop: 103)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 60 `for (int32_t i = 0; i < NPIX; i += 8) {` | 60-70 | 78.6 % | 1,536 | 0 | 128 | no | yes | yes | **YES** | instruction cannot be vectorized |
| 47 `for (int32_t v = 0; v < 256; v++) {` | 47-52 | 15.6 % | 304 | 0 | 16 | no | yes | yes | **YES** | - |
| 53 `for (int32_t b = 0; b < 40; b++) {` | 53-58 | 0.6 % | 11 | 0 | 0 | no |  | yes |  | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; interleaved loop (interleaved count |
