# APARA next phase -- plan for owner review (2026-12-05)
Branch: ~/llvm_src apara-c-macros-20261205 (all work uncommitted). Nothing below is built yet.

## 1. In simple words
APARA's special instructions bring programs close to hand code when they are used in the right MIX (shown on dm001,
dg001, dg009). The compiler cannot do this today: its APARA price list is wrong, it lacks tools that build operations
from existing APARA instructions, and its last stages (scheduling, registers, addresses) lose more. Switching on old
switches does not fix it (tested). We will build the price list, the missing tools and better end stages, so the
COMPILER chooses the instruction mix per program in about 2 compiles -- not us, not fixed rules, not 20 tries.

## 2. Rules agreed with the owner (must hold for every step)
1. The compiler decides combinations per program. No combination or recipe is fixed from studied programs
   (that is program bias). Studied programs and agent results are TESTS, never rules.
2. Prices = single instruction x integer data type (from the ISA table + simulator measurement) + machine rules
   (8 slots, <= 4 memory ops per bundle, latencies, 28 registers, IMEM 4,096 words). The cost of any combination is
   CALCULATED by the compiler.
3. Every APARA family counts, not one favourite: word / post-increment loads, $pack, $slice, $set, $v + - * with
   $replicate, $vreduce + max min, $dot / $accumulate, $abs, $cmov, vector $cast, nor / nand / xnor.
4. Integer only: i4 i8 i16 i32 i64, u4 u8 u16 u32 u64, vi4..vi32, vu4..vu32. Floats written off (no hardware).
5. The ISA is fixed (professor). "Missing tools" = compiler work with existing instructions only.
6. Compile 1 = the user's plain C (reference results + diagnosis). Compile 2 = the improved version. Target 2
   compiles, at most 3-4 when the cost model cannot separate two close options.
7. Every change: correct (golden values identical), never slower when it fires, measured on unseen programs,
   10/10/30 sets, 855 gate; the default flips only after that (existing project rules).

## 3. Evidence from 2026-12-05 (all verified by check2: correct, golden identical)
| test | result | lesson |
|---|---|---|
| rule A: every C op -> macro (20 programs) | 3.5x / 2.2x SLOWER | plain ops as macros only block LLVM |
| dm001 by hand, hand-code structure | 2,879 -> 195 ticks (hand 119) | mix + structure pays; remaining gap = end stages |
| blind agent dg001 (22 compiles) | 13,053 -> 1,556 (hand 998) | word load + $slice + $cmov + table + copies; no $dot |
| blind agent dg009 (~25 compiles) | 3,652 -> 1,058 (hand ~1,093) | $pack + $dot vu4 + lane $v + $nor + $cmov (its vf32 cast is NOT allowed: floats out) |
| report-only agents (1 compile) | h052 x1.54, dg003 x1.05 | report gives direction, not amounts -> cost model needed |
| compile-1 diagnosis vs agents | dg001 6/6 ideas visible; dg009: LLVM named ctpop / bitreverse | the information exists; we discard it |
| all passes' remarks | vectorizer / SLP refuse in 5/5 ("not beneficial", byte reduction priced 115-184) | wrong APARA prices block the existing passes |
| hub test: switches from the report | only pad-copy helps (dm001 x2.03) | old switches are narrow; gaps are real |
| 3 untested switches (unroll-and-jam, loop interchange, list-burr) | no change / +-2 % | interleaving and loop shape are real gaps too |

## 4. The work, in order (each step measured on dm001, dg001, dg009, h052, dg003 + correctness)
### Part 1 -- price list (one source of truth)
1a. Fill APARA's existing scheduling model (APARA.td: APARAModel, IssueWidth 8) with latency + resources for every
    instruction family x integer type; measure unknown latencies on the simulator.
1b. Derive LLVM's TTI prices (vectorizer, SLP, unroller) from that model: lane ops, reductions, $pack / $slice,
    word loads, casts, $cmov vs branch.
1c. Check: do the vectorizer / SLP stop refusing ("not beneficial") on the 5 programs? Ticks? Correct?
    Reuse: llvm-mca's idea (predict ticks from the model), Hexagon TTI (closest VLIW target) as a reference.
### Part 2 -- missing tools (existing instructions only, applied only when the price list says they pay)
2a. APARA lowering of operations LLVM already recognises: ctpop, bitreverse, ctlz / cttz, smax / smin / umax / umin,
    abs -- built from lane ops / $cmov / $vreduce (integer only).
2b. Exact reciprocal for a divisor that is fixed inside a loop (libdivide's proven rules; exact for every input).
2c. Table for a computation that depends only on a small integer input (domain < iterations; build cost priced).
2d. Independent copies for read-modify-write chains (histograms), merged after the loop (overflow proven).
2e. Load-once reuse of values that neighbouring iterations read again (macro / window reuse).
### Part 3 -- end stages
3a. Scheduler: interleave independent unrolled work (dg009: hand-interleaving 3,700 -> 1,987).
3b. Registers: why 172 copies remain (tied $accumulate, $pack pairs) -- coalescer / two-address.
3c. Addresses: one base in the middle of the +-511 offset range for store groups (92 extra $set on dm001) --
    LoopStrengthReduce / addressing hooks.
### Part 4 -- smart report + decision
4a. Report says WHAT and WHY: true serial chains, alignment, repeated work across loops, register pressure,
    recognised operations; no false alarms (dg003 branch / reduction).
4b. Each switch / tool states the exact situation it handles (the registry is too vague for a hub).
4c. Decision: report -> candidate tools -> price list ranks them + legality -> compile 2 -> measured vs predicted
    feeds the price list.
### Part 5 -- proof
5a. Unseen programs (not studied by anyone) vs hand code where it exists; 10/10/30 per tool; 855 gate.
5b. Scorecard of the 20 + week target (ML <= 6x hand, general <= 6x, IPB >= 2.85).

## 5. Open owner decisions
- f4 meaning (simulator inf/NaN vs E2M1) -- moot while floats are out of scope.
- pad-copy (only switch that paid): run its 10/10/30 now, or after Part 1?
- R1c rewriter (passed 10/10/30, m006 +3 %): keep opt-in or flip?
- 128-bit pair macros (v2i64 stays illegal): needed only if a tool uses u128 moves.
