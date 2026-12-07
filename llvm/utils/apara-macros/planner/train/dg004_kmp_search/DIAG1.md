# compile-1 diagnosis: dg004_kmp_search.c  kernel ticks 13,491

## loop line 46 `for (int32_t i = 0; i < tn; i++) {`  71.8 % of kernel, 9,691 ticks
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-NARROW | 3 narrow load(s): i16; i8 | word load ($ld 64/32) + $slice / $dot / $v lanes / $vreduce |
| S-BRANCH | 4 conditional branch(es), 0 select(s) in the body | $cmov (select) / arithmetic min-max |

## loop line 48 `while (q > 0 && tc != g_pat[q])`  27.6 % of kernel, 3,724 ticks
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-NARROW | 2 narrow load(s): i16; i8 | word load ($ld 64/32) + $slice / $dot / $v lanes / $vreduce |
| S-BRANCH | 3 conditional branch(es), 0 select(s) in the body | $cmov (select) / arithmetic min-max |
| S-REDUCE | compiler: "value that could not be identified as reduction" -> scalar compare/update chain | $cmov tree / $vreduce max-min-+ / split accumulators |

- loop line 38 (0.2 %): S-REDUCE -- $cmov tree / $vreduce max-min-+ / split accumulators (becomes hot after the hot loop shrinks)
