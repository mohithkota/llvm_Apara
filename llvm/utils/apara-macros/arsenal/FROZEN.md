# APARA planner arsenal (frozen 2026-12-06)
2435 unique compute programs (content-deduplicated) from unseen_20261125, hand100_20261127, unseen_dm_20261125,
stepsets (855 correctness set NOT included: torture tests, not workloads). Split by program NAME (same name -> same side,
no leakage of variants): sha1(basename) mod 10 < 7 -> train (1744), else held-out (691).
Rule: the planner learns ONLY from train.txt; results are reported ONLY on heldout.txt (memory report-unseen-not-dev).
Already used in tests (blocks5 / planner5 / est10 / blind agents) count as studied wherever they fall.
