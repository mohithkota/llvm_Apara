# dm001 APARA-C experiment (2026-12-05): replace scalar C work with APARA instructions the way the hand code does

dm001 = LEARNING LAB (studied program). Nothing here is a converter rule until it wins on unstudied programs.
Correct = PASS + gcc golden values identical to the original (flow/check2.py). Kernel = flow/kernel2.py.

## Versions (kernel ticks; hand = 119 ticks, IPB 7.77, 925 instructions)
| version | what changed in the C | kernel ticks | IPB | correct | note |
|---|---|---|---|---|---|
| c1 original | plain C | 2,879 | 2.70 | yes | baseline |
| hand_conv | word loads + tap words + $dot acc, loops + border ifs kept | ~1,929 (from totals) | 1.65 | yes | branches 23 %, taps spilled |
| v2 | hand structure as loops (window helper, block-outer/row-inner) | ~35,000 (total 49,306) | 1.46 | yes | nothing unrolled: helper branches per call |
| v3 | v2 + full unroll | does not fit IMEM (6,904 words) | - | - | 891 loads: windows reloaded per pixel (macro loads not merged) |
| v4 | v3 + each row window loaded ONCE into locals | 241 | 6.52 | yes | APARA instruction mix = hand |
| v5 | v4 + first kernel row plain $dot | **195** | 6.54 | yes | 1.64x hand; rest = back end |

## Position map: APARA instruction <- C operation (hand vs v5)
| position | C operation replaced | hand | v5 | general? |
|---|---|---|---|---|
| once before loops | 9 kernel byte loads per pixel | taps K[kr][L], 12 regs (shifts) | same (31 shifts, 9 $ld u8) | GENERAL: loop-invariant weights packed into words once |
| per row + column block | 9 byte loads per pixel | $ld i64 27, $ld u32 52, $pack 13 | $ld u64 26, $ld u32 52, $pack 13 | GENERAL: windows from aligned loads, $pack for a window across words |
| per output pixel | 9 mul + 9 add + 9 casts | $dot 208 + $dot $accumulate 384 | same 592 | GENERAL: products of consecutive bytes summed |
| column borders | if (cc < 0 or cc >= W) | zero lanes | zero lanes | GENERAL: zero lanes = padding |
| row borders | if (rr < 0 or rr >= H) | missing $dot dropped | same (k0 / k1) | needs constant H or peeled first/last rows |
| loop order | - | block outer, rows inner | same | GENERAL: reuse order (each window loaded once) |
| store addresses | g_out[r*W+c] | 1 base, offsets -317..511 | 92 $set | BACK END (address base choice) |
| registers | - | 0 copies, 0 spills | 172 copies, 73 spill ld/st | BACK END (RA / scheduler) |

## What made the difference (each measured)
1. $dot + word loads alone (hand_conv): x1.49 only -- branches and spills remain.
2. The same instructions in hand structure but as loops (v2): 12x WORSE than plain C.
3. Full unroll alone (v3): too big -- every pixel reloads its windows (sealed macro loads are never merged).
4. Load-once reuse written in the C (v4): 241 ticks, the hand's instruction mix. The pieces only pay together.
5. First term plain $dot (v5): -46 ticks (no zero-accumulator copies).
Remaining 76 ticks = back end: store base choice, register copies, spills (same list as mcode_exp agent D).

## Ideas for converter rules (must be proven on UNSTUDIED programs)
- R-WIN: sliding window over consecutive narrow elements -> aligned word windows (+ $pack across words), taps pre-shifted.
- R-REUSE: a value loaded by several neighbouring iterations -> load once into a local (macro loads are never merged by LLVM).
- R-UNROLL: constant small trip counts around R-WIN -> full unroll (border tests become constant).
- R-DOT0: first product of a sum -> plain $dot, rest $accumulate.
Back-end items: imm10 base centring for store groups; copy / pair handling for $pack and tied $accumulate; pressure-aware schedule.
