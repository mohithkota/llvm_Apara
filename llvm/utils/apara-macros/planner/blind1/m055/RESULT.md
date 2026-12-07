# m055_concat_channels -- blind test 1 (planner v1 frozen, plan locked before reading source)

Clean kernel = concat() only (setup, reference, check outside, untouched). Old kernel 4,202 ticks was 84 % setup/check.
All versions CORRECT (check2 vs original program, big-endian reference).

| version | pieces | in planner list? | kernel ticks |
|---|---|---|---|
| base | compile 1 (compiler already vectorised the copies) | - | 666 |
| W | B1 word copy, simple loops | no | 732 |
| W8 | B1 word copy, 8 loads then 8 stores, inner j loops | no | 856 |
| W8b | B1 word copy fully written out | no | 541 |
| WD | W8b + B13 $dot over channels (pack 4 channels per pixel) | yes (#6) | 622 |
| WV/WVT | 32-bit lanes via $vcast widen | - | COMPILER CRASH (SplitVectorResult llvm.apara.vcast.vi32.from.vi16) |
| WV16 | W8b + B12 lane $v vi16 (range-proved: inputs from %1001-500 / %701-350, |sum| <= 6650) serial | no | 542 |
| **WV16T** | W8b + B12 lanes + B3 tree | no | **524 (best)** |
| WV16TF | WV16T + B8 fused copy+Mix loop (3 groups/iter) | yes (#2/#8; cmov no-op here) | 537 (+2.5 %) |

Score (rule: a list candidate within 5 % of best): HIT, but by a tie -- fusion added nothing; the gain came from B1 + B12 + B3.
Caveats: planner signals came from the dirty kernel (B3/B8 triggered by check loops), so the hit is partly luck.

Findings for the compiler (not planner):
1. $vcast widening (vi32 from vi16, returns a register pair) crashes the back end -- bug to log.
2. Macro word loads/stores are scheduled ~1 store per bundle although 4 fit: memory order between the macro loads/stores
   is not relaxed (alias facts missing) -> every word version is store-serialised (IPB ~3.3).
