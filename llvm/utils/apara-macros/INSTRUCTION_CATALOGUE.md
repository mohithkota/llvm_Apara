# APARA instruction catalogue for the converter (owner 2026-12-05: EVERY APARA instruction, wherever C allows it)

The converter's job is NOT "$dot". It is: for every APARA instruction family, recognise the C pattern that the
instruction does in one step, and write the macro there (in hot loops the compiler failed on -- two-compile flow,
PLAN.md). Plain one-to-one ops (+ - * & | ...) stay C (rule A showed: as macros they only block LLVM).

## Use today (20 HIL programs, executed instructions, whole program; hand = hand mcode trace, ours = today's compiler)
| instruction | programs using it: hand | ours | executed: hand | ours | hand uses it, ours never |
|---|---|---|---|---|---|
| $dot / $dot $accumulate | 16 | 2 | 17,881 | 2,200 | dg001 dg006 dg008 dg009 dm001 dm002 dm008 dm009 h010 h037 h047 h052 h064 h092 |
| $pack | 6 | 0 | 1,052 | 0 | dg001 dg009 dm001 dm002 dm006 h064 |
| $slice | 4 | 0 | 1,337 | 0 | dg001 dg009 dm009 h086 |
| $vreduce (+ / max / min) | 3 | 0 | 151 | 0 | dg001 dm006 h052 |
| $v (+ - *, $replicate) | 9 | 3 | 4,543 | 1,717 | dg004 dg006 dg009 dm001 dm008 h052 |
| $cmov | 14 | 20 | 7,734 | 54,475 | - |
| $cast | 9 | 20 | 2,383 | 80,822 | (ours 34x more: per-element extends) |
| scalar ALU | 20 | 20 | 40,608 | 919,439 | (ours 23x more) |
| branches | 16 | 20 | 1,506 | 191,852 | (ours 127x more) |
| loads / stores | 20 | 20 | 26,686 | 275,912 | (ours 10x more: byte at a time) |

## Catalogue: instruction -> C pattern -> converter rule
| # | instruction (ISA rows) | does in one step | C pattern to detect (property of the code) | macro | rule status |
|---|---|---|---|---|---|
| 1 | `$ld ($u64/$i64)` word load (14) | 8 bytes / 4 shorts / 2 ints at once | consecutive narrow elements of an array read in the same iteration or by consecutive iterations (unrolled / vector-able), aligned start | `ap_ld_be64`, `ap_ld_u64` | todo (W) |
| 2 | `$ld` post-increment `[r + r ++n]` (12) | load + pointer advance | array walk with index += const in a loop | `ap_ldpi_<t>` | macro OK; compiler mostly does it; low priority |
| 3 | `$st` wide `$u128/$u256` (2+2) | 16 / 32 bytes stored | copy / clear of consecutive elements (memcpy-like, init loops) | `ap_ld/st_u128/u256` | todo; pair macros need {i64,i64} (PLAN open) |
| 4 | `$dot ($vi8/vu8/vi16/...)` (12) | 8 multiply-adds + sum | sum of products over consecutive elements (dot, filter, conv, matvec, checksums with weights) | `ap_dot_<v>` | todo (D) |
| 5 | `$dot $accumulate` (8) | acc += 8 products | same, accumulating into a running sum | `ap_dot_acc_<v>` | todo (D) |
| 6 | `$vreduce +` (12) | sum of all lanes | sum of consecutive elements (histogram totals, row sums, mean) | `ap_vreduce_add_<v>` | todo (R) |
| 7 | `$vreduce $max / $min` (12+12) | max / min of all lanes | max / min / argmax search over consecutive elements (softmax max, clamp ranges) | `ap_vreduce_max/min_<v>` | todo (R); unsigned sign-ext question (PLAN item 6) |
| 8 | `$v + - *` (10) | lane-wise op on 8/4/2 lanes | elementwise loop `c[i] = a[i] op b[i]` on narrow types | `ap_vadd_<v>` ... | todo (V) |
| 9 | `$v ... $replicate` (incl.) | lane-wise op with one scalar for all lanes | `c[i] = a[i] op k` (bias add, scale, offset) | `ap_vadd_rep_<v>` ... | todo (V) |
| 10 | `$abs` (21) | per-lane / scalar absolute value | `x < 0 ? -x : x`, `abs()` over arrays (SAD, L1 distance) | `ap_abs_<v>` | todo (A); signed scalar wrong (PLAN item 2) -> vectors/unsigned |
| 11 | `$pack` (1: 64/32) | two 32-bit halves -> one word | building a word from two values (taps, packed keys, tuple compare, struct of 2 ints) | `ap_pack_64_32` | todo (P) |
| 12 | `$slice` (1) | extract a bit field / lane | `(x >> s) & mask`, picking byte k of a word, unpacking packed data | `ap_slice` | todo (S) |
| 13 | `$set` (1) | 16-bit field into a register | large constants, packed constant tables | `ap_set` | compiler does it; with $pack for constant words |
| 14 | `$cmov` (14 types x 6 cond) | select without a branch | `if (c) x = a; else x = b;`, clamp, min/max, border tests that only choose a value | `ap_cmov_<cc>_<t>` | todo (C); compare is vs 0 only (PLAN item 4) |
| 15 | `$cast` scalar (195) | width / sign / float conversion | casts in C; mostly the compiler's own | (C cast) | compiler; ours 34x more because byte-at-a-time -> fixed by rule W |
| 16 | `$cast` vector (80) | widen / narrow all lanes at once | `(int16_t)a[i]` over consecutive elements (widen before multiply, saturate/narrow outputs) | `ap_vcast_<d>_from_<s>` | todo (X); widening form needs pair fix |
| 17 | `$fsqrt` f32/f64 (2), float ALU (17) | float ops incl. f4/f8/f16 | float code (outside the C subset today) | `ap_fsqrt_<f>`, `ap_<op>_<f>` | owner decision (PLAN item 7) |
| 18 | `$fsqrt` / `/` ints (10) | divide | division by a runtime value | (C) | compiler |
| 19 | scalar ALU incl. `~| ~& ~^` (130) | nor / nand / xnor in one | `~(a | b)`, `~(a & b)`, `~(a ^ b)` | `ap_nor_<t>` ... | todo (N): small, but one instr instead of two |
| 20 | branch with typed compare / decrement (control) | loop control | counted loops | (compiler) | compiler (PLAN item 15) |

Rule letters (build order by measured use above): W word loads -> D dot (+ accumulate) -> P pack -> V lane ops
(+ replicate) -> R vreduce -> S slice -> C cmov -> A abs -> X vector casts -> N nor/nand/xnor. Each rule: detect
in hot failed loops only (REPORT1), one program by hand first, compile 2, keep only if faster, then 10/10/30.
They combine: one loop usually needs several at once (dm001 = W + P + D; histogram = W + S + R; SAD = W + A + R).

## Per-program pattern list (to fill from the hand code, one line per program)
| program | instructions the hand uses in the kernel | C pattern |
|---|---|---|
| dm001 | $ld word, $pack, $dot (60 x 5 kinds), $v | padded 3x3 conv: word windows x packed tap words |
