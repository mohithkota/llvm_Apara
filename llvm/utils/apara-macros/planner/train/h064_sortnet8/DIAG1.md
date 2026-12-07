# compile-1 diagnosis: h064_sortnet8.c  kernel ticks 637

## loop line 17 `for (int g = 0; g < groups; g++) {`  78.1 % of kernel, 497 ticks
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-BRANCH | 1 conditional branch(es), 0 select(s) in the body | $cmov (select) / arithmetic min-max |
| S-IDIOM | IR names: umax x19, umin x19 (expanded to scalar ops by the back end) | APARA has no single instruction for this named operation: build it from APARA instructions (lane ops on several values per register) |

## loop line 19 `for (int i = 0; i < 8; i++) v[i] = g_x[g * 8 + i];`  11.0 % of kernel, 70 ticks
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-NARROW | 8 narrow load(s): i16 | word load ($ld 64/32) + $slice / $dot / $v lanes / $vreduce |

## loop line 26 `for (int i = 0; i < 8; i++) g_out[g * 8 + i] = v[i`  11.0 % of kernel, 70 ticks
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|

