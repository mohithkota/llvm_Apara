# compile-1 diagnosis: h091_union_find.c  kernel ticks 1,814

## loop line 23 `for (int32_t e = 0; e < ne; e++) {`  28.3 % of kernel, 514 ticks
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-NARROW | 2 narrow load(s): i8 | word load ($ld 64/32) + $slice / $dot / $v lanes / $vreduce |
| S-BRANCH | 4 conditional branch(es), 0 select(s) in the body | $cmov (select) / arithmetic min-max |

## loop line 32 `while (g_par[x] != x) { g_par[x] = g_par[g_par[x]]`  21.7 % of kernel, 394 ticks
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-NARROW | 12 narrow load(s): i8 | word load ($ld 64/32) + $slice / $dot / $v lanes / $vreduce |
| S-BRANCH | 8 conditional branch(es), 0 select(s) in the body | $cmov (select) / arithmetic min-max |
| S-REDUCE | compiler: "value that could not be identified as reduction" -> scalar compare/update chain | $cmov tree / $vreduce max-min-+ / split accumulators |

## loop line 26 `while (g_par[b] != b) { g_par[b] = g_par[g_par[b]]`  21.2 % of kernel, 385 ticks
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-NARROW | 3 narrow load(s): i8 | word load ($ld 64/32) + $slice / $dot / $v lanes / $vreduce |
| S-BRANCH | 2 conditional branch(es), 0 select(s) in the body | $cmov (select) / arithmetic min-max |
| S-REDUCE | compiler: "value that could not be identified as reduction" -> scalar compare/update chain | $cmov tree / $vreduce max-min-+ / split accumulators |

## loop line 25 `while (g_par[a] != a) { g_par[a] = g_par[g_par[a]]`  15.2 % of kernel, 276 ticks
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-NARROW | 3 narrow load(s): i8 | word load ($ld 64/32) + $slice / $dot / $v lanes / $vreduce |
| S-BRANCH | 2 conditional branch(es), 0 select(s) in the body | $cmov (select) / arithmetic min-max |
| S-REDUCE | compiler: "value that could not be identified as reduction" -> scalar compare/update chain | $cmov tree / $vreduce max-min-+ / split accumulators |

## loop line 30 `for (int32_t i = 0; i < NN; i++) {`  13.2 % of kernel, 240 ticks, body executed 64 times
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-BOUND serial | 3.8 ticks / iteration vs resource bound 1.2 (9.8 IR instr / 8, 1.0 memory ops / 4; IR body = 4 unrolled copies) -> x3.1 | independence: unroll, independent copies, reassociation, reuse order |
| S-BRANCH | 1 conditional branch(es), 0 select(s) in the body | $cmov (select) / arithmetic min-max |

