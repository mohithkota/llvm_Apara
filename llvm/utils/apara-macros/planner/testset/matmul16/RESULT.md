# matmul16  (metric: kernel ticks)

| candidate | blocks | families in machine code / source | types | correct | ticks | IPB |
|---|---|---|---|---|---|---|
| c1 | - | lane $v (+,*) | - | yes | 1112 | 4.29 |
| m10_dot_unr4 | B1,B10,B13 | $dot, lane $v (+,*), word loads | - | yes | 1784 | 2.03 |
| m11_dot_unr2 | B1,B10,B13 | $dot, lane $v (+,*), word loads | - | yes | 1744 | 2.21 |
| m1_u16_plain | -(uint16 plain) | lane $v (+,*) | - | yes | 840 | 4.36 |
| m2_vrep | B1,B12 | lane $v (+,*), word loads | - | yes | 4168 | 1.51 |
| m3_acc_regs | B1,B2,B12 | lane $v (+,*), word loads | - | yes | 696 | 5.77 |
| m4_acc_unroll | B1,B2,B10,B12 | lane $v (+,*), word loads | - | yes | 920 | 3.79 |
| m5_acc_unroll_wordinit | B1,B2,B10,B12,B18 | lane $v (+,*), word loads | - | yes | 1072 | 3.28 |
| m6_dot_bt | B1,B13 | $dot, lane $v (+,*), word loads | - | yes | 1784 | 2.03 |
| m7_dot_bt_unr **BEST** | B1,B2,B10,B13 | $dot, lane $v (+,*), word loads | - | yes | 616 | 4.99 |
| m8_acc_unr4 | B1,B2,B10,B12 | lane $v (+,*), word loads | - | yes | 696 | 5.77 |
| m9_acc_wordinit | B1,B2,B12,B18 | lane $v (+,*), word loads | - | yes | 848 | 4.77 |

Best: m7_dot_bt_unr (616 vs c1 1112, x1.81). Families added over c1: ['$dot', 'word loads']

Within 5%: ['m7_dot_bt_unr']
