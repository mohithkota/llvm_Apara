# START HERE next session (written 2026-12-05, end of session)
Owner rule for the next step: TEST the sanity of every idea on the ground BEFORE building it -- today many of my
reported predictions differed from what was measured. Read docs/README.md (index) first.

## Where we are (all uncommitted, branch ~/llvm_src apara-c-macros-20261205)
- P1a timing facts: DONE (correct). P1b price list: measured + corrected; P1b-2a cttz crash fix ON (verified).
- -apara-vreduce: correct, fires nowhere (off). -apara-price-table: HARMFUL (h010 x2.40, dm009 x1.36) -> off.
- Lesson (P1c): single-operation prices do not add up to combination cost; instruction counts are not ticks.

## Claims vs ground truth today (keep this honest list growing)
| my claim / prediction | ground truth | where |
|---|---|---|
| rule A macros neutral or better | 3.5x / 2.2x slower | baseline/CLOSENESS_ruleA_20261205.md |
| dm001 hand conversion x3.7 | x1.49 (macro code dropped by the kernel counter) | flow/dm001_conv3x3_pad |
| "2 compiles enough with the report" | report-only agents x1.05 / x1.54 | flow/{h052,dg003}/report_test |
| "knowledge is only switched off" | hub test: only pad-copy pays | flow/hub_test |
| 4 mem / 1 div from the ISA | assembler rule (aligner prints Error, exits 0) | docs/steps/P1a_price_list.md |
| corrected prices make the vectorizer work | 0 gains on 5; 2 of 20 slower | docs/steps/P1c_check.md |
| h010 loss = 2-value build benchmark | wrong: build price stays 10; real cause = combination lowering through the stack | P1c_check.md |
| VERIFIED on the ground: blind agents dg001 1,556 / dg009 1,058 (vf32 not allowed), dm001 v5 195 ticks, h052 reciprocal exact (brute force), dg001 reciprocal exact | | flow/*/agent, flow/dm001_conv3x3_pad/EXPERIMENT.md |

## NEXT: sanity test of the Part 2 tool ideas BEFORE building (what-if, skill apara-fix-breeding / apara-ipb-whatif)
For each idea: imitate it by hand in C (or on the compiler's IR/mcode) on 2 UNSTUDIED programs where the report says it
applies + 1 where it must not fire; compile; check2 (correct) + kernel2 (ticks); record prediction vs ground truth.
| idea (building block, ISA unchanged, integer only) | report signal that should trigger it | what to measure |
|---|---|---|
| word windows from aligned loads (+ $pack across words) | S-NARROW, sliding window | ticks, loads, spills |
| load once + reuse (macro loads never merged) | repeated loads of neighbour iterations | loads, ticks |
| independent copies of a read-modify-write chain + merge | S-RMW + S-BOUND serial | ticks, overflow proof |
| exact reciprocal for a loop-invariant divisor (libdivide rules) | S-DIV | exactness for ALL inputs (brute force), ticks |
| table for a small-domain computation | S-SMALLDOM (domain < iterations) | build cost vs gain |
| interleave independent unrolled chains (scheduler) | S-BOUND serial, high IPB already | ticks |
| APARA lowering of ctpop / bitreverse / smax.. from lane ops | S-IDIOM | instructions, correctness |
Judge per loop by compiling both versions and keeping the faster (option A), not by predicted prices.
Pick unstudied programs from hil testdata (not dm001/dg001/dg009/h052/dg003) or the unseen sets.

## Open owner decisions
- A / B / C after P1c (recommended: C judged by A). pad-copy 10/10/30. R1c flip. f4 (moot: floats out). Pair macros.

## Combination cost != sum of single prices: solution to TEST first (owner 2026-12-05)
Known answer (LLVM MachineTraceMetrics / llvm-mca; uiCA / Ithemal / Granite; Diospyros / Isaria): price the candidate's
REAL MACHINE CODE (after lowering: splits, stack round trips, dependences), not IR operations. APARA makes this easy:
latency 1 everywhere, 8 slots / 4 memory / 1 divide / 1 branch per bundle (P1a) -> estimate = packetizer bundles per
block x block counts (trip counts / SCEV / profile), no simulator.
SANITY TEST FIRST: h010 base vs price-table build (P1c/sc20/{base,pt}): static bundles x block counts vs measured
3,471 / 8,333 kernel ticks; then the 5 programs. If it predicts within ~10 %, use it as the judge of Part 2 tools.
STEP 1 RESULT (2026-12-05, h010 whole program, P1c/sc20/{base,pt}): ticks = sum(static bundles x block runs) exactly;
block runs are whole multiples of the source loop counts (base: hot block 27 bundles x 208 runs = 5,616 of 10,442;
pt: 53 x 104 + 11 x 416 + 19 x 208 = 14,040 of 18,761). So a static estimate needs only per-block run counts =
compile-1 profile loop counts / unroll or vector factor. NEXT: script estimate_ticks.py (bundles from m.aligned.mcode,
run counts from compile-1 loop counts mapped through lines.txt) -> predict pt from base's profile; compare to 18,761.
SANITY TEST of "run count = LLVM loop formula (SCEV) x input" (by hand, h010 pt, 2026-12-05): loop headers EXACT --
i loop bt m-1 (m = 13); j loop unrolled x4: bt 3 -> 52 (= trace main_bb5 52); k loop vectorized: bt 1 -> 104 (= trace
main_bb4 104, the hottest block, 5,512 ticks). NOT explained: main_bb13 208 runs, main_bb12 416 runs (45 % of ticks):
blocks inside the loop body (x4 / x8 per step, likely the unrolled copies / branches) -> need block-in-loop structure
(which loop a machine block belongs to + branch weights from compile 1). Do this check before writing estimate_ticks.py.
SANITY TEST PART 2 (by hand): main_bb13 (208) and main_bb12 (416) are NOT kernel code -- they are the program's
reference check after KERNEL END (lines 37-44): reference i x j = 13 x 16 = 208 (bb13); its k loop vectorized
(SCEV bt 1 -> 2 runs) -> 208 x 2 = 416 (bb12). With bb5 = 13 x 4 = 52 and bb4 = 52 x 2 = 104 (kernel), EVERY hot
block's run count = LLVM loop formula x input value. My step-1 view mixed kernel and checking code (my error).
Still to check before building: blocks under an if (need compile-1 branch counts) -- pick a program with a hot
conditional (dg001 or dm001 borders) and repeat this hand check.
HAND CHECK dg001 + h010 (2026-12-05; script scratchpad handcheck.py -> keep as price/handcheck.py next session):
rule "block runs = compile-1 executions of its C line / the line's duplication factor in the new line map":
- dg001, candidate = -fno-unroll-loops (structure differs from compile 1, incl. if-blocks): predicted 16,184 vs real
  16,148 kernel ticks (+0.2 %); if-blocks 944 vs 939, 1,004 vs 991.
- h010, candidate = vectorized (-apara-price-table build) from the base profile: 48,152 vs 8,333 (+478 %) -- FAILS:
  (1) code hoisted to an outer loop keeps its inner source line (bb2: 13 runs, predicted 260); (2) vector loop + scalar
  tail: 20 = 2 x 8 + 4 -> body runs 104, line rule gives 130; the SCEV loop formula gives exactly 104.
=> estimator design: run count of a machine block = trip count of the LOOP IT SITS IN (machine loop structure +
SCEV formula x compile-1 loop counts), x branch fraction from compile-1 line counts for blocks under an if. Not the
source line alone. Next hand check: apply that combined rule to h010 pt block by block (bb2, bb3 included).
COMBINED RULE HAND CHECK, h010 vectorized (2026-12-05): loops from machine back-edges -- bb6->bb2 row loop (m = 13,
compile-1 input), bb5->bb3 column loop (j unrolled x4, SCEV bt 3 -> 4 per row = 52), bb4->bb4 vector k loop (SCEV bt 1
-> 2 per step = 104; the 4-element scalar tail is straight code in bb5). Block runs = innermost containing loop's count:
bb4 53 x 104 + bb5 30 x 52 + bb3 22 x 52 + bb2 5 x 13 + bb6 4 x 13 = 8,333 = REAL 8,333 (exact). Line rule had 48,152.
With dg001 (if-blocks via compile-1 line fractions, +0.2 %) the estimator design is supported on 2 programs:
  runs(block) = trip count of its innermost machine loop (SCEV formula of the candidate x compile-1 loop counts)
                x branch fraction from compile-1 line counts when the block sits under an if.
Before building estimate_ticks.py: one more hand check on a program with ifs INSIDE a vectorized / unrolled loop
(dm001 borders or dg001 agent v13), then build + test on all 5 programs and their agent / hand versions.
HAND CHECK dm001 vectorized (P1c/tt, 3,382 kernel ticks, ~80 kernel blocks; 2026-12-05): line rule +372 %. Cause: the
fully unrolled 3x3 taps make 9 COPIES of each border if; every copy is taken at a different rate (blocks run 16 / 15 /
11 / 7 times), but all copies carry the SAME debug tag (main:12.0.9 = line, base discriminator 0, dup 9) in compile 1
AND the candidate -> compile-1 per-copy counts cannot be matched to candidate copies. Loops are fine (vector body bb86,
dup 72 = 9 x 8, counted by its loop formula).
=> estimator status: loops exact (h010), if-blocks fine when not duplicated (dg001 +0.2 %), if-blocks inside
duplicated copies NOT derivable from line info. Candidate fix to HAND-TEST next: LLVM pseudo-probes
(-fpseudo-probe-for-profiling, CSSPGO) keep each block's identity through unrolling / duplication; else measure such
candidates on the simulator (fallback rule: unknown -> measure, never guess).
PSEUDO-PROBE HAND CHECK dm001 (2026-12-05): clang -fpseudo-probe-for-profiling -> 604 probe calls in the IR, but the
unrolled copies are IDENTICAL (probe 14: 39 copies, same guid / index / attr / factor -1 / !dbg). Pseudo-probes keep
the ORIGINAL block's identity (enough for summed profiles), NOT per-copy identity -> they do not solve dm001. NEGATIVE.
Remaining options for if-blocks inside duplicated copies: (1) conditions affine in loop counters (stencil borders
rr = r + kr - 1 in [0, H)) -> count exactly from the loop bounds (polyhedral / SCEV range counting), no profile needed;
(2) data-dependent conditions -> measure on the simulator (fallback). Next hand check: compute dm001's per-copy
border counts by hand from the bounds (H = 13, W = 16) and compare with the trace (16 / 15 / 11 / 7 ...).
BORDER-COUNT HAND CHECK dm001 vectorized (2026-12-05): ALL kernel block counts derived from the bounds alone (H 13,
W 16, VF 8), no profile: border-version split -> border rows {0, 12} (path bb1-bb33) / interior rows 1..11 (path
bb70-bb86). Border rows: per (row, col) tests 2 x 16 = 32; taps whose kernel row exists in one border row only:
middle tap column 1 x 16 = 16, left / right tap column 1 x 15 = 15. Interior: per row 11; vector column loop (cols
1..14, 8 lanes) 11 x floor(14/8) = 11; scalar leftover 6 cols unrolled x2 -> 11 x 3 = 33. All = trace -> predicted
kernel total = real 3,382. Detail: a block with a mid-block exit (bb71, 7.33 "runs") must be counted per bundle.
=> ESTIMATOR NEEDS (all static, from the candidate's IR / machine code + compile-1 values):
   (a) machine loop nest + SCEV trip formulas (h010: exact);
   (b) versioning / peeling conditions (border-version: which rows go to which path) -- affine, countable;
   (c) per-copy if conditions: affine in loop counters -> count from bounds (dm001: exact); data-dependent -> compile-1
       line fractions when not duplicated (dg001: +0.2 %), else MEASURE;
   (d) per-bundle counting for blocks with mid-block exits.
   Part (b)+(c) = polyhedral counting: biggest build item; first build (a)+(d)+data fractions, measure the rest.
ESTIMATE TEST old + unseen (2026-12-05; prediction written BEFORE running the candidate; candidate = -fno-unroll-loops):
| program | my estimate | result |
| h052 (old) | within 5 % | EXACT 6,525 = 6,525 (price/predict.py + loop reasoning; flow/h052_softmax_int/est_*) |
| g015_casemap_tokenize (unseen, random pick, seed 20261205) | within 10 % (60 %); bad case 10-40 % | +46.5 % (90,139 vs 61,512) with the LINE RULE only (price/predict_whole.py; flow/unseen_g015_casemap_tokenize) |
Misses: blocks at an outer loop level carrying an inner line (bb38 / bb18: predicted ~900, real 4); copied lines dup 8
with leftovers (bb36 / bb16: 225 vs 112); 7 % of ticks in blocks with no compile-1 line. => the LOOP-BASED count
(block runs = its innermost machine loop's trip count; line counts only for if fractions) is REQUIRED for stage 1.
Next: apply the loop-based rule to g015 by hand (back-edges + loop counts from compile 1) and check it reaches ~10 %
before building estimate_ticks.py.
LOOP-BASED HAND CHECK g015 (2026-12-05): line rule 90,139 -> loop-based 61,247 vs real 61,512 (-0.4 %). Rules used:
(1) vector loops: LLVM SCEV formula (bt 111 -> 112); (2) scalar leftover = total - vector-covered (900 - 896 = 4);
(3) a block outside an inner loop takes the OUTER loop's count (bb2: 172 not 687); (4) loop BODY lines, not the loop-test
line (the test counts one extra failed check per entry: 858 vs 687); (5) ignore inlined helper lines (is_sep line 50
counts every call). CAVEAT: NOT BLIND -- the previous --real run had printed the real counts of these blocks before I
applied the rules. Shows the rules EXPLAIN g015; does not prove they PREDICT. NEXT (clean): second unseen program, new
random pick (seed 20261206), apply rules (1)-(5), write the prediction BEFORE any real run, then compare.
CLEAN BLIND TEST (2026-12-05): g011_running_minmax_window (unseen, random pick seed 20261206), candidate -fno-unroll-loops,
rules FROZEN in price/predict_rules.py (sha256 in PREDICTION.txt), prediction written BEFORE the run:
predicted 120,156 vs real 114,903 = +4.6 % (target <= 10 %: PASS). Same rules on g015 (not blind): -0.3 %.
Remaining misses: single-line loop-test blocks (bb5: 1,998 vs 1,024 -- min rule cannot tell test from body), small
dup 2 / 4 tails (bb14-16: wrong leftover factor), mid-block exit (bb8: per-bundle counting).
Owner working rule (2026-12-05): do not believe my answers -- test them on UNSEEN programs with the prediction written
first; that shows which ideas are good and which are bad.
NEXT: 2-3 more blind unseen programs incl. a candidate that vectorizes (not only -fno-unroll-loops), then build
estimate_ticks.py stage 1 (these rules + per-bundle counting + loop-test rule), test on all.
10-PROGRAM BLIND TEST (2026-12-05, production flags, frozen predict_rules.py, flow/est10/SUMMARY.txt): ONLY 3 / 10
within 10 % (g028 -0.9, x004 -0.2, x019 -2.1); others g005 +38.9, g024 +81.3, m009 -27.6, m035 +25.5, m038 +16.3,
x005 +16.9, x011 +107.8 %. Code identical to the predicted build in all 10. => estimator NOT proven (g011 pass was luck).
Miss patterns: (1) loop VERSIONS (vector vs fallback, runtime checks): every copy gets the full line count, only one
runs (x011 3 blocks 1,368 predicted, 0 real; g024 14,288 vs 0); (2) setup / preheader blocks carrying only inner-loop
lines (g005 bb11 62,575 vs 333); (3) copied tails mis-shared (m009, m035). Source-line attribution is the wrong key:
needs machine block -> IR block -> loop (SCEV) + branch probabilities (e.g. LLVM's own BlockFrequencyInfo fed with the
compile-1 profile), and unknown version choices -> measure. Switches-off blind agent running (flow/est10_plain).
FIX STUDY (2026-12-05): LLVM BlockFrequencyInfo / MachineBlockFrequencyInfo with a profile (-fprofile-sample-use) gives
per-block counts, kept updated through unroll / vectorize / versioning; llc -print-machine-bfi prints them.
First check on x011 (est10/x011_jacobi_interior/est_pgo, T1_PROFILE_DIR + -print-machine-bfi): profile NOT applied --
apara_profile.py writes main's entry count 0 ("main:17970:0") -> LLVM prints only relative frequencies from STATIC
guesses (loops ~32 iterations: 32 / 1,024 / 32,768) -> estimate +5,207 %. Also: new loop versions get a default 2:1
split (BB49 682.67 vs BB7 341.33; real: never run). NEXT: (1) apara_profile.py: write the real entry count (head
samples) per function; (2) confirm "count =" appears; (3) re-check x011 + the 7 failures; (4) version checks: evaluate
with compile-1 values (trip count, alignment, global overlap) else measure. Switches-off agent: flow/est10_plain.
FIX STUDY PART 2 (2026-12-05): apara_profile.py FIXED (head = entry-block executions; --legacy-head keeps old; archive
apara_profile.py.pre_headfix) -- NOTE the 2026-11-22 PGO study ran with entry count 0. compile.sh now passes
EST_PROFILE_DIR -> T1_PROFILE_DIR (it unset it before, so the profile never reached clang). With the profile applied
(x011 est_pgo, function_entry_count present, -print-machine-bfi counts) LLVM's per-block frequencies are still
UNUSABLE: (1) ~2.9x too low everywhere (BB1 7 vs 20, BB2 14 vs 40) -> profile conversion maps unrolled copies wrongly;
(2) blocks made by OUR border-version pass explode (bvfast blocks 12,130,005 vs 168) -> the pass creates branches
without branch weights; (3) loops created after profile annotation get defaults (BB19 1.7 vs 16).
=> BFI gives the right STRUCTURE but needs: profile conversion fix, branch weights in our APARA passes, weights for new
loops. Until then the reliable judge is MEASUREMENT (compile + simulator).
SWITCHES-OFF BLIND AGENT (2026-12-05, flow/est10_plain/RESULT.md, same frozen rules sha a8563596...): 4 / 10 within 10 %,
median |error| 18.4 % (switches ON, my run: 3 / 10, median 21.2 %). Per program OFF vs ON: g028 +0.3 / -0.9, g024 +81.3 /
+81.3, g005 +29.3 / +38.9, m038 +4.3 / +16.3, m035 -14.9 / +25.5, m009 -41.4 / -27.6, x005 -0.3 / +16.9, x011 +22.6 /
+107.8, x019 -21.8 / -2.1, x004 -8.3 (cancellation) / -0.2. => the line-rule estimator fails with or without switches
(the switches make x011 much worse: border-version blocks). "Traceback" in c1 lines = compile.sh kernel / report steps
fail on programs without KERNEL markers (harmless; the run itself PASSes).
PROFILER FIX STEP 1-2 (2026-12-05, owner approved changing our passes + profile tool): the ~3x error was NOT the
converter: LLVM's raw block weights from the sample profile were not flow-consistent. LLVM's profile inference
(-mllvm -sample-profile-use-profi) repairs it: x011 (est10/x011_jacobi_interior/est_profi) main estimate 43,758 vs real
46,524 = -5.9 % (without profi +2,808,088 %). Exact now: entry, row loop 20, inner loops 4. Still wrong: border-version
blocks '...split.bvfast' 40 / 38 vs 168 / 160 and 'if.end.bvfast' 35.5 vs 0 (our pass sets no branch weights -> step 3),
one vector body 60 vs 40. NEXT: step 3 (border-version branch weights, profile-only, no-profile builds byte-identical),
then step 5 = blind 10-program test WITH profile + profi (predictions first).
PROFILE + PROFI ON 10 PROGRAMS, phase A only (2026-12-06, price/predict_bfi.py, est10/*/BFI_PREDICTION.txt): predictions
visibly broken (g005 3,522 vs c1 350,875; g028 859; g024 8.7e10; x005 1.9e12; x004 candidate build failed with the
profile; only x011 sane). Phase B not run (cause known). CAUSE: helper functions inlined into main; our profile is FLAT
(bubble_sort / init / shell_sort as top-level functions, entry count 0) but LLVM needs inlined code's counts NESTED under
the caller's call-site line; lines.txt drops the inline chain (DILocation inlinedAt), so a nested profile cannot be
built. x011 worked because it has no helper calls. Border-version effect on x011 small (switches off +3.6 % vs on -5.9 %).
FIX (next): (1) -apara-line-map prints the inline chain per location; (2) apara_profile.py writes nested (inline)
sample profiles like llvm-profgen; (3) re-run the blind 10-program test; (4) check x004's build failure with a profile.
Also look at existing APARALoopCost (-apara-loop-cost-report, APARATargetMachine.cpp l.380 / 399) history before building.
STEP 1 DONE (2026-12-06): history of APARALoopCost -- the estimator ALREADY EXISTS: -apara-est-report (commit 1e4247233,
2026-12-04/05 "hub premise test"): E = sum (final bundles) x MachineBlockFrequencyInfo per function, after bundling.
Left as analysis because with LLVM's STATIC frequencies it judged variants right only 31 / 47 times
(macros_exp/NEXT_SESSION_UNROLL_FULL.md: "LLVM's static block frequencies cannot judge variants"; side item: give real
trip counts before codegen, re-test). => do NOT build estimate_ticks.py; REUSE -apara-est-report and feed it real
frequencies (profile + profi; still missing: inline chain in lines.txt + nested profile). Then re-run the 31/47 variant
test and the blind 10-program test.
STEP 2 DONE (2026-12-06): inline chains -- llc -apara-line-map-inline (APARAAsmPrinter.cpp, default off; flat format
unchanged; archive APARAAsmPrinter.cpp.pre_inline_chain) + apara_profile.py writes NESTED sample profiles when chains are
present (archive apara_profile.py.pre_nested). Price scripts ignore '@' chains (parse-only change; predict_rules.py sha
changed for that reason only).
10-PROGRAM TEST with nested profile + profi, LLVM block counts (predict_bfi.py; predictions written BEFORE the runs;
code identical; est10/*/BFI_INL_*): within 10 %: g005 +2.4, g028 +1.4, m009 +0.1, x019 +1.1, x011 -6.0 (not blind) = 5/10
(line rule 3/10). Misses: m035 -14.1, m038 +45.5 (worse than line rule). BROKEN: g024 +2.4e7 % and x005 +1.8e10 %
(frequency blow-up; g024 = interpreter loop with switch), x004 candidate does NOT build with a profile.
NEXT: (1) why g024 / x005 frequencies explode (BFI on irreducible / switch loops? profi on missing blocks?);
(2) x004 build failure with -fprofile-sample-use; (3) m038 +45.5 %; then re-test (blind, new programs).
x004 "build failure" (2026-12-06): BACKEND_ERROR does not fit IMEM even at guard level 4 -- WITH the profile only (the
same candidate fits without it). -fprofile-sample-use CHANGES decisions (inliner / unroller / peeler hot-code rules) ->
(1) x004 grows past IMEM; (2) estimator trap: a profiled build is a different program than the unprofiled one (today's
comparisons were fair: profiled build vs its own run, but they estimate PGO builds).
OWNER DECISION NEEDED: A = profile used for COUNTING ONLY, attached after optimization (LLVM MIR / flow-sensitive
AutoFDO profile loader, or our own late pass) -- code unchanged; B = always build with the profile (PGO default) --
changes every program, Nov PGO: general slower, IMEM overflows. Recommended: A.
INDEPENDENT VERIFIER (Sonnet, own code, flow/verify_profiler/; interim 2026-12-06 01:18, first 6 programs):
C1 profile file vs raw run: VERIFIED 6/6 (the tool does what it claims); the MAX(runs x dup) rule itself PARTLY right
(exact for straight / cleanly unrolled code, a few % off for body + remainder splits). C2 LLVM block counts x entry =
real runs: FALSE in general -- exact only in simple loops (g028, m009); fails on loop-exit phis (g024), duplicated
copies (m038), versioned clones (x011). C3 profile changes code: YES, ticks -9.9 .. +5.2 %; caveat found by the agent:
est_real (no profile) was built with an OLDER binary (clang rebuilt since for -apara-line-map-inline) -> a true control
needs a rebuild with the same binary. 10 new unseen programs (picked.txt) built, analysis was running.
TODO next session: read REPORT.md final; spot-check (re-run its scripts on 2-3 programs; 5-10 block counts by hand);
then back to the converter (generator rules judged by simulator runs) unless the profiler verdict says otherwise.
VERIFIER FINAL (16 programs, flow/verify_profiler/REPORT.md): C1 profile file = its rule: VERIFIED 16/16 (0 mismatched
entries); the rule itself PARTLY right (g005 line 7: 352 vs true 357; m038 line 22: 624 vs 585; m019 line map has 99
duplicate labels). C2 LLVM block counts: FALSE -- 6 of 15 built within 10 %, 5 off 13-45 %, 4 absurd (g024, m019, m040,
x009: loop frequencies 1e6-1e13 too high; g024 cause: 50/50 latch weight, a loop-exit phi carries the loop's line);
g039 does not fit IMEM with or without profile. C3 profile changes the code: TRUE 15/15; clean control (9 new pairs, same
binary): 7 slower, 2 slightly faster, median +1.6 %, worst m019 +22.7 %.
MY SPOT-CHECK (m045, my own predict_bfi.py): real 10,005 (same), predicted 8,943 vs its 8,320 (-10.6 % vs -16.8 %),
same worst block (vector.body 26 vs real 104), no-profile 9,805 -> profile 10,005 (+2.0 %, same as its C3).
Agreement on the verdict; small difference in the predicted total (different handling of repeated BFI prints / entry).
Killed 2 stuck agent wait loops (waiting for g039 files that never appear).
CONCLUSION: profile FILE trustworthy; LLVM's profile-based block counts NOT trustworthy as a judge (and PGO slows 7/9).
Judge = simulator runs. NEXT: back to the converter (generator rules, hand-imitated on unseen programs first).
OWNER 2026-12-06: profiler / estimator PARKED (count-only loading would fix the code change but not LLVM's wrong
block counts). Judge = simulator runs. FIRST JOB NEXT SESSION: sanity-test EVERY converter building block BEFORE
building any rule -- none is tested properly yet (only shown to pay once on a studied program):
word windows + $pack (dm001), load-once reuse (dm001), independent copies (dg001), exact reciprocal (dg001, h052),
small-domain table (dg001 yes / dg003 x1.05), $cmov for branches (dg001), word load + $slice (dg001), interleaving
(dg009), popcount / bit tricks from lane ops (dg009; float trick NOT allowed), full unroll of small fixed loops (dm001).
Protocol per block: 2 unseen programs where the compile-1 report says it applies + 1 where it must not fire;
prediction written first; hand-imitated in C; check2 correct + ticks; record prediction vs result.
PLANNER (owner 2026-12-06): the missing piece between REPORT and JUDGE is a PLANNER (LLVM LoopVectorizationPlanner /
VPlan, MLGO, TVM Ansor / MetaSchedule, Halide autoscheduler: generator -> learned cost model ranks -> measure top few).
The LLVM loop vectorizer is only ONE block (lane ops); it cannot restructure (windows + $pack, copies, reciprocal,
tables, interleave, bit tricks). Running: blocks5 agent (5 unseen programs, all families B1-B18 + data types, ablations,
watcher data, flow/blocks5/). NEXT: TVM-STYLE PLANNER TEST (after blocks5 is checked): training = blocks5 watcher data
only; a blind agent plays the planner on NEW unseen programs: report -> legal candidates (families + types +
restructurings) -> ranking + predicted ticks WRITTEN FIRST -> measure only its top 2-3; a second run measures many more
candidates on the same programs. Decision: top 2-3 contains the best / near-best? measurements saved vs exhaustive?
predicted ticks close? Build the planner only if yes.
BLOCKS5 RESULT (2026-12-06, Sonnet agent, flow/blocks5/SUMMARY.md; all 5 ALL versions CORRECT): kernel ticks
g018 95,518 -> 29,261 (x3.26; vu4 lanes 27,010 x3.54), g035 229,283 -> 95,779 (x2.39), m013 17,118 -> 6,720 (x2.55),
m022 108,508 -> 50,640 (x2.14), x022 57,503 -> 14,584 (x3.94). MY SPOT-CHECK: x022 and m013 recomputed with check2 /
kernel2: identical numbers, CORRECT. IPB of the ALL versions stays ~3 (x022 2.36 -> 3.06, m013 4.84 -> 3.08): faster
by fewer instructions, bundles NOT fuller -> IPB >= 5 yardstick not met.
Per block (ablation): B9 SWAR popcount + $vreduce +68k (g018); B1 word load + $dot +61.7k / +10.7k / +3.5k, -3.8k on
x022 (compiler already forms $dot), WRONG on g035; B2 load-once +16k (x022); B6 $cmov +26.6k (g035) but hurt 3 others
slightly; B10 full unroll helps where it makes masks constant; B8 interleave -1.2k (g035); B3 copies -0.6k (g018);
B4 reciprocal small +, never hurt, exact; B7 $slice small; B5 / B12 / B14 / B15 / B16 / B17 no pattern or blocked by
the ap_u128 vector-widen refusal. Data type mattered once (vu4 > vu8, g018).
Deviations: kernel = helpers hand-inlined into main for 4 programs (originals kept *.markers_only.c); g018 prediction
written after the run (not blind); predictions missed x1.9-2 on g035 / m022, within 3-20 % on x022 / m013.
FINDINGS TO VERIFY (held): (1) multi-byte array elements appear byte-reversed through ap_ld_be32 / be64 on uint16 /
uint32 arrays (agent: little-endian inside the big-endian word) -> explains B1 wrong on g035; check the memory layout
rule; (2) a local stack lookup table gave WRONG values in m022 (possible compiler bug -> reproduce); (3) int cast of a
64-bit $cmov result drops the upper half (expected C?).
NEXT: verify (1)-(2); then the TVM-style planner test with this watcher data as training.
FINDINGS CHECKED (2026-12-06): (1) byte order: NOT a hardware oddity -- APARA is consistently big-endian (uint16 elements
in order, each MSB first: 0x1100120113021403); the default gcc reference runs little-endian on the PC (0x0011011202...)
-> mis-judges word loads of multi-byte arrays. With APARA_REF_ENDIAN=big the test PASSES (price/tests/val_byteorder.c).
compile.sh / compile_plain.sh now default to APARA_REF_ENDIAN=big. g035's word-load version re-checked with the
big-endian reference: simulator == its golden, but its result still differs from the original (checksum, return) ->
genuinely wrong conversion (probably written against the wrong little-endian picture). (2) m022 stack lookup table:
failing version NOT kept -> unverifiable. (3) int cast of a 64-bit $cmov result drops the upper half = normal C
semantics, the agent's conversion mistake, not a compiler bug.
NOTE: the earlier blocks5 / blind-agent check2 verdicts used the little-endian reference; versions WITHOUT word loads of
multi-byte arrays are unaffected; versions WITH them must be re-checked with the big-endian reference.
BUG FIXES TESTED WITH THE BIG-ENDIAN RULE (2026-12-06):
- blocks5: all 5 ALL versions re-checked with APARA_REF_ENDIAN=big (compile.sh default now): CORRECT, same speed-ups.
- m022 "stack lookup table wrong": repro price/tests/val_stacktable(_u4).c (run-time 32 / 8 / 64-bit local tables,
  data-dependent indexes, inputs from memory, 37 / 49 stack accesses, plain + unroll 4): both CORRECT vs the big-endian
  reference -> no compiler bug reproduced (agent's failing version was not kept). (My own test needed 3 fixes: full
  unroll too big, values folded at compile time, signed-overflow UB caught by the oracle.)
- g035 word loads (B1 / B7): agent's code assumed byte-reversed elements (wrong little-endian picture): checksum used
  low-byte sums as high bytes, pairs byte-swapped, no tail for g_n % 4. Fixed (blocks5/g035_isqrt_rt/v_word_fixed):
  CORRECT vs the original under the big-endian reference, but 102,439 kernel ticks vs 95,779 without word loads ->
  correct but NOT worth it on g035 (the agent's "x6.22" came from its wrong version returning early).
- 64-bit $cmov value cast to int = normal C semantics (conversion mistake, not a compiler bug).
PLANNER TEST (washed spec, Sonnet agent, flow/planner5/, 2026-12-06): 5 unseen (m011 conv1d k3 pad, m020 conv2d valid
requant, g004 insertion sort, x023 masked row stats, m048 zero-point asym). Top 3 contained the overall best in 3/5,
within 5 % in 4/5 (m020 1.1 % off); g004 missed by 20.8 % (best combination only found in phase 2). Speed-ups of the
top-3 best: m011 x7.7, m020 x3.9, g004 x1.65 (best x2.0), m048 x1.27, x023 x3.0. Prediction error median 9 % (29
candidates), 21 % on the top-3 ones. Right knowledge: $dot over 8 int8 lanes with transposed copies (conv), word lanes +
$vreduce with masks on 16-bit data, B4 / unroll alone ~0. Wrong: branch-free insertion sort (B6) slower alone (pays
only with hoisted loads + running minima), scalar $cmov clamp x1.77 unexpected, $dot accumulate chain +12 % on m020,
B4 on init % loops -27 % (underpredicted), unroll_count 4 x1.8 worse on m048, blocks5 scaling factor unstable.
MY CHECK: PLAN.md last modified 03:39:43 < first candidate run (03:40:21 / 03:43:46); m011's 9 candidates recomputed
(check2 + kernel2): all CORRECT, best v_D 5,576 = report.
VERDICT: method works reasonably (4/5 within 5 %) with only 5 programs of training data; misses come from combinations
not generated (g004) and unstable effects ($cmov, accumulate chains, unroll). NEXT: build the planner as code:
generator (rules for the proven blocks + combinations), ranker (APARA machine model + watcher data), judge (top 3 on
the simulator); grow the watcher data with every run.
PLANNER BUILD STARTED (owner 2026-12-06: "train on our arsenal, expect 90-100 %"): ARSENAL FROZEN
apara-macros/arsenal/ (all 2,435 unique compute programs; train 1,744 / held-out 691, split by program name; 855
correctness set excluded; SHA256.txt). Expectation set with owner: 90-100 % = top 3 contains the best (realistic for
known blocks after training); 90-100 % of HAND speed needs planner + back-end work.
BUILD ORDER: (1) generator rules in the converter (clang tool apara-c-convert), one block at a time, each with legality
(types, alignment, big-endian, exactness) + correctness check + hand-imitation test before the next:
$dot + rearranged copies -> $vreduce word lanes -> $cmov for branches -> exact reciprocal -> load once -> full unroll
-> others; (2) ranker v0 = APARA machine model (PLANNER_SPEC.md, washed); (3) judge = top 3 on the simulator;
(4) training runs on train.txt (~4,000 simulator runs, overnight, 2-4 jobs + memwatch); (5) report on heldout.txt only.
PLANNER DATA (2026-12-06 morning, owner: "reach 99-100 %, use Sonnet for data"): TRAINING data = 2 Sonnet agents x 5
TRAINING-split programs (planner/datagen_batch1_{a,b}.txt -> planner/datagen/<prog>/RESULT.md + labels.jsonl: measured
best of 6-9 candidates incl. the planner's top 3). TEST data = ground-truth answer key on HELD-OUT programs, stratified
by kind (planner/testset_batch1.txt: pb_syrk, fn03_table, matmul16, agg_09, ma03_combo -> planner/testset/answers.jsonl,
8-12 candidates each, chosen WITHOUT looking at the planner's plan); planner.py train must NEVER read planner/testset/.
Score any planner version on testset: top-3 contains the best (or within 5 %). Repeat batches; track the hit rate.
Note to owner: 99-100 % may not exist (effects flip between programs); measured target = top-3 hit rate.
TEST SET BATCH 1 (2026-12-06, planner/testset/answers.jsonl): USEFUL 2 / 5 -- pb_syrk 10,105 -> 4,555 (x2.22, $dot vi32 +
word loads + interchange + unroll; caveat: input A all zeros -> weak correctness check), matmul16 1,112 -> 616 (x1.81,
transposed B + 4 $dot per element + unroll; runner-up lane $v + $replicate 696). Both re-checked by me: CORRECT, same ticks.
DEGENERATE (do not use for scoring): fn03_table 7 ticks (floor), agg_09 14 (best = constant folding = data-specific),
ma03_combo 79 -> 7 (variadic -> fixed-arity helpers, not an APARA instruction choice). Agent's check3.py copy falls back
to total ticks. LESSON: pick test programs by REAL WORK first: run compile 1 and keep only kernels >= ~2,000 ticks with
non-degenerate inputs, BEFORE spending an agent on them.
DATAGEN BATCH 1b (2026-12-06, planner/datagen/, labels.jsonl): state_machine 2,455 -> 1,329 (interleave + $cmov + unroll;
planner miss 70.6 %), c03_conv1d 6,106 -> 1,591 ($dot vi16 + $pack + windows, ALSO on the self-check loop = 72 % of the
"kernel"; planner families right, scope wrong), a10_i8_row_row_k32 910 -> 729 (planner HIT 0.8 %), fnv_hash 905 -> 450
(interleave + fusion + unroll, no APARA family; miss 10 %), batchnorm 4,373 -> 2,725 (sharing + reassociation; $dot / $cmov
slower; miss 7.8 %). Planner v0 strict hit 1 / 5. DATA-QUALITY ISSUES: (1) markers around all of main included the
SELF-CHECK in the kernel -> labels partly measure check-code speed-ups; (2) some candidates rewrote the self-check (e.g.
batchnorm shares the applied value with the reference) -- correctness still valid (check2 compares outputs with gcc's
golden of the ORIGINAL) but the gain is partly a weakened check. FIX for next batches: kernel markers must EXCLUDE the
self-check; the check code must stay byte-identical. PLANNER LESSON: 3 of 4 misses won by restructurings (interleave,
fusion, sharing) -> the ranker must rank restructurings, not only instruction families.
DATAGEN BATCH 1a (2026-12-06): sobel 5,878 -> 4,030 (windows + lane $v + lane $abs + full unroll; miss 48.7 %),
u16_weighted 1,195 -> 344 ($dot on the reference loop + full unroll; miss 26 %), i16_fir8 2,214 -> 654 (windows + one $dot
for y and reference + chain split; miss 9.5 %), hist_equalize 32,591 -> 9,500 (table + reciprocal + 4 sub-histograms +
$slice; miss 218.6 %), softmax_int 8,450 -> 1,019 (closed-form shift replacing a halving loop + reciprocal + branch-free
checks; miss 732 %). PLANNER v0 over all 10 training programs: strict hit 1 / 10.
VERDICT: the planner names the right FAMILIES but every best needed RESTRUCTURINGS (full unroll, chain split,
reciprocal, table, sub-histograms, interleave, fusion) and sometimes algebra -> v0's design (families first,
restructurings as an "always consider" note) is wrong. DATA ISSUES: self-check inside the kernel again (gains on the
reference loop); arsenal contains rewritten variants (a03 / a07 sources already had the R1x PACK rewrite) -> rebuild the
arsenal excluding rewriter outputs. NEXT (before more agents): (1) planner v1 ranks restructurings as first-class
candidates combined with families; (2) pipeline: kernel excludes the self-check, check code untouched, clean arsenal;
(3) retrain on hand + 10 labels, score on the 2 useful test answers; only then new batches.

## 2026-12-06 reshape check (not blind)
Families + reshaping (all triggered blocks + drop-one) reaches 8/10 measured winners vs planner v0 1/10; misses need algebra rules. See steps/RESHAPE_CHECK_20261206.md. Next: freeze trigger rules, blind test 3-5 new programs.

## 2026-12-06 planner v1 (fix 1 done, not blind-tested)
planner.py plan now lists reshapings (B3/B4/B5/B8/B10 from DIAG1 signals + loop headers) inside the candidates (all pieces + drop-one, up to 8). v0 archived in ~/llvm_src/archive_apara/planner_v0_20261206. Dev run on the 10: datagen/*/c1/PLANNER_V1.md. Known weaknesses: $dot (and other families) predicted where the program has no matching work (state machine, fnv, softmax, hist); fnv loop fusion not detected; partial unroll not a separate piece; algebra rules absent. Next: owner decision on ISA-evidence gate for families, then freeze + blind test.

## 2026-12-06 planner v1 FROZEN (sha in ~/llvm_src/archive_apara/planner_v1_frozen_20261206/SHA256)
Added: ISA gate (family only if the program has its work; $dot = multiply of loaded data feeding an add), while-loop bounds for B8/B10. Algebra rules NOT built: softmax halving loop and batchnorm sharing were both in the self-check (not real targets once data is clean). Next: blind test on 3-5 new programs (>= 2,000 ticks, check excluded), prediction first.

## 2026-12-06 KERNEL MEASUREMENT BUG FIXED (read first)
Old kernel ticks ignored code inlined from helpers (98/100 unseen100 programs) and counted the self-check. Fix: flow/kernel_lines.py (call-site chains from -apara-line-map-inline, now in compile.sh; image md5 unchanged), opmix2.py, kernel2.py, report1.py; regen with flow/regen_kfix.sh (old files *.pre_kfix). Originals archived in ~/llvm_src/archive_apara/kernel_fix_20261206. Blind test 1 (planner/blind1) paused: m055 HIT by tie (RESULT.md), m044 P1 43,071 / X1 45,900 vs base 22,071 (X2 not measured). Restart after regen + retrain. Compiler bugs found: $vcast widen vi32<-vi16 crashes (SplitVectorResult); macro word stores issued ~1/bundle.

## 2026-12-06 compiler fixes (tests/macro_fix_set_20261206: 54 programs, gen.py, run.sh, results.tsv)
1. Widening vcast macros crashed (v2i64 illegal, intrinsic never lowered). FIX: APARAISelLowering vcastWidenIntrinsic -> CASTW, DAGToDAG i64 halves; switch -apara-vcast-widen-fix (default on). Set: 26 crash->PASS, all others identical image.
2. Macro ld/st serialised (1 store/bundle). First fix (getTgtMemIntrinsic, -apara-macro-memops) had NO effect: memory operands dropped in isel because the intrinsics lack SDNPMemOperand. Second step: SDNPMemOperand added in IntrinsicsAPARA.td (ld/st/u128/u256; ldpi not). Pending rebuild + re-run.
Pre-existing, found by the set: ap_ld_u128/ap_st_u128 crash (same SplitVectorResult family); ldpi programs FAIL WIDE_ALIGN on and off.
855 set cannot exercise these (0 of 855 use the macros); owner prefers targeted sets.
Memory fix confirmed after SDNPMemOperand: run 2 in tests/macro_fix_set_20261206/RESULT.md (all PASS, never slower, up to x0.847, plain C identical).

## 2026-12-06 verification of today's bug claims (owner asked)
1 vcast: REAL (INSTRUCTION_CATALOGUE row 16 "widening form needs pair fix"); PASS compared all 18 output words vs big-endian gcc (skips = ap__E/ap__M reference tables only).
2 macro memops: REAL performance bug (MIR had no memory operands; off 16 bundles x1 store, on 4 bundles x3 stores; project practice gives memoperands, e.g. spills M2).
3 ldpi WIDE_ALIGN: FALSE ALARM in wide_align_check.py (ldpi writes value + new index = 2 values, read as 16-byte load); fixed, real wide checks unchanged (111/115/12/80).
4 kernel ticks: REAL in our pipeline (opmix comp counts main lines by design for hand-inlined programs; we applied it to helper-style programs). m044 exact 22,071 both ways.
Planner v2 + layer-1 search (planner2.py, search1.py, docs/PLANNER_STRUCTURE.md): blind1/search1: m055 705 -> 685 (accum-k4, x0.972; hand best 524), m047 no gain, m044 no gain (spills, pressure 40). Confirms hub lesson: plan-pass knobs are narrow; gains need layer-2 tools.

## 2026-12-06 three-tools dev study: docs/steps/THREE_TOOLS_DEV_20261206.md (misaligned-vload switches built, default OFF, dev m055 slower -> not verified)

## 2026-12-06 three-tools trust matrix (tests/three_tools_set_20261206/RESULT.md)
29 programs (14 designed in/out incl. 5 mixed + 15 unseen) x 8 settings: 0 wrong, 0 misaligned. Lanes 15/16 right (W2 misjudge); chain split 25/29 (4 misjudges, all "less interleave faster", m054 x0.68); misaligned-vload fired once x0.83 never worse; word-gather big wins where it fires, never worse. Next: interleave-count misjudges (APARA register model counts 56 regs: two classes), then W2 pricing, then word-gather default-flip verification.

Interleave fix attempts 1-4 recorded in tests/three_tools_set_20261206/RESULT.md: best (4) faster 3 / slower 2 / identical 39 on 29+fresh15, 0 wrong; fails never-worse; all switches OFF. Next: per-loop interleave choice by measurement.

## 2026-12-06 PART 1 (macro layer) CLOSED pending commit approval: docs/steps/PART1_MACRO_LAYER_CLOSEOUT_20261206.md (emit 704/704, integer values 0 wrong, memory PASS, 3 open owner decisions A pack>2 regs, B dirty operands, C floats)
