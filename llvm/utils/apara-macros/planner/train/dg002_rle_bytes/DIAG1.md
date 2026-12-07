# compile-1 diagnosis: dg002_rle_bytes.c  kernel ticks 5,182

## loop line 30 `for (int32_t i = 1; i < n; i++) {`  99.8 % of kernel, 5,172 ticks
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-NARROW | 1 narrow load(s): i8 | word load ($ld 64/32) + $slice / $dot / $v lanes / $vreduce |
| S-BRANCH | 3 conditional branch(es), 1 select(s) in the body | $cmov (select) / arithmetic min-max |
| S-REDUCE | compiler: "value that could not be identified as reduction" -> scalar compare/update chain | $cmov tree / $vreduce max-min-+ / split accumulators |
| S-IDIOM | IR names: umax x1 (expanded to scalar ops by the back end) | APARA has no single instruction for this named operation: build it from APARA instructions (lane ops on several values per register) |

