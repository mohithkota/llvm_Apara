# compile-1 diagnosis: dg006_bsearch_keys.c  kernel ticks 31,413

## loop line 38 `while (lo <= hi) {`  94.8 % of kernel, 29,790 ticks
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-NARROW | 1 narrow load(s): i16 | word load ($ld 64/32) + $slice / $dot / $v lanes / $vreduce |
| S-BRANCH | 3 conditional branch(es), 2 select(s) in the body | $cmov (select) / arithmetic min-max |

