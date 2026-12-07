# compile-1 diagnosis: dg008_tokenizer.c  kernel ticks 16,299

## loop line 46 `while (i <= len) {`  100.0 % of kernel, 16,297 ticks
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-NARROW | 2 narrow load(s): i8 | word load ($ld 64/32) + $slice / $dot / $v lanes / $vreduce |
| S-BRANCH | 8 conditional branch(es), 0 select(s) in the body | $cmov (select) / arithmetic min-max |
| S-REDUCE | compiler: "value that could not be identified as reduction" -> scalar compare/update chain | $cmov tree / $vreduce max-min-+ / split accumulators |

