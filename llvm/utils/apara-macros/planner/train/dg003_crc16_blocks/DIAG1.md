# compile-1 diagnosis: dg003_crc16_blocks.c  kernel ticks 3,138

## loop line 43 `for (int32_t i = 0; i < BLK; i++) {`  99.0 % of kernel, 3,108 ticks, body executed 518 times
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-BOUND serial | 6.0 ticks / iteration vs resource bound 2.2 (17.8 IR instr / 8, 3.0 memory ops / 4; IR body = 4 unrolled copies) -> x2.7 | independence: unroll, independent copies, reassociation, reuse order |
| S-NARROW | 12 narrow load(s): i16; i8 | word load ($ld 64/32) + $slice / $dot / $v lanes / $vreduce |
| S-SMALLDOM | value from an 8-bit load (4 extend) feeds the loop's computation: 256 cases < 518 iterations | table of the function, built once (if domain < iterations) |
| S-BRANCH | 1 conditional branch(es), 0 select(s) in the body | $cmov (select) / arithmetic min-max |
| S-REDUCE | compiler: "value that could not be identified as reduction" -> scalar compare/update chain | $cmov tree / $vreduce max-min-+ / split accumulators |

