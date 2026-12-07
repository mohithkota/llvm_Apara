# compile-1 report: dg001_hist_clamp.c  kernel lines 38-251  kernel ticks 1710  (outside any loop: 146)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 67 `for (int32_t i = 0; i < NPIX; i += 16) {` | 67-102 | 71.1 % | 1,216 | 0 | 128 | no | yes | yes | **YES** | instruction cannot be vectorized |
| 51 `for (int32_t v = 0; v < 256; v++) {` | 51-56 | 17.8 % | 304 | 0 | 32 | no | yes | yes | **YES** | - |
| 57 `for (int32_t b = 0; b < 40; b++) {` | 57-66 | 2.6 % | 44 | 0 | 0 | no | yes | yes | **YES** | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; interleaved loop (interleaved count |
