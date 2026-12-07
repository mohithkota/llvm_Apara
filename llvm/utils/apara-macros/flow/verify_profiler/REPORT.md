# Independent verification of the profiler claims (C1, C2, C3)

All numbers recomputed from raw files with my own scripts in this folder: `vp.py` (mcode/trace/lines/prof parsers + C1),
`c2.py` (C2), `c3.py` (C3), `ex.py` (blocks sharing a source line). Nothing under est10 was modified. No existing price/ script or .md was read.
Trace: every line containing `McodeInstructionBundle`, pc parsed from `pc=0x..`; ticks = number of such lines (equals `Stopped after N ticks` in m.qlog in all 12 runs checked).
Block runs: I computed both "executed bundles / bundles in block" and "executions of the first bundle"; they were equal for every block that matters.

## C1 - profile (prof_inl) vs raw run (c1_inl/run)  : VERIFIED (6/6 programs)
Rule recomputed independently: count(ctx,line,disc) = MAX over blocks carrying that loc (with the same inline chain) of runs x dup; head = entries of function label.

| program | profile entries compared | mismatches | nonzero keys I found that the profile lacks | head (profile / mine) | total = sum of body? |
|---|---|---|---|---|---|
| g005_shell_sort | 29 | 0 | 0 | main 1/1 | yes (273329) |
| g028_union_find_rt | 56 | 0 | 0 | main 1/1 | yes (47328) |
| m009_fc_colmajor_clamp | 28 | 0 | 0 | main 1/1 | yes (5265) |
| m038_row_minmax_argmax | 37 | 0 | 0 | main 1/1 | yes (6261) |
| g024_bytecode_vm_rt | 74 | 0 | 0 | main 1/1, run 60/60 | yes (1509, 97984) |
| x011_jacobi_interior | 42 | 0 | 0 | main 1/1 | yes (17970) |

So the file states exactly what the stated rule gives. Inline contexts (callsite offset.disc + callee) map correctly.

### Is the MAX-of-(runs x dup) rule itself right? PARTLY. Examples (true counts from reading the C source):
1. RIGHT: g005 main line 10 (`if (g_a[i] != g_r[i])`, N=357): loop unrolled 17x, copy blocks run 21 times, dup 17 -> 357. Exact.
2. WRONG (undercount): g005 main line 7 (`cs ^= g_a[i] + i*3`, true 357): vector body main_bb14 runs 11 x dup 32 = 352, remainder main_bb15 runs 1 x dup 5 = 5. MAX gives 352; SUM gives 357. The profile says 352 (-1.4%). Pattern: body+remainder of the same loop are disjoint paths, MAX is wrong for them, SUM would be right.
3. WRONG (overcount): m038 scan_forward line 22 (`v = X[r][c]`, true 15 rows x 39 = 585). Two copies main_bb6 (104 runs) and main_bb9 (91 runs), each stamped dup 6. MAX = 104x6 = 624 (+6.7%); the real sum of work is 195 copy-runs x 3 = 585. The dup stamp (6) is not the number of source iterations per run of the copy here. The `for` line shows the same 624 for 5.1/5.2.
Verdict: fine for straight-line and cleanly unrolled code (errors 0), a few % off where one loop is split into body + remainder or duplicated twice. Small effect on these programs, but it is a source of error the claim does not mention.

## C2 - LLVM block frequencies (bfi_inl_real/llc.err, last print per function) x entry count vs real runs : FALSE in general
Entry count = real executions of the function label in the trace (equals head in the profile). Predicted ticks = sum(bundles x float x entry). All labelled BB<N> -> F_bb<N> found in the image (0 unmatched printed blocks in all 6; a few image blocks have no print, listed by c2.py).

| program | real ticks | predicted | error | blocks matched / within 1% |
|---|---|---|---|---|
| g005_shell_sort | 349326 | 357367 | +2.3% | 28 / 19 |
| g028_union_find_rt | 116318 | 112798 | -3.0% | 46 / 34 |
| m009_fc_colmajor_clamp | 8100 | 8111 | +0.1% | 19 / 17 |
| m038_row_minmax_argmax | 10562 | 15343 | +45.3% | 37 / 25 |
| g024_bytecode_vm_rt | 355622 | 7.9e10 | +22,000,000% (main) ; run alone -99% (350444 real vs 3351) | 60 / 14 |
| x011_jacobi_interior | 46527 | 43728 | -6.0% | 61 / 32 |

Worst blocks and reasons:
- g005: main_bb23 `land.rhs.i` (shell-sort inner loop with `j>=gap && a[j-gap]>tmp`) LLVM 4136 vs real 3230; bb24 2412 vs 1769; bb26/bb7 1872 vs 1606. The loop's two exit tests share the profile; per-iteration split is not recovered (+28%). Total masked by errors cancelling elsewhere.
- g028: errors tiny (445 vs 437, 435 vs 430); bb3 predicted 2 vs real 3. Good.
- m009: only blocks with real=0 given 1 (versioned `if.else.i.1/.2`, 7 ticks each). Good.
- m038: `while.body.i` (bb10) 208 vs real 104 and `while.body.i.1` (bb21) 195 vs 91; `for.body8.i` bb6 208 vs 104, `.1` copy bb18 195 vs 91. Each of the two duplicated copies (".1" = second copy created by peeling/unroll) is credited with the loop's full count, so the pair is counted about 2x (403 predicted vs 195 real copy-runs). This is the 45% total error.
- g024: two separate failures.
  (a) main: loop `while.body` (BB18) float 4.26e8, `for.body49` 7.6e9, real 30 and 538. The frequency explodes (count saturates near 2^54). Entry is 1, exit block float 1.0, so flow is not conserved. Cause visible in m.ll: the inner-loop exit branch of `run` is irrelevant; for main, the loop latch has !prof weights fine but the loop exit probability computed ~2e-9. I did not pin this down for main beyond: loop with exit paths of weight 0.
  (b) run (the VM interpreter loop, 60 calls, 14288 loop iterations): LLVM gives the loop header 119.6 executions vs real 14288 (120x too low); all switch cases scaled the same. The IR has correct per-edge weights (`!178 = {0,14288}`, switch `{60,1704,...}`) but the loop latch got `!267 = branch_weights 7115, 7113`, i.e. ~50% exit probability per iteration; the exit block `for.end123` contains a phi with the loop's own debug line (`!dbg !175`), so the sample loader credits the exit block with the loop-body count and splits the latch 50/50. Likely cause (IR evidence, mechanism inferred).
- x011: `bvfast` (border-version fast-path clones) `if.end.bvfast.bvfast.bvfast` LLVM 917 vs real 1368, `for.body28.bvfast.bvfast` 1198 vs 1512; `if.end.bvfast168.bvfast` predicted 93.5 vs real 0. The profile cannot say which versioned clone runs; it spreads counts by line over fast and slow clone. Also vector.body 60 vs 40.
So "float x entry = real runs" holds exactly only in simple loops (g028, m009); it fails on: loops with a loop-line phi in the exit block (g024 run), duplicated copies (m038), versioned clones (x011), multi-condition loops (g005). Totals can look good (g005, g028, m009, x011 within 6%) partly through cancelling errors (x011: matched blocks sum 47964 real vs 46527 total, errors of both signs).

## C3 - does the profile change the generated code? : TRUE it changes code, but the comparison as set up is confounded
est_real (no profile) vs bfi_inl_real (profile). m.aligned.mcode differs for ALL 6 programs, but also: **est_real was built with a different clang and llc binary** (STAMP.txt sha: clang dfe116e5.. / llc 524b8fbc.. vs 5ee96ea6.. / c4927c79..; dates 12-05 23:36 vs 12-06 00:17). Flags are identical except `-print-machine-bfi -sample-profile-use-profi` added in bfi (and m.ll of bfi_inl_real has branch_weights 8-23 and !prof, est_real has none, so the profile was applied). Therefore ticks differences cannot be attributed to the profile alone.

| program | est_real bundles / ticks | bfi_inl_real bundles / ticks | ticks change | differing mcode lines |
|---|---|---|---|---|
| g005 | 104 / 349326 | 104 / 349326 | 0.0% (only register renaming) | 82 |
| g028 | 227 / 129081 | 225 / 116318 | -9.9% | 3306 |
| m009 | 279 / 8239 | 279 / 8100 | -1.7% | 4076 |
| m038 | 260 / 10043 | 265 / 10562 | +5.2% | 4458 |
| g024 | 250 / 359772 | 271 / 355622 | -1.2% | 4595 |
| x011 | 393 / 45720 | 418 / 46527 | +1.8% | 7192 |
(c1_inl is not a valid control: it has different flags, e.g. no `-fno-unroll-loops`/`-force-vector-width`, and ticks differ by up to 2x.)
Verdict: code changes (yes), effect on ticks mixed (-9.9% .. +5.2%), cause = profile + binary change not separable. A true control needs est_real rebuilt with the same clang/llc binary.

## Single most important problem
C2 fails badly on g024: the profiled loop header of the interpreter `run` is predicted 120x too low and main's loop 1e7x too high; root cause visible in the IR as the 50/50 latch weight `!267` produced from the exit block's phi carrying the loop line. Second: C3 compares builds from different compiler binaries.

---------------------------------------------------------------------------------------------------
# EXTENSION: 10 new unseen programs (built by me, same binaries for with/without profile)

Pick (random.seed(20261208), union of list_gen/list_ml/list_xgen/list_xml, minus excluded prefixes, shuffle, first 10 that exist) is in `picked.txt`:
x009_box_blur_clamp, m040_linear_grad_outer, m045_quant_per_channel, m003_batched_matmul_rt, m019_depthwise_s2_hwc_rt, x002_dense_int8_lut_act, m028_syr_lower_mirror_rt, g006_counting_sort_rt, g007_merge_sort_bottomup, g039_particles_bounce_rt.
Odd positions (1,3,5,7,9) use `-fno-unroll-loops`, even use `-mllvm -force-vector-width=8`. Build script `build.sh`, analysis `newrun.sh` (symlinks prof_inl/est_real/bfi_inl_real onto the new dirs). Work dirs: `new/<prog>/{c1_inl,prof,with_prof,no_prof}`.
Here with_prof and no_prof use the SAME clang/llc binary, so C3 is a clean control (unlike the first six).

| program | kind | C1: entries, mismatches (first-bundle rule) | C1 mismatches (avg-bundle rule from the task text) | C2 real ticks | C2 predicted | C2 error | C3 ticks no_prof -> with_prof | C3 mcode |
|---|---|---|---|---|---|---|---|---|
| x009_box_blur_clamp | nounroll | 31, 0 | 0 | 251942 | 3.1e14 | +1.2e11 % (loop float 3.9e13 vs real 18000) | 233942 -> 251942 (+7.7%) | differs |
| m040_linear_grad_outer | vf8 | 34, 0 | 0 | 8762 | 1.2e13 | +1.4e11 % (floats ~2^31..1e11) | 8834 -> 8762 (-0.8%) | differs |
| m045_quant_per_channel | nounroll | 55, 0 | 0 | 10005 | 8320 | -16.8% (vector.body230: 26 vs real 104) | 9805 -> 10005 (+2.0%) | differs |
| m003_batched_matmul_rt | vf8 | 23, 0 | 2 | 6590 | 3592 | -45.5% (for.cond10.preheader 37.8 vs 245) | 6485 -> 6590 (+1.6%) | differs |
| m019_depthwise_s2_hwc_rt | nounroll | 56, 0 (after merging duplicate lines.txt labels, see below) | 5 | 103065 | 7.9e13 | +7.7e10 % (vector.body347 1.3e13 vs real 36) | 83965 -> 103065 (+22.7%) | differs |
| x002_dense_int8_lut_act | vf8 | 25, 0 | 0 | 2858 | 3095 | +8.3% | 2856 -> 2858 (+0.1%) | differs |
| m028_syr_lower_mirror_rt | nounroll | 28, 0 | 2 | 21744 | 18668 | -14.1% (for.body5.i 49 vs 351) | 19637 -> 21744 (+10.7%) | differs |
| g006_counting_sort_rt | vf8 | 32, 0 | 0 | 225588 | 240401 | +6.6% | 225925 -> 225588 (-0.1%) | differs |
| g007_merge_sort_bottomup | nounroll | 32, 0 | 1 | 805802 | 914883 | +13.5% | 803286 -> 805802 (+0.3%) | differs |
| g039_particles_bounce_rt | vf8 | 49, 0 | 0 | BUILD FAILED both with and without profile: "BACKEND_ERROR APARA: the program does not fit IMEM (4096 words) even at code-size guard level 4" (c1_inl build passed, 295590 ticks) | - | - | - | - |

## New findings from the extension
1. C1 rule text vs tool: the stated rule says block executions = executed bundles / bundles in block. That does NOT reproduce the profile in 4 of the 9 new programs where a block has an early exit / predicated tail (m003, m019, m028, g007; 1-5 entries each, e.g. m003 main:13.1 prof 35, avg-rule 25). The tool actually uses executions of the block's FIRST bundle, and with that rule every entry of all 16 profiles matches (0 mismatches). Counting only the first bundle overstates blocks that leave early (35 vs 25 of its bundles on average).
2. m019: `lines.txt` contains 99 labels that appear TWICE (two different block entries named e.g. main_bb88: one `main:12.1.56 main:15.0.56`, one `dw_s2:11.1.9@main:6.0 ...`). The tool credits the same executed block to both, so main line 12.1 = 26880 (block run 480 x dup 56) even though in the final image that block belongs to the inlined dw_s2 loop. The profile arithmetic is faithful, the input is ambiguous, and the main:12/13/15 counts are probably inflated (the other 15 programs have zero duplicate labels). Verdict m019 C1: PARTLY.
3. C2 blow-up is not rare: 3 of 9 new built programs (x009, m040, m019) get loop frequencies of 1e9..1e13 (several floats ~2147483647.8 = 2^31 saturation), which makes "sum(bundles x runs)" meaningless; plus g024 earlier = 4 of 15. In x009 the huge block is `for.body29` (real 18000, LLVM 3.9e13), neighbours `for.body23`/`for.end41` ~2.15e9. Same signature as g024: loop whose exit probability is estimated ~0.
4. Profile makes the code slower on the clean control in 7 of 9 (x009 +7.7%, m019 +22.7%, m028 +10.7%, m045 +2.0%, m003 +1.6%, g007 +0.3%, x002 +0.1%); faster only in m040 -0.8% and g006 -0.1%. All 9 mcode differ.

# OVERALL VERDICT over all 16 programs (6 + 10)

| claim | result |
|---|---|
| C1 profile file correct | Arithmetic: 16/16 files equal the stated MAX(first-bundle runs x dup) rule exactly (0 mismatched entries, 0 missing). The rule as TEXT (bundles/nb average) fits only 12/16. 1/16 (m019) built from an ambiguous line map (duplicate labels). The rule itself undercounts/overcounts where a loop is split into body + remainder or duplicated (g005 352 vs 357, m038 624 vs 585). VERIFIED for fidelity to the rule, PARTLY for being the true source-line counts. |
| C2 LLVM float x entry = real runs, total ticks predicted | Built 15 (g039 failed). Within 10% of real total ticks: 6/15 (g005 +2.3, g028 -3.0, m009 +0.1, x011 -6.0, g006 +6.6, x002 +8.3). Off by 10-50%: 5 (m038 +45, m003 -45, m045 -17, m028 -14, g007 +13.5). Off by 10^6 and more (nonsense): 4 (g024, m019, m040, x009). Per-block exact (<1%) only for the simple blocks. FALSE as a general claim. |
| C3 profile changes the code | 15/15 built pairs have different mcode (bundle counts differ in 13/15). Tick change measurable in 14/15 (g005 identical ticks, only register renaming). On the 9 clean controls: 7 slower, 2 slightly faster, median +1.6%, worst +22.7% (m019). For the first six the control used a different compiler binary, so only the 9 new ones prove a profile effect. TRUE (changes code) but the effect is neutral-to-negative. |

Most important problem: LLVM's frequency inference blows up on loops (4/15 programs give 1e6..1e13 x too high, 6/15 are wrong by >10%), so profile-driven decisions rest on bad numbers; and when the profile is on, 7/9 clean builds got slower.
