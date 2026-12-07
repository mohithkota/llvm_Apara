# compile-1 diagnosis: dm002_depthwise_conv.c  kernel ticks 5,301

## loop line 39 `for (int32_t x = 0; x < ow; x++) {`  63.4 % of kernel, 3,360 ticks
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-BRANCH | 1 conditional branch(es), 0 select(s) in the body | $cmov (select) / arithmetic min-max |

## loop line 42 `for (int32_t kx = 0; kx < 3; kx++)`  31.7 % of kernel, 1,680 ticks
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-NARROW | 9 narrow load(s): i16 | word load ($ld 64/32) + $slice / $dot / $v lanes / $vreduce |

