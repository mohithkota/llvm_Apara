# a10_i8_row_row_k32: candidates (kernel ticks from watch.sh; compile 1 = 910)

source already had a packed-dot rewrite (R1) in it; kernel includes init loops (44 %), packing (22 %) and the scalar reference loop. Failed: ld (no DISJ) and ld_reg_tree: harness NOT CORRECT because static __ap1_1 was dead-store eliminated (fix: keep j loop rolled = DISJ). full unroll of j skipped for the same reason.

| candidate | defines | blocks | families in machine code | types | correct | kernel ticks | IPB |
|---|---|---|---|---|---|---|---|
| base |  | same source with ap_dot_acc_vi8 macros instead of __dot_acc builtin (compile 1 uses the builtin; no other change) | $dot, $cmov | vi8 | yes | 815 | 5.96 |
| chkd_only | CHKD | B1 word loads + B13 $dot for the reference loop | $dot, $cmov | vi8 | yes | 826 | 5.87 |
| initi | INITI | B6 $cmov incremental modulo init (no division) | $cmov, $dot | i32 | yes | 1775 | 3.11 |
| ld_dis | LD DISJ | B1 pack arrays filled by ld_be64 word loads | $dot, $cmov | vi8 | yes | 1054 | 4.11 |
| ld_reg_tree_dis | LD REG TREE DISJ | B1+B2 (P row words in regs)+B3 tree of independent dots | $dot, $cmov, word loads | vi8 | yes | 735 | 5.22 |
| ld_chkd_dis | LD CHKD DISJ | B1 + dot reference | $dot, $cmov | vi8 | yes | 1272 | 3.55 |
| ld_reg_tree_chk_dis **BEST** | LD REG TREE CHKD DISJ | B1+B2+B3+dot reference | $dot, $cmov, word loads | vi8 | yes | 729 | 5.25 |

Best: ld_reg_tree_chk_dis 729 ticks (c1 910, x1.25).
Planner top-3 analogues measured: ld_reg_tree_dis=735, ld_dis=1054, base=815; best of them 735 -> gap 0.8 %; hit (within 5 %): True.
