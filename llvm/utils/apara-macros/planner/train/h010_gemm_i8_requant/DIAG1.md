# compile-1 diagnosis: h010_gemm_i8_requant.c  kernel ticks 3,480

## loop line 24 `for (int k = 0; k < KK; k++)`  69.6 % of kernel, 2,423 ticks
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-NARROW | 20 narrow load(s): i8 | word load ($ld 64/32) + $slice / $dot / $v lanes / $vreduce |
| S-BRANCH | 1 conditional branch(es), 0 select(s) in the body | $cmov (select) / arithmetic min-max |

## loop line 22 `for (int j = 0; j < NN; j++) {`  28.6 % of kernel, 996 ticks
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-NARROW | 12 narrow load(s): i32; i8 | word load ($ld 64/32) + $slice / $dot / $v lanes / $vreduce |
| S-BRANCH | 1 conditional branch(es), 0 select(s) in the body | $cmov (select) / arithmetic min-max |
| S-IDIOM | IR names: smin x4, smax x4 (expanded to scalar ops by the back end) | APARA has no single instruction for this named operation: build it from APARA instructions (lane ops on several values per register) |

