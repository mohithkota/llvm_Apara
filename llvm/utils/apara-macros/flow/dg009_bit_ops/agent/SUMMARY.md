# SUMMARY dg009_bit_ops
Best CORRECT version: agent/v16/dg009_bit_ops.c (generator agent/gen12.py, args `8 01342 0 4,8,16`), check2 VERDICT: CORRECT.
Kernel: **1,058 ticks, IPB 7.24 (7,657 instr)** vs original 3,652 ticks, IPB 6.89 (25,166 instr): x3.45 fewer ticks, 3.3x fewer instructions.

## Instruction mix, hot loop body (16 iterations x 8 word-pairs = 256 words; per iteration, 66 bundles, 478 instr)
& 88, >> 72, $st i8 48 (pop, par, clz bytes), | 32, + 26, $ld i64 24 (spill reloads of 64-bit constants), $v * (lane mul by 2^s) 24, $ld u32 16, - 16, << 16, $v - 16 (lane-wise negate and exponent bias), $st i32 16 (rev words), $cmov 16, $dot (vu4) 16, $st i64 13 (constant spills), $pack 8, $cast vf32 8, $cast i64 8, $dot $accumulate 8, $set 6. Nothing outside the loop but ~10 setup bundles.

## What mattered, in combination
1. Two words per 64-bit register ($pack of two u32) so SWAR work is halved; hand-interleaved source order over 8 pairs (this alone: 3,715/4,226 -> 1,779; the compiler does not interleave by itself).
2. $dot vu4 against 0x1111.. hi/lo masks: per-word popcount from 4-bit counts in ONE instruction each (removes the 3rd SWAR step and the multiply/shift), plus $dot $accumulate for the total.
3. Lane-wise $v * with $replicate by 2^s (vu8/vu16/vu32) = masked shift-left in one op (3 of 5 bit-reverse steps).
4. clz from the already computed bit-reversed word: lowest set bit via $v - (lane negate, no borrow between the 2 words) and &, then $cast vu32->vf32 (exponent = log2, exact for powers of 2), >>23, $v - bias, $cmov fixes zero input (32). Replaced a 27-op smear+popcount.
5. Popcount intermediates shared with bit reversal step 1 (t1, p).

## What did not work
- ap_ld_be64 / ap_st_u64 / wide stores on the int and byte arrays: oracle (little-endian host model) and hardware (big-endian) disagree on int arrays (FAIL); byte-array wide stores would be needed for pop/par/clz (6 byte stores per word pair = 13% of instrs) but cannot be verified. Narrow-array outputs stay byte stores.
- loop fission (IPB 2.25), clang unroll pragmas on long chains (no interleave), P=2/4/16 pairs (fewer ILP or spills), keeping scalars live for cmov tests (spills), cmov on a 64-bit register for a 32-bit word without cast (hardware compares wider: wrong), ap_vmul on vu4 (no such macro), total popcount computed after the loop from g_pop (worse).

## What the compiler still does badly (C cannot fix)
- 14 64-bit constants (5 masks, dot weights, 2^s multipliers, 127, 32) each need 4 $set; they do not fit with 8 interleaved pairs: ~37 spill ld/st per iteration (8%), and constants are reloaded from the stack rather than rematerialised.
- The scheduler follows source order; the loop body has ramp-up/ramp-down bundles with 2-5 of 8 slots (about 12 % of slots empty); no software pipelining across iterations.
- $cast ($i64)<-($u32) zero-extensions for scalar parts of 64-bit values, and 64-bit loads: int arrays cannot be loaded as one word (2 u32 loads + $pack per pair).
- No vector shifts / no clz / popcount instruction, byte stores cannot be merged.
