# compile-1 diagnosis: h092_bigint_mul.c  kernel ticks 2,528

## loop line 17 `for (int32_t j = 0; j < L; j++) {`  96.2 % of kernel, 2,432 ticks, body executed 1,024 times
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-BOUND count | 2.4 ticks / iteration vs resource bound 1.8 (14.4 IR instr / 8, 3.0 memory ops / 4; IR body = 8 unrolled copies) -> x1.3 | fewer instructions: wide loads, $dot / $v lane ops, $slice, $pack |
| S-NARROW | 16 narrow load(s): i8 | word load ($ld 64/32) + $slice / $dot / $v lanes / $vreduce |
| S-RMW | 8 address(es) loaded AND stored in one iteration (%arrayidx7, %arrayidx7.1, %arrayidx7.2, %arrayidx7.3, %array); index data-dependent: yes | break the memory chain (independent copies, reorder) -- legality: values must not overflow |
| S-SMALLDOM | value from an 8-bit load (16 extend) feeds the loop's computation: 256 cases < 1024 iterations | table of the function, built once (if domain < iterations) |
| S-BRANCH | 1 conditional branch(es), 0 select(s) in the body | $cmov (select) / arithmetic min-max |
| S-REDUCE | compiler: "value that could not be identified as reduction" -> scalar compare/update chain | $cmov tree / $vreduce max-min-+ / split accumulators |

