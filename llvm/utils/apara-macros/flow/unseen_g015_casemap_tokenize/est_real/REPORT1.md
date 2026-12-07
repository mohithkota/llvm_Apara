# compile-1 report: g015_casemap_tokenize.c  kernel lines 1-145  kernel ticks 57015  (outside any loop: 4894)

| loop line | lines | kernel share | ticks (innermost) | $dot exec | word loads | vectorized | hot | failed | SELECTED | compiler says |
|---|---|---|---|---|---|---|---|---|---|---|
| 102 `for (int i = 0; i <= N; i++) {` | 102-124 | 23.7 % | 13,506 | 0 | 0 | no | yes | yes | **YES** | value that could not be identified as reduction is used outside the loop |
| 27 `for (int k = 0; k < len && i < N; k++, i` | 27-40 | 18.1 % | 10,304 | 0 | 115 | no | yes | yes | **YES** | - |
| 70 `while (i < N && !is_sep(g_text[i])) {` | 70-77 | 16.4 % | 9,360 | 0 | 0 | no | yes | yes | **YES** | value that could not be identified as reduction is used outside the loop; could not determine number of loop iterations |
| 94 `for (int i = 0; i < N; i++)` | 94-96 | 9.5 % | 5,400 | 0 | 0 | no | yes | yes | **YES** | could not determine number of loop iterations |
| 42 `for (int k = 0; k < nsep && i < N; k++, ` | 42-43 | 6.2 % | 3,536 | 0 | 0 | no | yes | yes | **YES** | value that could not be identified as reduction is used outside the loop; could not determine number of loop iterations |
| 24 `while (i < N) {` | 24-45 | 4.6 % | 2,637 | 0 | 745 | no | yes | yes | **YES** | - |
| 63 `while (i < N && is_sep(g_text[i]))` | 63-64 | 3.3 % | 1,904 | 0 | 0 | no | yes | yes | **YES** | could not determine number of loop iterations |
| 140 `for (int i = 0; i < N; i++)` | 140-141 | 2.8 % | 1,607 | 0 | 672 | no | yes | yes | **YES** | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is beneficial but is explicitly disabled or interleave |
| 127 `for (int t = 0; t < nt; t++)` | 127-129 | 2.4 % | 1,377 | 0 | 0 | no | yes | yes | **YES** | could not determine number of loop iterations |
| 62 `while (i < N) {` | 62-83 | 2.2 % | 1,260 | 0 | 0 | no | yes | yes | **YES** | - |
| 55 `for (int i = 0; i < N; i++) {` | 55-58 | 2.0 % | 1,148 | 0 | 0 | no | yes | yes | **YES** | the cost-model indicates that vectorization is not beneficial; the cost-model indicates that interleaving is beneficial but is explicitly disabled or interleave |
| 90 `for (int c = 0; c < 256; c++)` | 90-91 | 0.1 % | 64 | 0 | 0 | yes |  |  |  | the cost-model indicates that interleaving is not beneficial and is explicitly disabled or interleave count is set to 1; vectorized loop (vectorization width: 8 |
| 92 `for (int k = 0; k < 26; k++)` | 92-93 | 0.0 % | 18 | 0 | 0 | yes |  |  |  | the cost-model indicates that interleaving is not beneficial and is explicitly disabled or interleave count is set to 1; vectorized loop (vectorization width: 8 |
