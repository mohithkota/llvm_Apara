# RESULT .

| candidate | blocks | families in machine code | types | correct | kernel ticks | IPB |
|---|---|---|---|---|---|---|
| c1 | compile 1 (inlined original) | $dot, $cmov | as source | CORRECT (baseline) | 2,214 | 4.65 |
| F1 | B2 load once + B10: reference rewritten as gather with h in registers (scalar, no scatter) | $dot, $cmov | i32 scalar (i16 loads) | yes | 1,217 | 6.48 |
| F2 | B13 $dot/$accumulate for the reference (reuses packed word copies of c1) | $dot, $cmov | vi16 dot | yes | 995 | 6.43 |
| F3 | B1 packed copies filled from aligned word loads + shifts (B10 unroll 4), c1 scatter reference kept | $dot, $cmov | vi16 dot, u64 words | yes | 2,036 | 4.17 |
| F4 | F3 fill + B13 dot also gives the reference (one dot feeds y and ref) | $dot, $cmov | vi16 dot, u64 words | yes | 716 | 5.59 |
| F5 | F2 + B3 independent copies: MIX chain split into blocks of 4 with constant powers of 31 | $dot, $cmov | vi16 dot, u32 | yes | 945 | 6.80 |
| F6 **BEST** | F4 + B3 chain split (all blocks) | $dot, $cmov | vi16 dot, u64 words, u32 | yes | 654 | 6.01 |

c1 kernel ticks 2,214; best F6 654 (x3.39); families added over c1: []

Failed attempts (kept in failed_attempt1/): word-window compute with NO packed static arrays (F3/F4/F6 first version) gave the right y/ref/checksum values
but check2 said NOT CORRECT because the c1 rewrite's static object __apx1_0 (golden value) no longer exists (a store-only copy was dead-code-eliminated;
kernel 601 / 551 ticks). Fix (attempt 2): keep the packed array and read it back through the dot loop -> CORRECT (F3, F4, F6 above).

Planner comparison: planner top-3 built as far as legal = F4 716 ticks; best F6 654; gap 9.5 %. top3_hit = false (strict: best not within 5 % of the best top-3-family-only build). top-3 (dot+wide_load) realised as F4 716 (+9.5 %); best adds B3 chain split; F2 dot-only on c1 packing 995. First F3/F4/F6 build NOT CORRECT (dropped static object __apx1_0), fixed by reading it back
