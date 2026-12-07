# compile-1 diagnosis: h047_lstm_cell_q7.c  kernel ticks 2,800

## loop line 31 `for (int j = 0; j < H; j++) {`  35.7 % of kernel, 999 ticks, body executed 54 times
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-BOUND serial | 18.5 ticks / iteration vs resource bound 3.5 (28.0 IR instr / 8, 8.0 memory ops / 4; IR body = 2 unrolled copies) -> x5.3 | independence: unroll, independent copies, reassociation, reuse order |
| S-NARROW | 10 narrow load(s): i32 | word load ($ld 64/32) + $slice / $dot / $v lanes / $vreduce |
| S-RMW | 2 address(es) loaded AND stored in one iteration (%arrayidx97, %arrayidx97.1); index data-dependent: yes | break the memory chain (independent copies, reorder) -- legality: values must not overflow |
| S-BRANCH | 1 conditional branch(es), 0 select(s) in the body | $cmov (select) / arithmetic min-max |

## loop line 25 `for (int j = 0; j < H; j++) {`  34.7 % of kernel, 972 ticks, body executed 216 times
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-BOUND serial | 4.5 ticks / iteration vs resource bound 0.3 (2.5 IR instr / 8, 0.7 memory ops / 4; IR body = 6 unrolled copies) -> x14.4 | independence: unroll, independent copies, reassociation, reuse order |
| S-NARROW | 2 narrow load(s): i16 | word load ($ld 64/32) + $slice / $dot / $v lanes / $vreduce |
| S-BRANCH | 1 conditional branch(es), 0 select(s) in the body | $cmov (select) / arithmetic min-max |

## loop line 27 `for (int i = 0; i < I; i++) a += g_wx[g][j][i] * (`  12.2 % of kernel, 342 ticks, body executed 1,080 times
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-BOUND serial | 0.3 ticks / iteration vs resource bound 0.0 (0.0 IR instr / 8, 0.0 memory ops / 4; IR body = 1608 unrolled copies) -> x31.7 | independence: unroll, independent copies, reassociation, reuse order |
| S-NARROW | 15 narrow load(s): i8 | word load ($ld 64/32) + $slice / $dot / $v lanes / $vreduce |
| S-SMALLDOM | value from an 8-bit load (10 extend) feeds the loop's computation: 256 cases < 1080 iterations | table of the function, built once (if domain < iterations) |
| S-REDUCE | compiler: "value that could not be identified as reduction" -> scalar compare/update chain | $cmov tree / $vreduce max-min-+ / split accumulators |

## loop line 28 `for (int k = 0; k < H; k++) a += g_wh[g][j][k] * h`  12.2 % of kernel, 342 ticks, body executed 1,296 times
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-BOUND serial | 0.3 ticks / iteration vs resource bound 0.0 (0.0 IR instr / 8, 0.0 memory ops / 4; IR body = 1612 unrolled copies) -> x26.4 | independence: unroll, independent copies, reassociation, reuse order |
| S-NARROW | 18 narrow load(s): i32; i8 | word load ($ld 64/32) + $slice / $dot / $v lanes / $vreduce |
| S-SMALLDOM | value from an 8-bit load (12 extend) feeds the loop's computation: 256 cases < 1296 iterations | table of the function, built once (if domain < iterations) |
| S-REDUCE | compiler: "value that could not be identified as reduction" -> scalar compare/update chain | $cmov tree / $vreduce max-min-+ / split accumulators |

