# 679fb245_b000_state_machine_rt: candidates (kernel ticks from watch.sh; compile 1 = 2455)

run()/check() inlined by hand into main. dot and vector_arith: no multiply-add reduction exists (serial recurrence), not applicable. Two independent recurrences (run and reference) -> interleave is the big win.

| candidate | defines | blocks | families in machine code | types | correct | kernel ticks | IPB |
|---|---|---|---|---|---|---|---|
| peel | PEEL | first/interior/last peeled (B10-ish restructure) | $cmov, word stores | i8 in / i32 | yes | 2439 | 1.97 |
| cmov | CMOV | B6 $cmov signed /4,/2 | $cmov, word stores | i32 | yes | 2284 | 2.16 |
| pc | PEEL CMOV | B6 + peel | $cmov, word stores | i32 | yes | 2267 | 2.13 |
| wide | PEEL CMOV WIDE | B1 ld_be64 word + B7 $slice + B6 (planner top1 analogue; dot/vector n/a) | $cmov, $slice, word stores | i8 lanes / i32 | yes | 2306 | 2.20 |
| fuse_nocmov | PEEL FUSE | B8 run and reference chains interleaved, B2 inputs loaded once | $cmov, word stores | i32 | yes | 1560 | 2.74 |
| fuse | PEEL FUSE CMOV | B8+B2+B6 | $cmov, word stores | i32 | yes | 1480 | 2.90 |
| fuse_unr **BEST** | PEEL FUSE CMOV UNR | B8+B2+B6+unroll_count(4) | $cmov, word stores | i32 | yes | 1329 | 3.04 |

Best: fuse_unr 1329 ticks (c1 2455, x1.85).
Planner top-3 analogues measured: wide=2306, pc=2267, cmov=2284; best of them 2267 -> gap 70.6 %; hit (within 5 %): False.
