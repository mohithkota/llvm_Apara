# compile-1 report: dm001_conv3x3_pad.c  kernel lines 18-48  kernel ticks 779  (outside any loop: 0)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 36 `for (int j = 0; j < 8; j++) {` | 36-47 | 60.1 % | 468 | 0 | 0 | no | yes | yes | **YES** | - |
| 38 `for (int kr = 0; kr < 3; kr++) {` | 38-45 | 30.0 % | 234 | 0 | 0 | no | yes | yes | **YES** | - |
| 34 `for (int r = 0; r < H; r++)` | 34-47 | 5.0 % | 39 | 0 | 13 | no |  | yes |  | - |
| 35 `for (int b = 0; b < W; b += 8)` | 35-47 | 1.8 % | 14 | 0 | 0 | no |  | yes |  | value that could not be identified as reduction is used outside the loop; could not determine number of loop iterations |
| 23 `for (int kr = 0; kr < 3; kr++) {` | 23-33 | 1.5 % | 12 | 0 | 0 | no |  | yes |  | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; the cost-model indicates that inter |
| 25 `for (int j = 0; j < 8; j++) {` | 25-30 | 1.5 % | 12 | 0 | 0 | no |  | yes |  | - |
