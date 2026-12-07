# compile-1 report: x009_box_blur_clamp.c  kernel lines 1-73  kernel ticks 250332  (outside any loop: 6)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 31 `for (dx = -R; dx <= R; dx++) {` | 31-34 | 57.5 % | 144,000 | 0 | 0 | no | yes | yes | **YES** | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial and is explicitly disabled or interl |
| 29 `for (dy = -R; dy <= R; dy++) {` | 29-35 | 15.8 % | 39,600 | 0 | 0 | no | yes | yes | **YES** | - |
| 59 `for (k = y - R; k <= y + R; k++) {` | 59-62 | 12.9 % | 32,400 | 0 | 0 | no | yes | yes | **YES** | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial and is explicitly disabled or interl |
| 44 `while (k <= x + R) {` | 44-52 | 7.5 % | 18,720 | 0 | 0 | no | yes | yes | **YES** | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial and is explicitly disabled or interl |
| 56 `for (y = H - 1; y >= 0; y--) {` | 56-65 | 2.0 % | 5,040 | 0 | 0 | no |  | yes |  | - |
| 27 `for (x = 0; x < W; x++) {` | 27-37 | 1.7 % | 4,320 | 0 | 0 | no |  | yes |  | - |
| 41 `for (x = 0; x < W; x++) {` | 41-54 | 1.1 % | 2,808 | 0 | 0 | no |  | yes |  | - |
| 23 `for (x = 0; x < W; x++)` | 23-24 | 0.7 % | 1,728 | 0 | 96 | yes |  |  |  | the cost-model indicates that interleaving is not beneficial and is explicitly disabled or interleave count is set to 1; vectorized loop (vectorization width: 8 |
| 68 `for (x = 0; x < W; x++)` | 68-69 | 0.6 % | 1,440 | 0 | 0 | no |  | yes |  | value that could not be identified as reduction is used outside the loop |
| 40 `for (y = 0; y < H; y++)` | 40-54 | 0.0 % | 96 | 0 | 0 | no |  | yes |  | - |
| 22 `for (y = 0; y < H; y++)` | 22-24 | 0.0 % | 48 | 0 | 0 | no |  | yes |  | - |
| 26 `for (y = 0; y < H; y++)` | 26-37 | 0.0 % | 48 | 0 | 0 | no |  | yes |  | - |
| 67 `for (y = 0; y < H; y++)` | 67-69 | 0.0 % | 48 | 0 | 0 | no |  | yes |  | - |
| 55 `for (x = W - 1; x >= 0; x--)` | 55-65 | 0.0 % | 30 | 0 | 0 | no |  | yes |  | - |
