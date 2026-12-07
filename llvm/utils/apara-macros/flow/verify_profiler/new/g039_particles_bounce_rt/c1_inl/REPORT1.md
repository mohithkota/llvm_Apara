# compile-1 report: g039_particles_bounce_rt.c  kernel lines 1-125  kernel ticks 258700  (outside any loop: 26328)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 43 `for (int i = 0; i < g_np; i++) {` | 43-69 | 58.3 % | 150,700 | 0 | 0 | no | yes | yes | **YES** | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; the cost-model indicates that inter |
| 93 `while (s < g_steps) {` | 93-101 | 30.4 % | 78,750 | 0 | 0 | no | yes | yes | **YES** | value that could not be identified as reduction is used outside the loop |
| 88 `while (i < g_np) {` | 88-109 | 0.5 % | 1,200 | 0 | 100 | no | yes | yes | **YES** | - |
| 42 `for (int s = 0; s < g_steps; s++) {` | 42-70 | 0.4 % | 1,000 | 0 | 200 | no | yes | yes | **YES** | - |
| 27 `for (int i = 0; i < g_np; i++) {` | 27-37 | 0.2 % | 636 | 0 | 182 | no | yes | yes | **YES** | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is not beneficial; the cost-model indicates that inter |
| 120 `for (int i = 0; i < g_np; i++)` | 120-121 | 0.0 % | 86 | 0 | 97 | yes | yes |  |  | the cost-model indicates that interleaving is not beneficial; vectorized loop (vectorization width: 4, interleaved count: 1); vectorization and interleaving are |
