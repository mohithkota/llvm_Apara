# compile-1 report: dg001_hist_clamp.c  kernel lines 38-227  kernel ticks 1893  (outside any loop: 145)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 68 `for (int32_t i = 0; i < NPIX; i += 8) {` | 68-78 | 67.6 % | 1,280 | 0 | 128 | no | yes | yes | **YES** | instruction cannot be vectorized |
| 51 `for (int32_t v = 0; v < 256; v++) {` | 51-56 | 22.4 % | 424 | 0 | 0 | no | yes | yes | **YES** | - |
| 57 `for (int32_t b = 0; b < 40; b++) {` | 57-66 | 2.3 % | 44 | 0 | 0 | no |  | yes |  | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; interleaved loop (interleaved count |
