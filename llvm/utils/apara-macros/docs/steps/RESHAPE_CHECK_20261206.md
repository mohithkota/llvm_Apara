# Families + reshaping check on the 10 measured programs (2026-12-06)

NOT BLIND: done after seeing all results (datagen/*/RESULT.md). It only says whether the winners can be BUILT from
known blocks; it does not prove a planner would find them. A blind test is still needed.

Scheme checked: "apply every triggered block (families + reshapings) together, plus drop-one variants, measure all,
keep the fastest". Hit = a candidate of this scheme within 5 % of the measured best.

| program | best ticks | best built from | known blocks only? | scheme hit |
|---|---|---|---|---|
| state_machine | 1,329 | B8 fuse + B2 + B6 cmov + peel + unroll 4 | yes | yes (all = best) |
| hist_equalize | 9,500 | B4 + B5 + strength red. + B1/B7 + B8 fuse + B3 sub-hist | yes (H9 9,618 without the "hist2 = hist" insight) | yes |
| sobel | 4,030 | B1 + B12 lanes + B14 abs + B10 full unroll | yes | yes; dot variant (10,288) must be a separate candidate |
| batchnorm | 2,725 | ALGEBRA (ref folded into apply) + B3 + unroll | no: sharing needs an algebra rule; without it best = 4,169 (+53 %) | no; adding cmov hurt (3,253) |
| a03 fir8 | 654 | B1 + B10 + B13 on reference + B3 chain split | yes | yes |
| a07 weighted | 344 | B13 on reference + B10 full unroll | yes | yes (all incl. B3 = 357, +3.8 %) |
| a10 i8 row | 729 | B1 + B2 + B3 dot tree + dot reference | yes | yes (planner v0 also hit) |
| fnv hash | 450 | B8 fuse + init fused + unroll 8 | yes | yes via drop-one (word slice hurt +8 %) |
| conv1d | 1,591 | B1 + B13 + pack, in BOTH loops | yes | yes (blocks must apply to every loop) |
| softmax | 1,019 | ALGEBRA (halving loop -> v >> q) + B4 + B6 + B3 | no: closed form missing; without it ~8,100 (+700 %) | no |

Result: 8 of 10 reachable with known blocks (planner v0: 1 of 10). The 2 misses need algebra rules
(shared subexpression between compute and reference; closed form of a repeated-shift loop).

Lessons for the design:
1. Combining all triggered blocks was the best or within 5 % in 6 of 10; drop-one variants rescue 2 more.
2. Blocks that hurt when added: $cmov (batchnorm +19 %), word $slice (fnv +8 %), $dot instead of lanes (sobel +155 %),
   $dot on scalar-friendly code (batchnorm dotw +172 %). So measurement must pick, not a fixed recipe.
3. Full unroll (B10) was in 6 of 10 winners: it must be a real candidate dimension.
4. Blocks must be applied to every hot loop, including the reference/check loop (conv1d, a03, a07).
5. Caveat: several gains are on the self-check loop; the clean-data fix (kernel without check) may change ranks.

Cost: about 5-7 builds per program, cheap if blocks are automatic. Today only R1c is automatic; the others were
written by hand (agents). The generator is the real missing piece.

Next: freeze the trigger rules in writing first, then a blind test on 3-5 new programs (>= 2,000 ticks, check
excluded from the kernel), prediction written before measuring.
