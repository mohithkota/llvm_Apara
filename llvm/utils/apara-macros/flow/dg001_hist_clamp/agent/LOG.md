# dg001_hist_clamp experiment log (original kernel 13,053 ticks, IPB 1.51; kernel sources kN.c, full programs vN/)

| ver | change / why | ticks | IPB | verdict | learned |
|---|---|---|---|---|---|
| v1 | 1 word load (ap_ld_be64) + ap_slice per pixel, division replaced by reciprocal multiply (M=ceil(2^22/width), exact since 8925*255<2^22), ternary clamps | 11018 | 1.47 | CORRECT | slice needs constant bit positions -> 8 pixels written out by hand; ternaries became branches, histogram RMW serialised |
| v2 | branch-free clamp with ap_cmov (d2=min(d,width), d<0->0), 8 private sub-histograms, vadd_vu16 merge | 2843 | 6.2 | WRONG | scalar u16 elements and word loads disagree on byte order inside a lane; also lane sums overflow -> vector merge of byte/short counters is not safe as written |
| v3 | v2 with scalar merge | 2815 | 6.33 | CORRECT | 8 sub-histograms (distinct arrays) make the 8 RMWs of a word independent: big win |
| v4 | clamp AFTER the multiply (fold lo into K, 2 cmovs, no copies), u8 sub-histograms (no <<1, 128 max per array) | 2701 | 5.37 | CORRECT | fewer instr (14.5k vs 17.8k) |
| v5 | v4 but ONE array h[8*40] | 4647 | 2.95 | CORRECT | compiler cannot prove no-alias inside one array: everything serialises. Keep distinct arrays |
| v6/v7 | v4 with loop unroll_count 2 / 4 | 2381 / 2285 | 6.07/6.39 | CORRECT | overlap between iterations; spills start at 4 |
| v8 | 256-entry u8 LUT bucket[v] built once (mul, 2 cmov per entry), pixel loop = slice, ld lut, ld h, +1, st | 2122 | 4.95 | CORRECT | replaces 6 ALU ops/pixel by 1 load; IPB falls but ticks fall (fewer instr) |
| v9 | merge + argmax unrolled: key=(count<<6)+(63-b), pairwise max tree with ap_cmov_gt (sub+cmov), no branches, no second pass | 1676 | 5.68 | CORRECT | argmax loop 180 ticks -> ~0; first-max tie rule kept by key trick |
| v10 | v9, pixel unroll 8 | 1772 | 5.37 | CORRECT | spills |
| v11 | v9, LUT build unroll 16 | 1596 | 5.94 | CORRECT | |
| v12 | v9, pixel unroll 2 | 1740 | 5.52 | CORRECT | |
| v13 | v9, pixel unroll 4, LUT unroll 32  **BEST** | 1556 | 6.10 | CORRECT | pixel loop 1216 ticks, LUT build 296, rest ~44 |
| v14 | LUT unroll 64 | 1734 | 6.10 | CORRECT | too big, extra code |
| v15 | 2 words/iter, all LUT lookups first then all RMWs (batch order) | 1556 | 6.53 | CORRECT | same ticks, more instr: scheduler already does it; 4 mem ops per bundle is the real limit |
| v16 | interleaved sub-histograms hA[4b+j] with LUT pre-scaled x4 (fewer base registers) | 2171 | 4.43 | CORRECT | same-array accesses with unknown index serialise (alias) |
| v17 | v15 fully unrolled | - | - | IMEM | IMEM 4096 words = 8 words per bundle = ~512 bundles total |
| v18 | 16 sub-histograms (alternate words) | - | - | IMEM | merge of 16 arrays too big |
| v19 | hand software pipeline (lookups of next word carried in 8 registers) | 1808 | 5.75 | CORRECT | register pressure: compiler unrolls it, adds casts and sp-adds; worse |
| v20 | LUT built with 4 add chains instead of mul | 1596 | 5.96 | CORRECT | LLVM turns it back into the same code (mul already strength-reduced); 296->336 |
| v21 | 4 u16 sub-histograms | 1843 | 5.61 | CORRECT | chains of 2 pixels per array per word, shl per pixel: worse than 8 u8 arrays |
| x1 | 16 arrays in the pixel loop, merge only half (timing probe, NOT a valid program) | 2363 | - | n/a | 164 spills: more arrays/registers does not help |

Notes: v1..v21 CORRECT verdicts from check2.py (golden values identical). Slot facts seen in mcode: max 4 memory ops (ld+st) per bundle, max 2 multiplies, 8 slices/ALU per bundle.
