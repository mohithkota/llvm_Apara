# compile-1 report: dg001_hist_clamp.c  kernel lines 38-227  kernel ticks 1750  (outside any loop: 132)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 68 `for (int32_t i = 0; i < NPIX; i += 8) {` | 68-78 | 69.5 % | 1,216 | 0 | 128 | no | yes | yes | **YES** | instruction cannot be vectorized |
| 51 `for (int32_t v = 0; v < 256; v++) {` | 51-56 | 21.3 % | 372 | 0 | 88 | no | yes | yes | **YES** | - |
| 57 `for (int32_t b = 0; b < 40; b++) {` | 57-66 | 1.7 % | 30 | 0 | 0 | no |  | yes |  | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; interleaved loop (interleaved count |
