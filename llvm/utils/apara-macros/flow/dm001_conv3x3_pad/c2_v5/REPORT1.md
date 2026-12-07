# compile-1 report: dm001_conv3x3_pad.c  kernel lines 26-57  kernel ticks 195  (outside any loop: 0)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 31 `for (int kr = 0; kr < 3; kr++) {` | 31-36 | 50.0 % | 98 | 296 | 38 | no | yes |  |  | - |
| 35 `for (int L = 2; L <= 5; L++) K[kr][L] = ` | 35-35 | 25.0 % | 49 | 148 | 19 | no | yes |  |  | - |
| 45 `for (int L = 2; L <= 5; L++) {` | 45-55 | 25.0 % | 49 | 148 | 19 | no | yes |  |  | - |
| 38 `for (int s = -4; s < W; s += 4) {       ` | 38-56 | 0.0 % | 0 | 0 | 0 | no |  | yes |  | - |
| 41 `for (int w = 0; w < H; w++) win[w] = win` | 41-41 | 0.0 % | 0 | 0 | 0 | no |  | yes |  | - |
| 43 `for (int r = 0; r < H; r++)` | 43-60 | 0.0 % | 0 | 0 | 0 | no |  | yes |  | - |
| 52 `for (int kr = k0 + 1; kr <= k1; kr++)` | 52-53 | 0.0 % | 0 | 0 | 0 | no |  | yes |  | - |
