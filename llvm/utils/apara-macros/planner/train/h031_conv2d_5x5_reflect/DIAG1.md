# compile-1 diagnosis: h031_conv2d_5x5_reflect.c  kernel ticks 11,818

## loop line 23 `for (int kx = 0; kx < K; kx++)`  69.1 % of kernel, 8,166 ticks, body executed 6,400 times
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-BOUND count | 1.3 ticks / iteration vs resource bound 11.4 (91.6 IR instr / 8, 20.0 memory ops / 4; IR body = 5 unrolled copies) -> x0.1 | fewer instructions: wide loads, $dot / $v lane ops, $slice, $pack |
| S-NARROW | 100 narrow load(s): i16; i8 | word load ($ld 64/32) + $slice / $dot / $v lanes / $vreduce |
| S-SMALLDOM | value from an 8-bit load (60 extend) feeds the loop's computation: 256 cases < 6400 iterations | table of the function, built once (if domain < iterations) |

## loop line 22 `for (int ky = 0; ky < K; ky++)`  25.4 % of kernel, 3,006 ticks, body executed 1,280 times
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-BOUND count | 2.3 ticks / iteration vs resource bound 3.6 (29.0 IR instr / 8, 0.0 memory ops / 4; IR body = 1 unrolled copies) -> x0.6 | fewer instructions: wide loads, $dot / $v lane ops, $slice, $pack |
| S-BRANCH | 4 conditional branch(es), 0 select(s) in the body | $cmov (select) / arithmetic min-max |

