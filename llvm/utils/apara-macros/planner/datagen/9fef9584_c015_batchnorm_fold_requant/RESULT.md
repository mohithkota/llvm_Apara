# 9fef9584_c015_batchnorm_fold_requant: candidates (kernel ticks from watch.sh; compile 1 = 4373)

planner top-3 (dot+cmov+vreduce+vector+wide) all measured slower or small; the winners are algebraic sharing (B2) and checksum reassociation (B3).

| candidate | defines | blocks | families in machine code | types | correct | kernel ticks | IPB |
|---|---|---|---|---|---|---|---|
| cmov | CMOV | B6 $cmov for /256 and clamps | $cmov | i32 | yes | 4945 | 5.29 |
| csr | CSR | B3 checksum reassociated (independent products by 31^k) | $cmov | u32 | yes | 4169 | 6.21 |
| share | SHARE | B2 ref pass folded into apply: (in-mean)*m+beta*256 == in*fm+fb exactly | $cmov | i32 | yes | 2803 | 5.75 |
| dotw | DOTW CMOV | B1 ld_be32+B7 slices, per-channel word pack(fm,fb), B13 $dot_vi32 of pack(in,1), B6 | $cmov, $pack, $slice, $dot | vi32 lanes | yes | 7410 | 2.20 |
| share_wide | SHARE WIDE | B2 + B1/B7 byte slices | $cmov, $slice | i32 | yes | 2937 | 5.80 |
| share_csr | SHARE CSR | B2 + B3 | $cmov | i32 | yes | 2731 | 6.27 |
| share_csr_wide | SHARE CSR WIDE | B2+B3+B1/B7 | $cmov, $slice | i32 | yes | 2757 | 6.47 |
| share_csr_cmov | SHARE CSR CMOV | B2+B3+B6 | $cmov | i32 | yes | 3253 | 5.63 |
| share_csr_unrc **BEST** | SHARE CSR UNRC | B2+B3+full unroll of channel loop | $cmov | i32 | yes | 2725 | 6.36 |

Best: share_csr_unrc 2725 ticks (c1 4373, x1.60).
Planner top-3 analogues measured: dotw=7410, cmov=4945, share_wide=2937; best of them 2937 -> gap 7.8 %; hit (within 5 %): False.
