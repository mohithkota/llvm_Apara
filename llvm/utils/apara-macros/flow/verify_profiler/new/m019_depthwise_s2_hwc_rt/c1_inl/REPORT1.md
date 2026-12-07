# compile-1 report: m019_depthwise_s2_hwc_rt.c  kernel lines 1-94  kernel ticks 48540  (outside any loop: 10)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 38 `for (int kx = 0; kx < 3; kx++) {` | 38-43 | 42.5 % | 20,640 | 0 | 0 | no | yes | yes | **YES** | - |
| 22 `for (int c = 0; c < g_c; c++)` | 22-23 | 16.7 % | 8,112 | 0 | 0 | no | yes | yes | **YES** | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; interleaved loop (interleaved count |
| 68 `for (int c = 0; c < nc; c++)` | 68-69 | 15.5 % | 7,532 | 0 | 0 | no | yes | yes | **YES** | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; interleaved loop (interleaved count |
| 86 `for (int c = 0; c < g_c; c++) {` | 86-90 | 8.5 % | 4,116 | 0 | 0 | no | yes | yes | **YES** | value that could not be identified as reduction is used outside the loop; could not determine number of loop iterations |
| 61 `for (int ox = 0; ox < ow; ox++) {` | 61-70 | 7.4 % | 3,598 | 0 | 0 | no | yes | yes | **YES** | - |
| 35 `for (int c = 0; c < nc; c++) {` | 35-45 | 4.2 % | 2,016 | 0 | 0 | no |  | yes |  | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; the cost-model indicates that inter |
| 37 `for (int ky = 0; ky < 3; ky++)` | 37-43 | 1.8 % | 896 | 0 | 0 | no |  | yes |  | - |
| 21 `for (int x = 0; x < g_w; x++)` | 21-23 | 1.0 % | 507 | 0 | 338 | no |  | yes |  | - |
| 57 `for (int oy = 0; oy < oh; oy++) {` | 57-71 | 1.0 % | 463 | 0 | 0 | no |  | yes |  | - |
| 26 `for (int c = 0; c < g_c; c++)` | 26-27 | 0.3 % | 168 | 0 | 72 | no |  | yes |  | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; interleaved loop (interleaved count |
| 34 `for (int ox = 0; ox < ow; ox++)` | 34-45 | 0.2 % | 98 | 0 | 0 | no |  | yes |  | - |
| 85 `for (int ox = 0; ox < ow; ox++)` | 85-90 | 0.2 % | 98 | 0 | 0 | no |  | yes |  | - |
| 53 `for (int c = 0; c < nc; c++)` | 53-54 | 0.1 % | 70 | 0 | 0 | no |  | yes |  | - |
| 24 `for (int ky = 0; ky < 3; ky++)` | 24-27 | 0.1 % | 57 | 0 | 120 | no |  | yes |  | - |
| 20 `for (int y = 0; y < g_h; y++)` | 20-23 | 0.1 % | 52 | 0 | 130 | no |  | yes |  | - |
| 52 `for (int ox = 0; ox < ow; ox++)` | 52-54 | 0.1 % | 28 | 0 | 0 | no |  | yes |  | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; the cost-model indicates that inter |
| 33 `for (int oy = 0; oy < oh; oy++)` | 33-45 | 0.0 % | 21 | 0 | 0 | no |  | yes |  | - |
| 56 `for (int kx = 0; kx < 3; kx++)` | 56-71 | 0.0 % | 21 | 0 | 0 | no |  | yes |  | - |
| 51 `for (int oy = 0; oy < oh; oy++)` | 51-54 | 0.0 % | 14 | 0 | 0 | no |  | yes |  | - |
| 84 `for (int oy = 0; oy < oh; oy++)` | 84-90 | 0.0 % | 14 | 0 | 0 | no |  | yes |  | - |
| 55 `for (int ky = 0; ky < 3; ky++)` | 55-71 | 0.0 % | 9 | 0 | 0 | no |  | yes |  | - |
| 25 `for (int kx = 0; kx < 3; kx++)` | 25-27 | 0.0 % | 0 | 0 | 0 | no |  | yes |  | - |
