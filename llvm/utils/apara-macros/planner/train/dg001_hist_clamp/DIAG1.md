# compile-1 diagnosis: dg001_hist_clamp.c  kernel ticks 13,081

## loop line 40 `for (int32_t i = 0; i < NPIX; i++) {`  98.4 % of kernel, 12,873 ticks, body executed 1,024 times
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-BOUND serial | 12.6 ticks / iteration vs resource bound 2.2 (17.8 IR instr / 8, 3.0 memory ops / 4; IR body = 4 unrolled copies) -> x5.7 | independence: unroll, independent copies, reassociation, reuse order |
| S-NARROW | 8 narrow load(s): i16; i8 | word load ($ld 64/32) + $slice / $dot / $v lanes / $vreduce |
| S-RMW | 4 address(es) loaded AND stored in one iteration (%arrayidx33, %arrayidx33.1, %arrayidx33.2, %arrayidx33.3); index data-dependent: yes | break the memory chain (independent copies, reorder) -- legality: values must not overflow |
| S-DIV | 4 division/remainder: sdiv i32 %mul, %add, !dbg !39; sdiv i32 %mul.1, %add, !dbg !39; sdiv i32 %mul.2, %add, !dbg !39; sdiv i32 %mul.3, %add, !dbg !39 | reciprocal multiply (prove exact for the whole input range) or table |
| S-SMALLDOM | value from an 8-bit load (4 extend) feeds the loop's computation: 256 cases < 1024 iterations | table of the function, built once (if domain < iterations) |
| S-BRANCH | 9 conditional branch(es), 0 select(s) in the body | $cmov (select) / arithmetic min-max |

- loop line 52 (1.4 %): S-REDUCE -- $cmov tree / $vreduce max-min-+ / split accumulators (becomes hot after the hot loop shrinks)
