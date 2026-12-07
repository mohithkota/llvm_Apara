# compile-1 report: dg001_hist_clamp.c  kernel lines 38-288  kernel ticks 1749  (outside any loop: 153)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 129 `for (int32_t i = 0; i < NPIX; i += 8) {` | 129-139 | 69.5 % | 1,216 | 0 | 128 | no | yes | yes | **YES** | instruction cannot be vectorized |
| 52 `for (int32_t v = 0; v < 256; v += 16) {` | 52-117 | 19.2 % | 336 | 0 | 16 | no | yes | yes | **YES** | - |
| 118 `for (int32_t b = 0; b < 40; b++) {` | 118-127 | 2.5 % | 44 | 0 | 0 | no | yes | yes | **YES** | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; interleaved loop (interleaved count |
