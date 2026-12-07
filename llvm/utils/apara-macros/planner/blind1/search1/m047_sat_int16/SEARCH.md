# search1: m047_sat_int16.c

hot loop: for.body.i  limit: instructions  ticks/iter 75.8  pressure 21

| variant | flags | kernel ticks | vs compile 1 | correct |
|---|---|---|---|---|
| compile 1 | production | 12611 | x1.000 | reference |
| unroll-plan | `-mllvm -apara-unroll-plan` | 12611 | x1.000 | yes |
| accum-k4 | `-mllvm -apara-accum-plan-max=4` | 12611 | x1.000 | yes |
| accum-k2 | `-mllvm -apara-accum-plan-max=2` | 12611 | x1.000 | yes |
| pad-copy | `-mllvm -apara-pad-copy` | 12611 | x1.000 | yes |

KEEP: compile 1
