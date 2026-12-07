# compile-1 diagnosis: dm009_embed_bag.c  kernel ticks 2,060

## loop line 26 `for (int s = 0; s < S; s++) {`  61.5 % of kernel, 1,268 ticks, body executed 104 times
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-BOUND serial | 12.2 ticks / iteration vs resource bound 1.3 (10.5 IR instr / 8, 1.0 memory ops / 4; IR body = 2 unrolled copies) -> x9.3 | independence: unroll, independent copies, reassociation, reuse order |
| S-NARROW | 2 narrow load(s): i32 | word load ($ld 64/32) + $slice / $dot / $v lanes / $vreduce |
| S-BRANCH | 3 conditional branch(es), 0 select(s) in the body | $cmov (select) / arithmetic min-max |

## loop line 33 `for (int e = 0; e < E; e++)`  36.0 % of kernel, 742 ticks, body executed 2,496 times
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-BOUND count | 0.3 ticks / iteration vs resource bound 9.0 (70.0 IR instr / 8, 36.0 memory ops / 4; IR body = 1 unrolled copies) -> x0.0 | fewer instructions: wide loads, $dot / $v lane ops, $slice, $pack |
| S-RMW | 12 address(es) loaded AND stored in one iteration (%0, %1, %10, %11, %2, %3, %4, %5, %6, %7, %8, %9); index data-dependent: unknown | break the memory chain (independent copies, reorder) -- legality: values must not overflow |

