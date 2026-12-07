# compile-1 diagnosis: h020_matmul_ikj_u8_sat.c  kernel ticks 9,594

## loop line 21 `for (int kk = 0; kk < k; kk++) {`  60.9 % of kernel, 5,838 ticks
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-NARROW | 1 narrow load(s): i8 | word load ($ld 64/32) + $slice / $dot / $v lanes / $vreduce |
| S-BRANCH | 2 conditional branch(es), 0 select(s) in the body | $cmov (select) / arithmetic min-max |

## loop line 23 `for (int j = 0; j < NN; j++)`  30.4 % of kernel, 2,919 ticks
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-NARROW | 14 narrow load(s): i8 | word load ($ld 64/32) + $slice / $dot / $v lanes / $vreduce |

