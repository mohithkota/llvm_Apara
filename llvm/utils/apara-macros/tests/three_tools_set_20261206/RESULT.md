# Three tools trust matrix -- result (judged by CRITERIA.md)

| program | c1 | mv | fvw4 | wg | dot | fvi1 | k1 | k4 | lanes | word windows | chain split |
|---|---|---|---|---|---|---|---|---|---|---|---|
| C1_chain_sum_i32 | 455 | 455 x1.00 | 1321 x2.90 | 455 x1.00 | 455 x1.00 | 576 x1.27 | 455 x1.00 | 455 x1.00 | TRUST (refusal right) | not fired (identical) | TRUST |
| C2_chain_recurrence | 2243 | 2243 x1.00 | 2243 x1.00 | 2243 x1.00 | 2243 x1.00 | 2243 x1.00 | 2243 x1.00 | 2243 x1.00 | TRUST (refusal right) | not fired (identical) | TRUST |
| C3_chain_max_count_branchy | 2640 | 2640 x1.00 | 2640 x1.00 | 2640 x1.00 | 2640 x1.00 | 2640 x1.00 | 2640 x1.00 | 2640 x1.00 | TRUST (refusal right) | not fired (identical) | TRUST |
| L1_lanes_elementwise_i16 | 144 | 144 x1.00 | 144 x1.00 | 144 x1.00 | 144 x1.00 | 144 x1.00 | 144 x1.00 | 144 x1.00 | c1 vectorised (1); fvw4 x1.00 | not fired (identical) | TRUST |
| L2_lanes_varshift_div | 700 | 700 x1.00 | 1220 x1.74 | 700 x1.00 | 700 x1.00 | 700 x1.00 | 700 x1.00 | 700 x1.00 | TRUST (refusal right) | not fired (identical) | TRUST |
| L3_lanes_dot_i8 | 46 | 46 x1.00 | 3014 x65.52 | 46 x1.00 | 46 x1.00 | 72 x1.57 | 46 x1.00 | 46 x1.00 | c1 vectorised (1); fvw4 x65.52 | not fired (identical) | TRUST |
| W1_words_misaligned_rows | 277 | 277 x1.00 | 442 x1.60 | 277 x1.00 | 277 x1.00 | 458 x1.65 | 458 x1.65 | 277 x1.00 | TRUST (refusal right) | not fired (identical) | TRUST |
| W2_words_aligned_only | 288 | 288 x1.00 | 160 x0.56 | 288 x1.00 | 288 x1.00 | 288 x1.00 | 288 x1.00 | 288 x1.00 | MISJUDGE (lanes faster) | not fired (identical) | TRUST |
| W3_words_byte_gather_be | 266 | 266 x1.00 | 432 x1.62 | 96 x0.36 | 266 x1.00 | 266 x1.00 | 266 x1.00 | 266 x1.00 | TRUST (refusal right) | not fired (identical) | TRUST |
| X1_mixed_stencil_rows_sum | 1157 | 966 x0.83 | 1157 x1.00 | 1157 x1.00 | 1157 x1.00 | 1089 x0.94 | 1157 x1.00 | 1157 x1.00 | c1 vectorised (2); fvw4 x1.00 | TRUST (fired, x0.83) | MISJUDGE (best x0.94) |
| g001_lcs_backtrack | 15721 | 15721 x1.00 | 15721 x1.00 | 15721 x1.00 | 15721 x1.00 | 15724 x1.00 | 15724 x1.00 | 15721 x1.00 | TRUST (refusal right) | not fired (identical) | TRUST |
| g009_kth_select | 280884 | 280884 x1.00 | 586223 x2.09 | 280884 x1.00 | 280884 x1.00 | 337555 x1.20 | 280884 x1.00 | 280884 x1.00 | c1 vectorised (1); fvw4 x2.09 | not fired (identical) | TRUST |
| g012_sliding_window_sum_rt | 10670 | 10670 x1.00 | 10671 x1.00 | 10670 x1.00 | 10670 x1.00 | 10668 x1.00 | 10670 x1.00 | 10670 x1.00 | TRUST (refusal right) | not fired (identical) | TRUST |
| g029_box_filter3x3 | 21555 | 21555 x1.00 | 27760 x1.29 | 21555 x1.00 | 21555 x1.00 | 24069 x1.12 | 24069 x1.12 | 21562 x1.00 | TRUST (refusal right) | not fired (identical) | TRUST |
| g032_threshold_border_clear_rt | 11658 | 11658 x1.00 | **DEFECT** BACKEND_ERROR | 11658 x1.00 | 11658 x1.00 | 15127 x1.30 | 12452 x1.07 | 11658 x1.00 | n/a | not fired (identical) | TRUST |
| g037_gcd_lcm_rt | 19398 | 19398 x1.00 | 19398 x1.00 | 19398 x1.00 | 19398 x1.00 | 19398 x1.00 | 19398 x1.00 | 19398 x1.00 | TRUST (refusal right) | not fired (identical) | TRUST |
| m004_matmul_accum_colmajor | 3042 | 3042 x1.00 | 3402 x1.12 | 3042 x1.00 | 3042 x1.00 | 3420 x1.12 | 3060 x1.01 | 3042 x1.00 | c1 vectorised (1); fvw4 x1.12 | not fired (identical) | TRUST |
| m016_conv2d_s2_hwc_rt | 20841 | 20841 x1.00 | **DEFECT** BACKEND_ERROR | 20841 x1.00 | 20841 x1.00 | 20841 x1.00 | 20841 x1.00 | 20841 x1.00 | n/a | not fired (identical) | TRUST |
| m018_pointwise1x1_u8_rt | 73920 | 73920 x1.00 | 264192 x3.57 | 73920 x1.00 | 73920 x1.00 | 80448 x1.09 | 80448 x1.09 | 76992 x1.04 | c1 vectorised (1); fvw4 x3.57 | not fired (identical) | TRUST |
| m031_attn_softmax_int | 2903 | 2903 x1.00 | 7338 x2.53 | 2903 x1.00 | 2903 x1.00 | 5395 x1.86 | 2994 x1.03 | 2903 x1.00 | TRUST (refusal right) | not fired (identical) | TRUST |
| m033_attn_full_head | 5599 | 5599 x1.00 | **DEFECT** BACKEND_ERROR | 5599 x1.00 | 5599 x1.00 | 5599 x1.00 | 5599 x1.00 | 5599 x1.00 | n/a | not fired (identical) | TRUST |
| m039_act_histogram | 4990 | 4990 x1.00 | 4993 x1.00 | 4990 x1.00 | 4990 x1.00 | 4990 x1.00 | 4990 x1.00 | 4990 x1.00 | TRUST (refusal right) | not fired (identical) | TRUST |
| m053_scatter_add | 2308 | 2308 x1.00 | 3508 x1.52 | 2308 x1.00 | 2308 x1.00 | 2136 x0.93 | 2136 x0.93 | 2269 x0.98 | c1 vectorised (1); fvw4 x1.52 | not fired (identical) | MISJUDGE (best x0.93) |
| m054_residual_relu_mask | 6147 | 6147 x1.00 | **DEFECT** BACKEND_ERROR | 6147 x1.00 | 6147 x1.00 | 4172 x0.68 | 6202 x1.01 | 6147 x1.00 | n/a | not fired (identical) | MISJUDGE (best x0.68) |
| m057_gru_like | 7914 | 7914 x1.00 | **DEFECT** BACKEND_ERROR | 7914 x1.00 | 7914 x1.00 | 7914 x1.00 | 7914 x1.00 | 7914 x1.00 | n/a | not fired (identical) | TRUST |
| M2_mixed_lanes_vs_chain | 252 | 252 x1.00 | 252 x1.00 | 252 x1.00 | 252 x1.00 | 425 x1.69 | 252 x1.00 | 252 x1.00 | c1 vectorised (1); fvw4 x1.00 | not fired (identical) | TRUST |
| M3_mixed_windows_branches | 282 | 282 x1.00 | 462 x1.64 | 282 x1.00 | 282 x1.00 | 433 x1.54 | 433 x1.54 | 282 x1.00 | TRUST (refusal right) | not fired (identical) | TRUST |
| M4_mixed_aligned_and_misaligned | 88 | 88 x1.00 | 115 x1.31 | 88 x1.00 | 88 x1.00 | 91 x1.03 | 91 x1.03 | 88 x1.00 | TRUST (refusal right) | not fired (identical) | TRUST |
| M5_mixed_gather_feeds_sum | 263 | 263 x1.00 | 534 x2.03 | 71 x0.27 | 263 x1.00 | 238 x0.90 | 263 x1.00 | 263 x1.00 | TRUST (refusal right) | not fired (identical) | MISJUDGE (best x0.90) |

## Tally
| tool | verdict | programs |
|---|---|---|
| chain | MISJUDGE | 4 |
| chain | TRUST | 25 |
| lanes | MISJUDGE | 1 |
| lanes | TRUST | 15 |
| lanes | c1 | 8 |
| lanes | n/a | 5 |
| words | TRUST | 1 |
| words | not | 28 |

## Defects (wrong output or misaligned access)
- g032_threshold_border_clear_rt fvw4: BACKEND_ERROR correct=None 
- m016_conv2d_s2_hwc_rt fvw4: BACKEND_ERROR correct=None 
- m033_attn_full_head fvw4: BACKEND_ERROR correct=None 
- m054_residual_relu_mask fvw4: BACKEND_ERROR correct=None 
- m057_gru_like fvw4: BACKEND_ERROR correct=None 

## Verdict (2026-12-06; 29 programs = 14 designed + 15 unseen, 8 settings, 232 cells)
Correctness: 0 wrong outputs, 0 misaligned accesses (align_audit) in every cell that built. The 5 "DEFECT" cells are all
fvw4 (forced lanes): "program does not fit IMEM (4096 words) even at code-size guard level 4" = a clean refusal of an
over-sized FORCED build, not wrong code (production c1 builds all fit).
Lanes (LoopVectorizer decision): 15 of 16 refusals right; 1 MISJUDGE W2 (aligned column sums, forced x0.56). Where c1
  vectorises (8 programs) forcing width 4 was never better (x1.00 .. x3.57). Trusted, one pricing miss to trace.
Chain split (interleave count: LV + AccumPlan): 25 of 29 right; 4 MISJUDGE, ALL in the same direction -- less
  interleaving is faster: X1 x0.94, M5 x0.90, m053 x0.93, m054 x0.68 (2 unseen). General issue -> next to fix.
Word windows (-apara-misaligned-vload, new): fired on 1 (X1 x0.83, correct, aligned), never slower, identical on 28.
  Fires only on loops the vectoriser already vectorised (W1 prediction MISSED for that reason).
Byte gathers (-apara-word-gather, existing opt-in): designed W3 x0.36, M5 x0.27; identical on all 15 unseen; never worse.
$dot (-apara-ml-dot): no change anywhere.
Prediction misses (as written in CRITERIA.md): W1 not faster (did not fire); C1 c1 equal to k1 (not faster).

## Chain-split misjudges -- cause check (2026-12-06, before any fix)
Hypothesis "vectoriser counts 56 registers (two classes) -> too many copies -> spills" REFUTED on m054: 0 real spill
ld/st in c1 and fvi1; -apara-one-register-class gives the identical image (CORRECT).
| program | finding |
|---|---|
| m054 (unseen, x0.68) | IC 4 on a loop with 26 branches (41 blocks): APARA ends a bundle at every branch, copies cannot overlap; 22.7 vs 15.4 ticks/element |
| m053 (unseen, x0.93) | IC already 1; the vectoriser turned a branchy loop (10 branches) into lanes: 588 vs 426 ticks plain -> lanes misjudge, same family |
| X1 (x0.94) | IC 4 on 2-block loops; spills in both versions; small, cause unclear |
| M5 (x0.90) | IC 4 on a single-block loop; no spills, no branches; small, cause unclear |
Soft registers (owner 2026-11-23): built only in the pipeliner gate (-apara-swp-maxlive, -apara-swp-spill-cost, on in
production); interleave (LV, AccumPlan) uses hard counts. Not the cause of these 4 (no spills).
Next candidate (general, APARA rule): interleave / vectorise cost of loops with branches must use "every branch ends a bundle".

## Fix attempt 1: -apara-accum-owns-scalar (default OFF) -- FAILS never-worse
(a) TTI getMaxInterleaveFactor(scalar VF) = 1 (LLVM's "loop cost < 20 -> interleave" CPU rule off) so AccumPlan-post
decides scalar loops; (b) AccumPlan: k = 1 when the body branches inside. Root cause on m054 confirmed by trace: LV
chose IC 4 itself ("Interleaving to expose ILP"), marking the loop vectorised, so AccumPlan-post skipped it.
29 + fresh 15: 0 wrong, 0 misaligned; faster 6 (m054 x0.68, m001 x0.74 fresh, m053 x0.93, m029 x0.93 fresh,
m034 x0.94 fresh, M5 x0.91); slower 9 (m031 x1.50, g010 x1.14 fresh, g032 x1.13, g009 x1.06, g025 x1.04 fresh,
m025 x1.02, C1 x1.007 (AccumPlan k 8 vs LLVM 4: merge cost of 8 partial sums not in its model), g029, g012); 21 same image.
Cause of the losses: (a) removes LLVM's interleave from loops AccumPlan cannot hint (its strict independence proof).
Fix attempt 2: -apara-branch-ic1 = only (b) as a pre-vectoriser hint interleave.count = 1 on innermost loops that still
branch inside; every other loop keeps its old choice. (running)

## Fix attempts 2-4 (all default OFF; 29 + fresh 15; 0 wrong, 0 misaligned in every run)
| attempt | rule | faster | slower | identical |
|---|---|---|---|---|
| 2 -apara-branch-ic1 | pre-vectoriser hint IC 1 on loops with branches | 3 | 5 (m031 x1.54: the hint kept a loop scalar that c1 flattened into selects and vectorised) | 36 |
| 3 pil + accum-branch-k1 (branches) | LV: no aggressive reduction interleave for scalar loops needing predication; AccumPlan k 1 | (4 checked) m054 fixed, m031 / g010 still slower | | |
| 4 pil + accum-branch-k1 (refined: conditional blocks WITH LOADS / STORES) | same two places, only memory under a condition | 3 (m054 x0.68, m034 x0.90 fresh, m053 x0.93) | 2 (g010 x1.14 fresh, m025 x1.02 fresh) | 39 |
Root cause found (m054, by LV trace): APARA's own L3 hook enableAggressiveInterleaving(reductions) makes LV return IC 4
for a scalar loop whose conditional blocks load memory (cannot be flattened), 41 blocks, no overlap.
Why no static rule passes: g010's query loop also has a conditional load; there LV's 4 interleaved copies (8.7 ticks /
query) beat the unroller's version that replaces them (11) -- both keep branches. The same feature predicts opposite
outcomes. Decision: do not guess a 5th rule. Per-loop choice by MEASUREMENT (build both interleave choices, keep the
faster; never worse by construction) is the honest next step -- owner rule "compiler chooses combinations by search".
Code kept, all OFF: -apara-accum-owns-scalar, -apara-branch-ic1, -apara-accum-branch-k1, -lv-no-aggressive-il-scalar-pred.
