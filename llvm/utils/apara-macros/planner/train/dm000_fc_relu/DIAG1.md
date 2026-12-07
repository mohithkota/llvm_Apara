# compile-1 diagnosis: dm000_fc_relu.c  kernel ticks 1,254

## loop line 31 `for (int32_t i = 0; i < nin; i++)`  87.9 % of kernel, 1,102 ticks
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-NARROW | 2 narrow load(s): i8 | word load ($ld 64/32) + $slice / $dot / $v lanes / $vreduce |
| S-BRANCH | 5 conditional branch(es), 0 select(s) in the body | $cmov (select) / arithmetic min-max |

## loop line 28 `for (int32_t o = 0; o < nout; o++) {`  12.1 % of kernel, 152 ticks
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-NARROW | 1 narrow load(s): i32 | word load ($ld 64/32) + $slice / $dot / $v lanes / $vreduce |
| S-BRANCH | 2 conditional branch(es), 0 select(s) in the body | $cmov (select) / arithmetic min-max |
| S-IDIOM | IR names: smax x1 (expanded to scalar ops by the back end) | APARA has no single instruction for this named operation: build it from APARA instructions (lane ops on several values per register) |

