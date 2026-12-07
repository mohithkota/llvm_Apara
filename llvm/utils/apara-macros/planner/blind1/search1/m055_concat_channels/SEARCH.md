# search1: m055_concat_channels.c

hot loop: vector.body197  limit: instructions  ticks/iter 9.0  pressure 30

| variant | flags | kernel ticks | vs compile 1 | correct |
|---|---|---|---|---|
| compile 1 | production | 705 | x1.000 | reference |
| unroll-plan | `-mllvm -apara-unroll-plan` | 705 | x1.000 | yes |
| accum-k4 | `-mllvm -apara-accum-plan-max=4` | 685 | x0.972 | yes |
| accum-k2 | `-mllvm -apara-accum-plan-max=2` | 717 | x1.017 | yes |
| accum-k1 | `-mllvm -apara-accum-plan-max=1` | 875 | x1.241 | yes |
| ml-dot | `-mllvm -apara-ml-dot` | 705 | x1.000 | yes |

KEEP: accum-k4 (-mllvm -apara-accum-plan-max=4)
