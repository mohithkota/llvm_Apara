# compile-1 diagnosis: h052_softmax_int.c  kernel ticks 2,275

## loop line 23 `for (int j = 0; j < N; j++) {`  37.4 % of kernel, 850 ticks, body executed 250 times
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-BOUND count | 3.4 ticks / iteration vs resource bound 2.2 (17.6 IR instr / 8, 2.0 memory ops / 4; IR body = 5 unrolled copies) -> x1.5 | fewer instructions: wide loads, $dot / $v lane ops, $slice, $pack |
| S-NARROW | 5 narrow load(s): i8 | word load ($ld 64/32) + $slice / $dot / $v lanes / $vreduce |
| S-DIV | 5 division/remainder: sdiv i32 %add59, %add33.9, !dbg !48; sdiv i32 %add59.1, %add33.9, !dbg !48; sdiv i32 %add59.2, %add33.9, !dbg !48; sdiv i32 %add59.3, %add33.9, !dbg !48; sdiv i32 %add59.4, %add33.9, !dbg !48 | reciprocal multiply (prove exact for the whole input range) or table |
| S-BRANCH | 1 conditional branch(es), 0 select(s) in the body | $cmov (select) / arithmetic min-max |

## loop line 18 `for (int j = 0; j < N; j++) {`  36.3 % of kernel, 825 ticks, body executed 250 times
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-BOUND serial | 3.3 ticks / iteration vs resource bound 0.9 (6.9 IR instr / 8, 0.0 memory ops / 4; IR body = 10 unrolled copies) -> x3.8 | independence: unroll, independent copies, reassociation, reuse order |

## loop line 13 `for (int r = 0; r < ROWS; r++) {`  14.3 % of kernel, 325 ticks, body executed 25 times
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-BOUND serial | 13.0 ticks / iteration vs resource bound 1.0 (8.0 IR instr / 8, 1.0 memory ops / 4; IR body = 1 unrolled copies) -> x13.0 | independence: unroll, independent copies, reassociation, reuse order |
| S-NARROW | 1 narrow load(s): i8 | word load ($ld 64/32) + $slice / $dot / $v lanes / $vreduce |
| S-BRANCH | 1 conditional branch(es), 0 select(s) in the body | $cmov (select) / arithmetic min-max |

## loop line 15 `for (int j = 1; j < N; j++)`  12.1 % of kernel, 275 ticks, body executed 250 times
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-BOUND count | 1.1 ticks / iteration vs resource bound 0.6 (5.0 IR instr / 8, 1.0 memory ops / 4; IR body = 9 unrolled copies) -> x1.8 | fewer instructions: wide loads, $dot / $v lane ops, $slice, $pack |
| S-NARROW | 9 narrow load(s): i8 | word load ($ld 64/32) + $slice / $dot / $v lanes / $vreduce |
| S-IDIOM | IR names: smax x9 (expanded to scalar ops by the back end) | APARA has no single instruction for this named operation: build it from APARA instructions (lane ops on several values per register) |

