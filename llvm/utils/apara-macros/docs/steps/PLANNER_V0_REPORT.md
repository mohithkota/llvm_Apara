# Planner v0 -- morning report (built overnight 2026-12-06, owner asleep)
Owner request: "train on the hand-written programs, test on 100, planner working and fit inside the compiler".
Rules followed: washed (docs/PLANNER_SPEC.md: APARA data only), no program bias in the test (held-out = programs not
in the training set), everything measured, uncommitted.

## What was built
- planner/planner.py (train / loo / plan). Features from COMPILE 1 only: kernel (or whole-program) executed
  instruction mix, diag1 signals, IR counts (multiplies / sums of widened 8/16-bit values, narrow loads and stores,
  selects, bit-field ops, divides, named idioms). Labels: instruction families the HAND-WRITTEN APARA code executed.
  Model: 3 nearest hand programs + rules from the ISA's meaning (e.g. "sum of products of 8/16-bit values -> $dot").
  Output: probability per family -> building blocks -> top-3 combinations + always-consider restructurings, with the
  nearest hand programs as the reason.
- Training data: planner/train/ -- 26 programs with complete hand code + trace (14 unseen_dm/hand, 12 hand100/hand):
  compile 1, DIAG1.md, hand_mix.txt (hand kernel families, ticks, IPB). table.json.
- Fitted into the compile flow: flow/compile.sh with PLANNER=1 writes PLANNER.md next to REPORT1 / DIAG1.
- Generator: NOT built. One proven generator rule exists (rewrite.py R1c, $dot with packed copies for column reads,
  passed 10/10/30 on 2026-12-05) -- referenced by the planner for "$dot + rearranged copies"; not yet wired to run
  automatically. So the planner CHOOSES; the APARA-C versions are still written by hand / agents.

## Accuracy (honest)
| test | result |
|---|---|
| leave-one-out on the 26 hand programs (predict the families the hand expert used) | v0a (neighbours only): precision 0.57, recall 0.55; v0 (+ ISA rules): precision 0.50, RECALL 0.79 (53 / 67 families) |
| per family (v0) | $dot 17 hit / 5 false / 3 missed; $cmov 14 / 9 / 1; wide loads 13 / 12 / 0; lane $v 6 / 13 / 2; $vreduce 2 / 5 / 0; $slice 1 / 9 / 2; $pack 0 / 1 / 6 |
| 10 programs with MEASURED best versions (blocks5 + planner5, CORRECT versions only) | predicted 6 of the 10 families the best versions added (60 %), 16 extra predictions; misses: m022 $dot (sum as dot with ones), g004 / g018 $vreduce, m048 $slice |
| 100 unseen programs | plans produced (see section below); no ground truth without building versions |
Far from the hoped 90 %: 26 training programs are few; $pack windows and some $vreduce / $slice situations are not
described by the features yet. Extra predictions cost only extra candidates (the judge rejects them); misses lose the
best version -> recall was favoured.

## Fixes / lessons on the way
- First known-outcome check counted g035's WRONG version as best (no correctness filter) -> re-run with CORRECT only.
- Unseen programs keep their work in helper functions -> planner falls back to the whole-program instruction mix when
  the marked kernel holds < 30 % of the executed instructions.

## Next (for the owner's decision)
1. More training data = more hand codes or measured APARA runs (each planner5-style test adds ~5 programs).
2. Generator rules so the planner's choices are written automatically (start: wire rewrite.py R1c; then $vreduce,
   $cmov, reciprocal, load-once, unroll).
3. Features for $pack windows across words and dot-with-ones sums.
