# Hub experiment (2026-12-05): I decide switches from the compile-1 report only (DIAG1 / REPORT1 / remarks)
Written BEFORE any result. Base = production flags (compile.sh). Switch manual = plan/SWITCH_REGISTRY.md.
## Rules: report signal -> switches (RETIRE list never used)
| signal in report | switches | why (manual) |
|---|---|---|
| S-NARROW + vectorizer/SLP "not beneficial" | -apara-calib-costs, -apara-slice, -apara-pack | measured prices; lane read by $slice; vectors built by $pack instead of memory |
| S-DIV | -apara-div-cost | divide price (latency) |
| S-BRANCH (branches, few selects) | -apara-teach-t2 | branch-vs-select budget in issue slots |
| S-IDIOM ctpop | -apara-popcnt-idiom | popcount the APARA way |
| S-IDIOM smax/smin, S-REDUCE compare chains | -apara-range-cmp | i64 smax-smin / compares of range-proven values as (a-b) vs 0 |
| S-BOUND serial | -apara-vliw-sched, -apara-unroll-model | scheduler before RA; unroll count from a bundle estimate |
| border tests on a padded stencil (remark: "cannot optimize for size") | -apara-pad-copy | padded copy removes border tests |
| S-RMW, S-SMALLDOM | (no switch exists) | GAP |
## Per program (signals from c1/DIAG1.md)
| program | signals | switches chosen | from report? |
|---|---|---|---|
| dm001 | S-NARROW i8, S-BRANCH 15, S-BOUND serial x10-14, remark optsize | calib-costs slice pack teach-t2 vliw-sched unroll-model pad-copy | yes (pad-copy: remark + C border tests) |
| dg001 | S-NARROW, S-RMW, S-DIV, S-SMALLDOM, S-BRANCH 9, S-REDUCE, S-BOUND serial x5.7 | calib-costs slice pack div-cost teach-t2 range-cmp vliw-sched unroll-model | yes; S-RMW / S-SMALLDOM: no switch (gap) |
| dg009 | S-IDIOM ctpop+bitreverse, S-NARROW i32, S-BRANCH(32 selects), S-BOUND count | popcnt-idiom calib-costs slice pack | yes; bitreverse: no switch (gap) |
| h052 | S-DIV, S-NARROW i8, S-BOUND serial x3.8-13, S-IDIOM smax, S-BRANCH | div-cost range-cmp calib-costs slice pack vliw-sched unroll-model teach-t2 | yes |
| dg003 | S-BOUND serial x2.7, S-NARROW, S-SMALLDOM, S-BRANCH, S-REDUCE | calib-costs slice pack teach-t2 range-cmp vliw-sched unroll-model | yes; S-SMALLDOM gap |

## RESULT (all CORRECT via check2)
dm001 2,879 -> 1,416 (x2.03; pad-copy alone 1,417 = the whole gain); dg001 13,053 = ; dg009 3,652 = (identical code);
h052 2,275 -> 2,300; dg003 3,138 -> 3,145. INSIDE LOOK (not from report): popcnt-idiom = only forms ctpop (already
formed); calib-costs = compares/min/max/abs/ctpop prices only (not vector / $dot / reduction prices); slice = constant
lane of an existing vector (no vectors here). Switched-off knowledge is narrow; real gaps are not switches.
Report gap for a hub: needs switch -> exact situation it handles (registry too vague).
