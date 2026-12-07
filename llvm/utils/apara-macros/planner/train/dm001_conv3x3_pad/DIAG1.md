# compile-1 diagnosis: dm001_conv3x3_pad.c  kernel ticks 2,879

## loop line 24 `for (int kc = 0; kc < 3; kc++) {`  65.4 % of kernel, 1,883 ticks, body executed 1,872 times
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-BOUND serial | 1.0 ticks / iteration vs resource bound 0.0 (0.2 IR instr / 8, 0.0 memory ops / 4; IR body = 2254 unrolled copies) -> x52.9 | independence: unroll, independent copies, reassociation, reuse order |
| S-NARROW | 42 narrow load(s): i8 | word load ($ld 64/32) + $slice / $dot / $v lanes / $vreduce |
| S-SMALLDOM | value from an 8-bit load (42 extend) feeds the loop's computation: 256 cases < 1872 iterations | table of the function, built once (if domain < iterations) |
| S-BRANCH | 15 conditional branch(es), 0 select(s) in the body | $cmov (select) / arithmetic min-max |

## loop line 19 `for (int c = 0; c < W; c++) {`  25.5 % of kernel, 733 ticks, body executed 208 times
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-BOUND serial | 3.5 ticks / iteration vs resource bound 1.1 (8.5 IR instr / 8, 1.2 memory ops / 4; IR body = 4 unrolled copies) -> x3.3 | independence: unroll, independent copies, reassociation, reuse order |
| S-BRANCH | 4 conditional branch(es), 0 select(s) in the body | $cmov (select) / arithmetic min-max |

