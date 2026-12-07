# c03_conv1d: candidates (kernel ticks from watch.sh; compile 1 = 6106)

72 % of the kernel is the reference check loop (tap-outer, memory accumulator acc[]), not the conv loop; the best candidate applies the planner's families (dot+pack+wide) to BOTH loops. Static acc[] must stay stored (harness compares it): dead-store version was flagged NOT CORRECT (fix attempt 1: stores kept, then verified by a read pass = CORRECT).

| candidate | defines | blocks | families in machine code | types | correct | kernel ticks | IPB |
|---|---|---|---|---|---|---|---|
| slice | SLICE | B1 ld_be64 + B7 $slice, scalar mul (4 outputs/block, window in regs B2) | $cmov, $slice | i16 x i8 -> i32 | yes | 5834 | 6.29 |
| dot | DOT | B1 word windows (shifted words) + B13 $dot_vi16, 4 outputs/block | $cmov, $dot | vi16 lanes | yes | 5350 | 6.07 |
| dot_pack | DOT PACK32 | as dot, half-block shift by $pack 64_32 | $cmov, $dot, $pack, $slice | vi16 lanes | yes | 5351 | 6.06 |
| chki | CHKI | check loop interchanged (i outer, taps unrolled), acc kept as store | $cmov | i32 | yes | 2872 | 6.03 |
| chkdot | CHKDOT | check loop by word-window $dot | $dot, $cmov | vi16 | yes | 2317 | 5.58 |
| dot_chkdot | DOT CHKDOT | dot windows in both conv and check loops | $dot, $cmov | vi16 | yes | 1627 | 5.74 |
| dot_pack_chkdot **BEST** | DOT PACK32 CHKDOT | dot+pack windows in both loops | $dot, $pack, $cmov, $slice | vi16 | yes | 1591 | 5.78 |

Best: dot_pack_chkdot 1591 ticks (c1 6106, x3.84).
Planner top-3 analogues measured: dot_pack=5351, dot=5350, slice=5834; best of them 5350 -> gap 236.3 %; hit (within 5 %): False.

Note on the hit flag: the planner's families (dot + pack + wide_load) are exactly the best candidate's families, but the planner did not say they should also be applied to the reference check loop (72 % of the kernel); built only on the conv loop (dot_pack, 5351 ticks) the gap is 236 %. Label recorded strict (hit=false).
