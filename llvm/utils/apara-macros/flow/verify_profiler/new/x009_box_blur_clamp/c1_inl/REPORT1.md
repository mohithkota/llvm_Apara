# compile-1 report: x009_box_blur_clamp.c  kernel lines 1-73  kernel ticks 35052  (outside any loop: 6)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 27 `for (x = 0; x < W; x++) {` | 27-37 | 34.2 % | 12,000 | 0 | 480 | no | yes | yes | **YES** | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; the cost-model indicates that inter |
| 59 `for (k = y - R; k <= y + R; k++) {` | 59-62 | 21.9 % | 7,680 | 0 | 0 | no | yes | yes | **YES** | - |
| 31 `for (dx = -R; dx <= R; dx++) {` | 31-34 | 17.1 % | 6,000 | 0 | 240 | no | yes | yes | **YES** | - |
| 56 `for (y = H - 1; y >= 0; y--) {` | 56-65 | 15.1 % | 5,280 | 0 | 0 | no | yes | yes | **YES** | could not determine number of loop iterations |
| 68 `for (x = 0; x < W; x++)` | 68-69 | 4.1 % | 1,440 | 0 | 0 | no | yes | yes | **YES** | value that could not be identified as reduction is used outside the loop |
| 41 `for (x = 0; x < W; x++) {` | 41-54 | 3.3 % | 1,170 | 0 | 0 | no |  | yes |  | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; the cost-model indicates that inter |
| 44 `while (k <= x + R) {` | 44-52 | 3.3 % | 1,170 | 0 | 0 | no |  | yes |  | - |
| 26 `for (y = 0; y < H; y++)` | 26-37 | 0.2 % | 72 | 0 | 120 | no |  | yes |  | - |
| 40 `for (y = 0; y < H; y++)` | 40-54 | 0.2 % | 60 | 0 | 0 | no |  | yes |  | - |
| 22 `for (y = 0; y < H; y++)` | 22-24 | 0.1 % | 48 | 0 | 0 | no |  | yes |  | - |
| 23 `for (x = 0; x < W; x++)` | 23-24 | 0.1 % | 48 | 0 | 0 | yes |  |  |  | the cost-model indicates that interleaving is not beneficial; vectorized loop (vectorization width: 8, interleaved count: 1); vectorization and interleaving are |
| 67 `for (y = 0; y < H; y++)` | 67-69 | 0.1 % | 48 | 0 | 0 | no |  | yes |  | - |
| 55 `for (x = W - 1; x >= 0; x--)` | 55-65 | 0.1 % | 30 | 0 | 0 | no |  | yes |  | - |
| 29 `for (dy = -R; dy <= R; dy++) {` | 29-35 | 0.0 % | 0 | 0 | 0 | no |  | yes |  | - |
