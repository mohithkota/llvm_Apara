# RESULT .

| candidate | blocks | families in machine code | types | correct | kernel ticks | IPB |
|---|---|---|---|---|---|---|
| c1 | compile 1 (inlined original) | $cmov | as source | CORRECT (baseline) | 32,591 | 2.31 |
| H1 | B4 exact reciprocal (m=2^40/d+1, shift 40) for the LUT-build divide and the per-pixel reference divide | $cmov | u64 mul/shift | yes | 22,909 | 3.32 |
| H2 | B5 table: 256-entry lut2 (B4 inside) replaces the per-pixel reference divide | $cmov | u8 table, u64 mul | yes | 22,697 | 2.84 |
| H3 | strength reduction: hist2 while-loop with p/g_w, p%g_w -> nested y,x loops | $cmov | i32 | yes | 26,992 | 2.28 |
| H4 | B1 word load + B7 $slice + B3 block-of-8 checksum with constant powers of 31 | $slice, $cmov | u64 word, u32 slices | yes | 31,183 | 2.41 |
| H5 | B1 word compare of g_out vs g_ref (8 bytes per compare) | $cmov | u64 words | yes | 31,775 | 2.20 |
| H6 | H1-LUT + H3 + H2(table ref, B4) + H5 + H4 (all of the above) | $slice, $cmov | u64 words, u8 table, u32 | yes | 12,875 | 3.61 |
| H7 | H1-LUT + H3 + H2 (no word compare / checksum) | $cmov | u8 table, u64 mul | yes | 15,227 | 3.41 |
| H8 | H5 + H4 only (planner top-1 legal subset: B1 wide_load + B7 slice) | $slice, $cmov | u64 words, u32 | yes | 30,271 | 2.31 |
| H9 | H6 + B8/B2 fuse hist and hist2 into one pass (pure legal loop fusion, pixel loaded once) | $slice, $cmov | u64 words, u8 table | yes | 9,618 | 4.56 |
| H10 **BEST** | H6 + B3 four sub-histograms (independent copies) + merge; hist2 = copy of hist (equal by inspection: same pixel set) | $slice, $cmov, lane $v | u64 words, i32 | yes | 9,500 | 4.55 |

c1 kernel ticks 32,591; best H10 9,500 (x3.43); families added over c1: ['$slice', 'lane $v']
NOTE: H10 copies hist into hist2 (argued equal by program inspection, not a mechanical transform); H9 is the purely mechanical fusion = 9,618 (+1.2 %).

Planner comparison: planner top-3 built as far as legal = H8 30,271 ticks; best H10 9,500; gap 218.6 %. top3_hit = false (strict: best not within 5 % of the best top-3-family-only build). top-3 families (dot/vreduce/cmov/vector/wide_load/slice) mostly not applicable; legal subset (B1+B7) = H8 30,271 (x1.08). Winning blocks (B5, B4, B3, strength reduction) come from the always-consider list. H9 (pure fusion, mechanical) 9,618
