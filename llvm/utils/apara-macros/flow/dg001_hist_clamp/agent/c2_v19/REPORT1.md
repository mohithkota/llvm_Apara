# compile-1 report: dg001_hist_clamp.c  kernel lines 38-270  kernel ticks 1969  (outside any loop: 160)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 87 `for (int32_t i = 0; i < NPIX - 8; i += 8` | 87-113 | 74.2 % | 1,461 | 0 | 127 | no | yes | yes | **YES** | instruction cannot be vectorized |
| 51 `for (int32_t v = 0; v < 256; v++) {` | 51-56 | 15.4 % | 304 | 0 | 32 | no | yes | yes | **YES** | - |
| 57 `for (int32_t b = 0; b < 40; b++) {` | 57-66 | 2.2 % | 44 | 0 | 0 | no | yes | yes | **YES** | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; interleaved loop (interleaved count |
