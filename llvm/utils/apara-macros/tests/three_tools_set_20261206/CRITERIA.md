# Three tools -- trust criteria (written BEFORE any run, 2026-12-06)
Set: 10 designed (progs/, gen.py) + 15 unseen (planner/blind1/unseen15.txt). Settings per program:
c1 (production), mv (-apara-misaligned-vload), fvw4 (-force-vector-width=4), wg (-apara-word-gather), dot (-apara-ml-dot),
fvi1 (-force-vector-interleave=1), k1 / k4 (-apara-accum-plan-max=1 / 4).
Every cell: correct (check2 vs c1, big-endian gcc reference) AND align_audit ok. Any failure = tool defect.
Lanes (LoopVectorizer, its own decision in c1) is trusted if: where c1 refuses, fvw4 is not faster by > 3 %; where c1
  vectorises, it is not slower than fvw1-equivalent (fvi1 / k1 not faster by > 3 %). Designed: L1 vectorised in c1;
  L2 refused in c1 and fvw4 slower; L3 either.
Word windows (mv) is trusted if: never slower than c1 by > 1 % on any of the 25; identical image where no misaligned
  one-word vector load exists. Designed: W1 faster, W2 identical, W3 = wg fires (faster), mv identical.
Chain split (AccumPlan in c1) is trusted if: c1 within 3 % of the best of {c1, k1, k4, fvi1} on each program.
  Designed: C1 c1 faster than k1; C2 all equal (nothing to split); C3 either.
Predictions written here are checked as-is; misses are reported, not re-explained after the fact.

Added 2026-12-06 (owner: one mixed case is not enough), BEFORE any result was read: M2 lanes vs chain split in one loop; M3 windows + branches; M4 aligned + misaligned in one loop (partial firing); M5 byte gather feeds a sum. Same criteria apply.
