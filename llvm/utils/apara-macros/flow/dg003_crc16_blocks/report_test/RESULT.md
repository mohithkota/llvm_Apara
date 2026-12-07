# RESULT dg003_crc16_blocks (blind report test)
Compile 1 (original): 3,138 ticks, IPB 2.71.  Mine (v1, only compile used): 2,983 ticks, IPB 4.81. CORRECT (PASS + golden identical). x1.05 only.
Predicted ~1,900; measured 2,983 -> prediction MISSED (optimistic).
Where ticks went (from the report of my own build): table build loop 1,048 (predicted 450), total chain slice-by-4 1,161 (predicted 900, 9 ticks/iter), block pass 777 (predicted 550).
Instr mix (static, 305 bundles): $ld 127, $cast 94 (16-bit zero-extends of c[b] / table values), $cmov 80 (!, from clang's mask/extend lowering), $st 64, rest ALU; 14,340 dyn instr vs ~8.7k before.
Decisions:
- 14 independent block chains interleaved: FROM REPORT (S-BOUND "independent copies"). Worked partly (777 vs ~1550 for those chains) but 94 $cast ops (u16 wrap) cost slots.
- slice-by-4 total chain with ld_be32 + ap_slice: FROM REPORT only in spirit (S-NARROW word load; S-BOUND serial). The algebra was NOT FROM REPORT.
- in-kernel tables T1..T3: FROM REPORT (S-SMALLDOM) for the idea, extension NOT FROM REPORT. Net loss: build costs 1,048 ticks because the 3 dependent table loads per entry are latency bound and the compiler did not overlap iterations.
- S-BRANCH: no action (no data branch); S-REDUCE: not actionable.
Signals: USEFUL: S-BOUND (serial 6.0 vs 2.2 -> pointed to chain independence), S-SMALLDOM (table), S-NARROW (word load). 
MISSING: latency of a table load / length of the true serial chain per step (to predict that 129 x 9 ticks is the floor); cost of building a table (build loop's own tick cost) vs its savings; whether 16-bit wrap ($cast/$cmov) overhead appears; that the whole-buffer chain is a dependent chain that cannot be made independent (needs CRC-combine idea).
MISLEADING: S-REDUCE ("could not be identified as reduction") - no action possible; S-BRANCH hinted $cmov but there was no real branch (the $cmov appear from my code's lowering, not a fix).
