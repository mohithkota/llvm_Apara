# compile-1 diagnosis: dm006_attn_scores.c  kernel ticks 12,650

## loop line 31 `for (int32_t d = 0; d < D; d++)`  50.2 % of kernel, 6,348 ticks
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-NARROW | 2 narrow load(s): i16 | word load ($ld 64/32) + $slice / $dot / $v lanes / $vreduce |
| S-BRANCH | 4 conditional branch(es), 0 select(s) in the body | $cmov (select) / arithmetic min-max |

## loop line 29 `for (int32_t j = 0; j < L; j++) {`  33.5 % of kernel, 4,232 ticks
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-DIV | 1 division/remainder: sdiv i32 %add25.lcssa, 8, !dbg !54 | reciprocal multiply (prove exact for the whole input range) or table |
| S-BRANCH | 1 conditional branch(es), 0 select(s) in the body | $cmov (select) / arithmetic min-max |
| S-IDIOM | IR names: smax x1 (expanded to scalar ops by the back end) | APARA has no single instruction for this named operation: build it from APARA instructions (lane ops on several values per register) |

## loop line 37 `for (int32_t j = 0; j < L; j++)`  15.8 % of kernel, 2,001 ticks
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-NARROW | 1 narrow load(s): i32 | word load ($ld 64/32) + $slice / $dot / $v lanes / $vreduce |
| S-RMW | 2 address(es) loaded AND stored in one iteration (%5, %arrayidx46); index data-dependent: yes | break the memory chain (independent copies, reorder) -- legality: values must not overflow |
| S-BRANCH | 4 conditional branch(es), 0 select(s) in the body | $cmov (select) / arithmetic min-max |

