# search1: m044_momentum_update.c

hot loop: vector.body96  limit: instructions  ticks/iter 21.0  pressure 40

| variant | flags | kernel ticks | vs compile 1 | correct |
|---|---|---|---|---|
| compile 1 | production | 22071 | x1.000 | reference |
| unroll-plan | `-mllvm -apara-unroll-plan` | 22071 | x1.000 | yes |
| accum-k4 | `-mllvm -apara-accum-plan-max=4` | 22071 | x1.000 | yes |
| accum-k2 | `-mllvm -apara-accum-plan-max=2` | 22071 | x1.000 | yes |
| accum-k1 | `-mllvm -apara-accum-plan-max=1` | 42714 | x1.935 | yes |

KEEP: compile 1
