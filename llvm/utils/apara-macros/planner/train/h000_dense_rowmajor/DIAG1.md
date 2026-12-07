# compile-1 diagnosis: h000_dense_rowmajor.c  kernel ticks 977

## loop line 21 `for (int i = 0; i < nin; i++)`  88.1 % of kernel, 861 ticks
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-NARROW | 2 narrow load(s): i8 | word load ($ld 64/32) + $slice / $dot / $v lanes / $vreduce |
| S-BRANCH | 5 conditional branch(es), 0 select(s) in the body | $cmov (select) / arithmetic min-max |

## loop line 19 `for (int o = 0; o < nout; o++) {`  11.9 % of kernel, 116 ticks
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-NARROW | 1 narrow load(s): i32 | word load ($ld 64/32) + $slice / $dot / $v lanes / $vreduce |
| S-BRANCH | 2 conditional branch(es), 0 select(s) in the body | $cmov (select) / arithmetic min-max |

