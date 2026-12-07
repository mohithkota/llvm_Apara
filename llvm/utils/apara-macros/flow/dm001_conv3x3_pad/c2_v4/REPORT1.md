# compile-1 report: dm001_conv3x3_pad.c  kernel lines 26-58  kernel ticks 241  (outside any loop: 0)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 31 `for (int kr = 0; kr < 3; kr++) {` | 31-36 | 50.0 % | 120 | 296 | 52 | no | yes |  |  | - |
| 35 `for (int L = 2; L <= 5; L++) K[kr][L] = ` | 35-35 | 25.0 % | 60 | 148 | 26 | no | yes |  |  | - |
| 45 `for (int L = 2; L <= 5; L++) {` | 45-56 | 25.0 % | 60 | 148 | 26 | no | yes |  |  | - |
| 38 `for (int s = -4; s < W; s += 4) {       ` | 38-57 | 0.0 % | 0 | 0 | 0 | no |  | yes |  | - |
| 41 `for (int w = 0; w < H; w++) win[w] = win` | 41-41 | 0.0 % | 0 | 0 | 0 | no |  | yes |  | - |
| 43 `for (int r = 0; r < H; r++)` | 43-61 | 0.0 % | 0 | 0 | 0 | no |  | yes |  | - |
| 50 `for (int kr = 0; kr < 3; kr++) {` | 50-54 | 0.0 % | 0 | 0 | 0 | no |  | yes |  | - |
