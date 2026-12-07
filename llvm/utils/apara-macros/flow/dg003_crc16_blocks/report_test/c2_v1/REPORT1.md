# compile-1 report: dg003_crc16_blocks.c  kernel lines 40-75  kernel ticks 3008  (outside any loop: 5)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 60 `for (int32_t j = 0; j < NBYTES / 4; j++)` | 60-68 | 38.6 % | 1,161 | 0 | 0 | no | yes | yes | **YES** | value that could not be identified as reduction is used outside the loop; instruction cannot be vectorized |
| 42 `for (int32_t i = 0; i < 256; i++) {` | 42-48 | 34.8 % | 1,048 | 0 | 0 | no | yes | yes | **YES** | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; interleaved loop (interleaved count |
| 53 `for (int32_t b = 0; b < NBLK; b++) {` | 53-56 | 17.2 % | 518 | 0 | 49 | no | yes | yes | **YES** | - |
| 51 `for (int32_t i = 0; i < BLK; i++) {` | 51-57 | 8.6 % | 259 | 0 | 25 | no |  | yes |  | - |
| 70 `for (int32_t i = NBYTES & ~3; i < NBYTES` | 70-73 | 0.3 % | 10 | 0 | 0 | no |  | yes |  | - |
| 58 `for (int32_t b = 0; b < NBLK; b++) g_crc` | 58-58 | 0.2 % | 7 | 0 | 0 | no |  | yes |  | - |
| 50 `for (int32_t b = 0; b < NBLK; b++) c[b] ` | 50-50 | 0.0 % | 0 | 0 | 0 | no |  | yes |  | - |
