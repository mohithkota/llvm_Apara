# compile-1 diagnosis: dg000_shell_sort.c  kernel ticks 15,528

## loop line 32 `while (j >= gap && g_sorted[j - gap] > t) {`  70.0 % of kernel, 10,862 ticks
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-NARROW | 3 narrow load(s): i16 | word load ($ld 64/32) + $slice / $dot / $v lanes / $vreduce |
| S-BRANCH | 9 conditional branch(es), 0 select(s) in the body | $cmov (select) / arithmetic min-max |

## loop line 29 `for (int32_t i = gap; i < n; i++) {`  29.3 % of kernel, 4,548 ticks
| signal | measured in compile 1 | building blocks that attack it (menu, to be searched) |
|---|---|---|
| S-NARROW | 3 narrow load(s): i16 | word load ($ld 64/32) + $slice / $dot / $v lanes / $vreduce |
| S-BRANCH | 6 conditional branch(es), 0 select(s) in the body | $cmov (select) / arithmetic min-max |

