# af045f6e_c05_fnv_hash: candidates (kernel ticks from watch.sh; compile 1 = 905)

serial xor-multiply chain, 2 bundles / byte; floor about 400 bundles for one chain. fusei_full (unroll(full)) constant-folded the whole kernel (total 31 ticks, kernel markers vanish): check2 crashed with ZeroDivision, so not counted; run PASS but not verified by check2.

| candidate | defines | blocks | families in machine code | types | correct | kernel ticks | IPB |
|---|---|---|---|---|---|---|---|
| fuse2 | FUSE2 | B8 h and g chains interleaved in one loop |  | u32 | yes | 495 | 3.17 |
| fuse2_word | FUSE2 WORD | B8 + B1 ld_be64 + B7 $slice bytes | $slice | u32 / u8 lanes | yes | 538 | 2.83 |
| fuse2_unr8 | FUSE2 UNR8 | B8 + unroll_count(8) |  | u32 | yes | 500 | 3.20 |
| dedup | DEDUP | B2 g = h (identical second hash reused) |  | u32 | yes | 483 | 2.24 |
| fusei | FUSEI | B8 + init loop fused (byte kept in register, no reload) |  | u32 | yes | 500 | 5.16 |
| fusei_unr8 **BEST** | FUSEI UNR8 | B8 + fused init + unroll_count(8) |  | u32 | yes | 450 | 3.83 |

Best: fusei_unr8 450 ticks (c1 905, x2.01).
Planner top-3 analogues measured: fuse2_word=538, fuse2=495, fuse2=495; best of them 495 -> gap 10.0 %; hit (within 5 %): False.
