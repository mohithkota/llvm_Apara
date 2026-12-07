# compile-1 diagnosis: dm008_fir1d.c  kernel ticks 30,417

## loop line 31 `for (int32_t k = 0; k < nt; k++)`  94.4 % of kernel, 28,713 ticks
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-NARROW | 6 narrow load(s): i16 | word load ($ld 64/32) + $slice / $dot / $v lanes / $vreduce |
| S-BRANCH | 4 conditional branch(es), 0 select(s) in the body | $cmov (select) / arithmetic min-max |

