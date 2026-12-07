# compile-1 report: dm001_conv3x3_pad.c  kernel lines 26-48  kernel ticks 4474  (outside any loop: 0)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 41 `for (int kr = 0; kr < 3; kr++) {` | 41-45 | 49.3 % | 2,206 | 346 | 654 | no | yes |  |  | - |
| 37 `for (int L = 2; L <= 5; L++) {` | 37-47 | 39.5 % | 1,768 | 198 | 78 | no | yes |  |  | - |
| 36 `for (int r = 0; r < H; r++)             ` | 36-53 | 10.4 % | 467 | 0 | 2 | no | yes | yes | **YES** | instruction cannot be vectorized |
| 35 `for (int s = -4; s < W; s += 4)         ` | 35-53 | 0.4 % | 20 | 0 | 20 | no |  | yes |  | - |
| 30 `for (int kr = 0; kr < 3; kr++) {` | 30-34 | 0.2 % | 9 | 0 | 0 | no |  | yes |  | - |
| 33 `for (int L = 2; L <= 5; L++) K[kr][L] = ` | 33-33 | 0.1 % | 4 | 0 | 0 | no |  | yes |  | - |
