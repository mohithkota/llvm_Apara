# PLAN (before any compile)
Hot loop line 43 (99% of kernel, 3108 ticks, 518 iterations, two serial CRC chains per iteration).
| signal | decision | why |
|---|---|---|
| S-BOUND serial 6.0 vs 2.2 bound (x2.7) | (a) interleave the 14 block chains (independent) in one i-loop with the inner b loop fully unrolled; (b) the whole-buffer "total" chain is a true serial chain: shorten it by slice-by-4 (4 bytes per step) | "independence: unroll, independent copies" -> 14 copies are independent across blocks. Total chain cannot be made independent without CRC combine, so cut its length 4x. |
| S-NARROW 12 narrow loads i16/i8 | total chain reads g_data with ap_ld_be32 (aligned, g_data@1536) + ap_slice to get bytes | word load + $slice |
| S-SMALLDOM 8-bit value, 256 cases < 518 iter -> table | tables T1..T3 (T_k[b] = state after byte b then k zero bytes) built in-kernel from g_tab (256 entries each, built once) | table of the function; extends it to slice-by-4 |
| S-BRANCH 1 branch, 0 select | no select needed; the branch is the loop; nothing | table-driven code has no data branch left |
| S-REDUCE "not identified as reduction" | n/a (CRC is not a reduction); handled by chain restructuring above | signal not actionable |
NOT FROM REPORT: slice-by-4 algebra (CRC linearity); using 14-way block interleave; table T1..T3 formulas; splitting total chain into precomputed T1[x2]^T0[x3] off-critical-path part.
Predicted kernel ticks: table build ~450, block pass ~550, total chain ~129 x ~7 = ~900, total ~1,900 (vs 3,138).
