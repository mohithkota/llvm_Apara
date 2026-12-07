
## m055_concat_channels
| cfg | result | correct | kernel ticks | vs c1 | align audit | loops > 28 regs | loops vectorised |
|---|---|---|---|---|---|---|---|
| c1 | PASS | - | 705 | x1.000 | ALIGN ok 6773 (2B:4553 4B:1310 8B:906 32B:4) | 5 of 17 (max 41) | 2 |
| mv | PASS | yes | 755 | x1.071 | ALIGN ok 6639 (2B:4363 4B:1243 8B:1029 32B:4) | 5 of 17 (max 42) | 2 |
| mvc | PASS | yes | 754 | x1.070 | ALIGN ok 6267 (2B:3849 4B:1205 8B:1209 32B:4) | 5 of 17 (max 42) | 3 |
| fvw4 | PASS | yes | 863 | x1.224 | ALIGN FAIL 5 of 9629 (2B:3709 4B:3960 8B:1949 32B:11): pc 0x | 6 of 19 (max 45) | 3 |
| fvw4mv | PASS | yes | 832 | x1.180 | ALIGN FAIL 5 of 9710 (2B:3329 4B:3855 8B:2515 32B:11): pc 0x | 6 of 19 (max 45) | 3 |
| wg | PASS | yes | 705 | x1.000 | ALIGN ok 6773 (2B:4553 4B:1310 8B:906 32B:4) | 5 of 17 (max 41) | 2 |
| dot | PASS | yes | 705 | x1.000 | ALIGN ok 6773 (2B:4553 4B:1310 8B:906 32B:4) | 5 of 17 (max 41) | 2 |
| fvi1 | PASS | yes | 875 | x1.241 | ALIGN ok 6215 (2B:4783 4B:1309 8B:119 32B:4) | 2 of 15 (max 41) | 2 |

## m047_sat_int16
| cfg | result | correct | kernel ticks | vs c1 | align audit | loops > 28 regs | loops vectorised |
|---|---|---|---|---|---|---|---|
| c1 | PASS | - | 12611 | x1.000 | ALIGN ok 12918 (1B:2800 2B:2800 4B:2227 8B:5091) | 0 of 1 (max 21) | 0 |
| mv | PASS | yes | 12611 | x1.000 | ALIGN ok 12918 (1B:2800 2B:2800 4B:2227 8B:5091) | 0 of 1 (max 21) | 0 |
| mvc | PASS | yes | 12611 | x1.000 | ALIGN ok 12918 (1B:2800 2B:2800 4B:2227 8B:5091) | 0 of 1 (max 21) | 0 |
| fvw4 | PASS | yes | 14836 | x1.176 | ALIGN FAIL 175 of 36622 (1B:2800 2B:6300 4B:14308 8B:13214): | 0 of 1 (max 20) | 0 |
| fvw4mv | PASS | yes | 14836 | x1.176 | ALIGN FAIL 175 of 36622 (1B:2800 2B:6300 4B:14308 8B:13214): | 0 of 1 (max 20) | 0 |
| wg | PASS | yes | 12611 | x1.000 | ALIGN ok 12918 (1B:2800 2B:2800 4B:2227 8B:5091) | 0 of 1 (max 21) | 0 |
| dot | PASS | yes | 12611 | x1.000 | ALIGN ok 12918 (1B:2800 2B:2800 4B:2227 8B:5091) | 0 of 1 (max 21) | 0 |
| fvi1 | PASS | yes | 12576 | x0.997 | ALIGN ok 10832 (1B:2800 2B:2800 4B:2227 8B:3005) | 0 of 1 (max 21) | 0 |

## m044_momentum_update
| cfg | result | correct | kernel ticks | vs c1 | align audit | loops > 28 regs | loops vectorised |
|---|---|---|---|---|---|---|---|
| c1 | PASS | - | 22071 | x1.000 | ALIGN ok 17195 (2B:6424 4B:6427 8B:4344) | 1 of 1 (max 40) | 0 |
| mv | PASS | yes | 22071 | x1.000 | ALIGN ok 17195 (2B:6424 4B:6427 8B:4344) | 1 of 1 (max 40) | 0 |
| mvc | PASS | yes | 22071 | x1.000 | ALIGN ok 17195 (2B:6424 4B:6427 8B:4344) | 1 of 1 (max 40) | 0 |
| fvw4 | PASS | yes | 42854 | x1.942 | ALIGN FAIL 32 of 25772 (2B:1424 4B:9238 8B:15110): pc 0x454  | 1 of 1 (max 36) | 1 |
| fvw4mv | PASS | yes | 42854 | x1.942 | ALIGN FAIL 32 of 25772 (2B:1424 4B:9238 8B:15110): pc 0x454  | 1 of 1 (max 36) | 1 |
| wg | PASS | yes | 22071 | x1.000 | ALIGN ok 17195 (2B:6424 4B:6427 8B:4344) | 1 of 1 (max 40) | 0 |
| dot | PASS | yes | 22071 | x1.000 | ALIGN ok 17195 (2B:6424 4B:6427 8B:4344) | 1 of 1 (max 40) | 0 |
| fvi1 | PASS | yes | 42714 | x1.935 | ALIGN ok 16026 (2B:6424 4B:6427 8B:3175) | 1 of 1 (max 37) | 0 |
