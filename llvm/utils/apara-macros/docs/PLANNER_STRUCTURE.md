# APARA planner -- structure map (study 2026-12-06; read before changing the planner)

Owner: "use the mechanisms the compiler has; do not tell it which line to look at." Sources read: PLANNER_SPEC.md,
llvm_frontend/plan/DECISION_ARCHITECTURE.md, SWITCH_REGISTRY.md, PLAN_NEXT_PHASE.md, PLAN.md, flow/hub_test/DECISIONS.md,
APARALoopCost.cpp, APARAAccumPlan.cpp, APARAJamPlan.cpp, APARAUnrollPlan.cpp, planner.py (v0/v1), diag1.py, report1.py.

## 1. The method (spec): GENERATOR -> RANKER -> JUDGE
| part | job | APARA mechanism that already exists | planner v1 used instead (wrong) |
|---|---|---|---|
| scope | which code is the work | line map with call-site chains (-apara-line-map-inline) -> flow/kernel_lines.py | marker lines, function names |
| frequency judge | which loops are hot | simulator trace per block label (profile; apara_profile.py feeds LLVM sample PGO) | report1 line attribution |
| machine-model judge | why a loop is slow | APARALoopCost per innermost loop: N, M, D, Rec, est, pressure + labels (-apara-loop-cost-report) | none |
| legality judge | may we do it | SCEV / AA / DependenceAnalysis inside the passes; IR evidence for families (isa_gate) | regex on `for (...)` text |
| generator, layer 1 | reshapings the compiler does itself | AccumPlan (interleave k, B3), JamPlan (unroll-and-jam F, B2), UnrollPlan (full unroll under IMEM budget, B10), LoopVectorizer with APARA TTI (lanes), -apara-ml-dot ($dot), ifcvt-stores ($cmov), MachinePipeliner | hand-written C |
| generator, layer 2 | rewrites no pass does | rewrite.py R1c (only proven rule); APARA-C converter (macros) -- the real gap: table, sub-histograms, word windows, reciprocal, interleave of independent loops | hand-written C |
| ranker | order candidates | APARA machine rules only (8 slots, 4 mem, 1 div, 28 regs, IMEM); later APARA watcher data | kNN over 26 hand programs |
| judge | verdict | simulator + check2 (big-endian reference) | same |

## 2. Lessons already recorded (do not repeat)
- Hub 2026-12-05: switches chosen from the report -> only pad-copy helped. Real gaps are missing mechanisms, not switches.
- Per-program hand switches are not allowed; a per-program choice is allowed only when it is automatic + measured
  (owner 12-05 "compiler chooses combinations").
- The plan passes decide k / F / unroll from the model; when the MEASURED loop is far from the model (spills,
  latency), the model is wrong for that loop -> that is where the planner adds value (override + measure).

## 3. Planner v2 (planner/planner2.py) = facts from the mechanisms above
scope (chains) + measured ticks per loop (trace) + APARALoopCost limits + pressure + what the loop already executes
(lanes, $dot, word loads, spills from the final bundles) + IR legality -> pieces ranked by APARA machine arithmetic.
Next: (a) layer-1 search driver: for the hot loops, measure the plan passes' alternatives automatically (no agents);
(b) layer-2 tools one by one (generator gap), each proven with 10/10/30 before the planner may use it.
