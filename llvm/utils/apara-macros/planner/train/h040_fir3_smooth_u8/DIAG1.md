# compile-1 diagnosis: h040_fir3_smooth_u8.c  kernel ticks 388

## loop line 16 `for (int i = 0; i < m; i++)`  100.0 % of kernel, 388 ticks
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-NARROW | 7 narrow load(s): i8 | word load ($ld 64/32) + $slice / $dot / $v lanes / $vreduce |
| S-BRANCH | 4 conditional branch(es), 0 select(s) in the body | $cmov (select) / arithmetic min-max |

