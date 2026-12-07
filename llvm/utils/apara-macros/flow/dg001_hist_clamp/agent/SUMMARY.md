# dg001_hist_clamp: APARA-C result

Best correct version: v13 (agent/v13/dg001_hist_clamp.c, kernel agent/k13.c): **1,556 kernel ticks, IPB 6.10** vs original 13,053 ticks / IPB 1.51 (8.4x fewer ticks; kernel instructions 19,740 -> 9,484). check2.py: VERDICT CORRECT.

## What it does
1. reciprocal multiply instead of divide: M35 = 35*ceil(2^22/width) once; bucket = clamp((v*M35 + K)>>22, 0, 36), K = 2^22 - lo*M35 (exact: 8925*255 < 2^22).
2. 256-entry u8 lookup table bucket[v] built once (unrolled 32), clamps with ap_cmov_gt/lt_i64 (branch free).
3. pixels read as 8-byte words (ap_ld_be64), bytes split with ap_slice (8 per word), 8 SEPARATE u8 sub-histograms h0..h7 (one per byte position) so the 8 read-modify-writes of a word are independent; pixel loop unrolled x4.
4. merge of the 8 sub-histograms + argmax fully unrolled and branch free: key=(count<<6)+(63-b), pairwise max tree using ap_cmov_gt_i64 (sub + cmov); first-max tie rule preserved; g_maxbin = 63-(key&63).

## Instruction mix in the kernel (executed): `+` 3984, $ld 2208, $st 1456, $slice 1024, $cmov 512, `>>` 256, branches 44 (original: + 4535, ? 2510, $cast 2255, $ld 2120, - 2051, << 1060, | 1024, $st 1024, & 991, * 939, / 939, ^ 256, $cmov 36).
Time split: pixel loop 1216 ticks, LUT build 296, init/merge/argmax ~44.

## Which APARA instructions mattered
- word load + $slice (1024 slices, 128 word loads) instead of byte loads and casts: removes the $cast/& work.
- $cmov (clamps in LUT build, argmax tree): replaced 2,500 branches by a handful; branch-free clamp after multiply removed register copies.
- Combination that gave the big step: branch free + private sub-histograms (independence) + LUT (1 load replaces 6 ALU ops).
- $dot, $pack, $vreduce, vector $v ops did not fit: the work is data-dependent indexed memory update (histogram); vreduce_max needs lane values in element order but u16 memory lanes are byte-swapped, and no lane-wise max exists (argmax done with cmov tree). Vector merge of sub-histograms (v2) was WRONG (byte order inside u16 lanes + lane overflow).

## What did not work
single interleaved histogram array (alias serialisation, 4647/2171), more unroll (spills), 16 arrays (IMEM / spills), hand software pipelining (register pressure, 1808), 4 u16 arrays (1843), add-chain LUT build (LLVM undoes it).

## What the compiler still does badly (C cannot fix)
- no alias knowledge between distinct-index accesses of one array, and macros carry no memory info: forces separate arrays.
- an add per memory access for local arrays ([base_reg + 0] only; base+idx added every time): 2 extra ALU ops per pixel and 8+ hoisted base registers -> spills when unrolled further.
- register allocation: 31 registers; unroll 8 spills; manual pipelining makes casts/stack adds.
- limit: 4 memory ops per bundle; 3.1 mem ops/pixel -> ~800-tick floor for this design; achieved 1216 for the pixel loop (latency ld 3 + chains).
- IMEM 4096 words = ~512 bundles prevents full unrolling of the 1024-pixel loop.
- 128-bit/vector-widening macros crash, so byte->short widening for vector merges is unavailable.
