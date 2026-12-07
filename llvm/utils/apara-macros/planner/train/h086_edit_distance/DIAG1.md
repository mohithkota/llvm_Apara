# compile-1 diagnosis: h086_edit_distance.c  kernel ticks 12,244

## loop line 28 `for (int32_t j = 1; j <= lb; j++) {`  83.0 % of kernel, 10,166 ticks
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-NARROW | 3 narrow load(s): i32; i8 | word load ($ld 64/32) + $slice / $dot / $v lanes / $vreduce |
| S-BRANCH | 2 conditional branch(es), 0 select(s) in the body | $cmov (select) / arithmetic min-max |
| S-IDIOM | IR names: smin x2 (expanded to scalar ops by the back end) | APARA has no single instruction for this named operation: build it from APARA instructions (lane ops on several values per register) |

## loop line 35 `for (int32_t j = 0; j <= lb; j++) g_prev[j] = g_cu`  14.8 % of kernel, 1,815 ticks
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-NARROW | 1 narrow load(s): i32 | word load ($ld 64/32) + $slice / $dot / $v lanes / $vreduce |
| S-BRANCH | 4 conditional branch(es), 0 select(s) in the body | $cmov (select) / arithmetic min-max |

