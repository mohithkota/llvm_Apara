# LLVM full wash -- plan (owner decision 2026-12-06)

Goal: on its own branch, every line of LLVM that runs for APARA is read and cleaned: no value tuned or pretrained on
other CPUs / GPUs remains. The wash is also the complete study of LLVM that the next step ("adapt LLVM to APARA") needs.

## Scope (measured 2026-12-06)
- Passes that run: 74 middle-end (wash_middle_passes_20261206.txt) + 113 back-end (wash_backend_passes_20261206.txt).
- Named knobs: ~420 numeric cl::opt defaults (Analysis 66, Transforms 240, CodeGen 115) + APARA 15.
- Default cost answers: ~133 in BasicTTIImpl.h / TargetTransformInfoImpl.h (used wherever APARA TTI does not override).
- Unnamed constants written inside the code of those passes: found only by reading every line (W2).
- No pretrained ML model in this build (LLVM_HAVE_TFLITE / TENSORFLOW_AOT_PATH empty).

## Rule for every decision value found
| class | meaning | action |
|---|---|---|
| S semantics | needed for correctness (C rules, IR rules, encodings) | keep, note why |
| C compile-time cap | bounds analysis time only (e.g. LicmMssaOptCap) | keep, note it does not affect code quality, or prove it |
| F foreign tuning | performance heuristic chosen on x86/ARM/GPU (e.g. inline-threshold 225, TinyTripCount 16, PHI folding 2/4, unswitch 50, BasicTTI costs) | REPLACE, never just delete: (a) derive from the APARA machine model (8 slots, <=4 mem, 1 div, 1 branch, latency 1, 28+28 regs, IMEM 4096) or (b) measure on the APARA simulator; route through APARA TTI / an APARA switch |

## Phases
- W0 branch + baseline: branch `apara-llvm-wash` from the committed tree; freeze a measuring set (arsenal train split,
  >= 2,000-tick kernels) with images md5, ticks and oracle results; tools: oracle_mutate / oracle_census (gate).
- W1 inventory (scripted): every cl::opt, TTI default, TargetLowering default, scheduler / RA heuristic in the files of
  the 187 passes -> ledger `WASH_LEDGER.md` (file:line, value, class guess, pass, APARA override yes/no).
- W2 read every line, one subsystem per step, in pipeline order: (1) clang CodeGen + SimplifyCFG / InstCombine /
  EarlyCSE; (2) inliner + IPO (GlobalOpt, function attrs); (3) loop passes (LICM, unswitch, rotate, IndVars, LSR,
  unroll, LoopVectorize, SLP); (4) scalar (GVN, DSE, SROA, reassociate); (5) CodeGen IR passes (CGP, select
  optimisation); (6) ISel / DAG combine; (7) machine passes (MachineLICM, sinking, if-conversion, pipeliner,
  scheduler, register allocation, spill placement); (8) APARA back end itself. For each pass write a STUDY NOTE:
  what it does, every decision point, its inputs, class S/C/F, how it would behave on APARA. Notes = the LLVM atlas
  for "adapt to APARA".
- W3 replace every F value, one subsystem at a time: APARA-derived value first; where it cannot be derived, measure
  (sweep on the measuring set, oracle-correct runs only) and pick the APARA optimum. Each change behind a switch.
- W4 verify each subsystem step: oracle 0 wrong; images change only where the step acts (md5 accounting);
  fresh 10/10/30; no regression on earlier sets; every slower program explained (trade-off vs defect).
- W5 close: ledger complete (every F replaced or proven inert on APARA), switches flipped to default only after W4,
  mainline procedure (apara-mainline-push) for anything going to r27-mainline.

## Session sizing (honest)
W0 + W1: 1 session. W2: about 1 session per subsystem (8). W3 + W4: interleaved with W2, ~1 session per subsystem.
"One session to train all of LLVM" is not possible; one session per subsystem is.

## Open before starting
- Commit today's oracle work (A-D + tools) after the blind agent #2 report (tests/blind_oracle2_agent_20261206/REPORT.md).
- Planner work (all families, no priority) waits or runs alongside: owner to choose.
