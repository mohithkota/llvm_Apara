# pb_syrk  (metric: kernel ticks)

| candidate | blocks | families in machine code / source | types | correct | ticks | IPB |
|---|---|---|---|---|---|---|
| c1 | - | - | i32 scalar | yes | 10105 | 4.73 |
| s1_acc | B2 | lane $v (+,*) | i32 scalar | yes | 10135 | 2.18 |
| s2_acc_unr | B2+B10 | - | i32 scalar | yes | 8455 | 4.39 |
| s3_dot_vi32 **BEST** | B1,B13,B10 | $dot, word loads | vi32 | yes | 4555 | 4.03 |
| s4_dotacc_vi32 | B1,B13,B10 | $dot, word loads | vi32 | yes | 6640 | 2.20 |
| s5_dot_vu32 | B1,B13,B10 | $dot, word loads | vu32 | yes | 4555 | 4.03 |
| s6_dot_vi32_loop | B1,B13 | $dot, word loads | vi32 | yes | 4555 | 4.03 |
| s7_dot_rowpre | B1,B2,B13,B10 | $dot, word loads | vi32 | yes | 4555 | 4.03 |
| s8_dot_2acc | B1,B3,B13,B10 | $dot, word loads | vi32 | yes | 5020 | 3.66 |
| s9_dot_j2 | B1,B2,B3,B13,B10 | $dot, vector $cast, word loads | vi32 | yes | 5125 | 4.51 |

Best: s3_dot_vi32 (4555 vs c1 10105, x2.22). Families added over c1: ['$dot', 'word loads']

Within 5%: ['s3_dot_vi32', 's5_dot_vu32', 's6_dot_vi32_loop', 's7_dot_rowpre']
