# compile-1 diagnosis: h037_avgpool_ceil_3x3s2.c  kernel ticks 1,737

## loop line 28 `for (int x = x0; x < x1; x++) sum += g_in[y][x];`  47.0 % of kernel, 816 ticks
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-NARROW | 1 narrow load(s): i8 | word load ($ld 64/32) + $slice / $dot / $v lanes / $vreduce |
| S-BRANCH | 2 conditional branch(es), 0 select(s) in the body | $cmov (select) / arithmetic min-max |

## loop line 22 `for (int ox = 0; ox < ow; ox++) {`  33.5 % of kernel, 582 ticks
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-DIV | 1 division/remainder: udiv i32 %add60, %mul58, !dbg !50 | reciprocal multiply (prove exact for the whole input range) or table |
| S-BRANCH | 2 conditional branch(es), 0 select(s) in the body | $cmov (select) / arithmetic min-max |
| S-IDIOM | IR names: umin x1 (expanded to scalar ops by the back end) | APARA has no single instruction for this named operation: build it from APARA instructions (lane ops on several values per register) |

## loop line 27 `for (int y = y0; y < y1; y++)`  17.6 % of kernel, 306 ticks
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-BRANCH | 2 conditional branch(es), 0 select(s) in the body | $cmov (select) / arithmetic min-max |

