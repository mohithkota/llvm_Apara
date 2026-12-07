# compile-1 diagnosis: dg009_bit_ops.c  kernel ticks 3,652

## loop line 24 `for (int32_t i = 0; i < N; i++) {`  99.9 % of kernel, 3,650 ticks, body executed 256 times
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-BOUND count | 14.3 ticks / iteration vs resource bound 25.9 (207.0 IR instr / 8, 20.0 memory ops / 4; IR body = 1 unrolled copies) -> x0.6 | fewer instructions: wide loads, $dot / $v lane ops, $slice, $pack |
| S-NARROW | 4 narrow load(s): i32 | word load ($ld 64/32) + $slice / $dot / $v lanes / $vreduce |
| S-BRANCH | 1 conditional branch(es), 32 select(s) in the body | $cmov (select) / arithmetic min-max |
| S-IDIOM | IR names: ctpop x4, bitreverse x4 (expanded to scalar ops by the back end) | APARA has no single instruction for this named operation: build it from APARA instructions (lane ops on several values per register) |

