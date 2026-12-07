# APARA-C macros branch (apara-c-macros-20261205, owner decision 2026-12-05)
Goal: a converter  plain C  ->  "APARA-C" (algorithm stays C loops; data in APARA types; operations as APARA macros that
map 1:1 to instructions) that works on ALL programs (no program bias), then today's compiler builds the APARA-C.

## Evidence (macros_exp/mcode_exp/dm001, 4 agents, all re-checked)
dm001 hand 119 ticks, compiler 12,540. mcode edits: 120 / 325 / 383. C with $dot macros + today's compiler: 333 (portable),
156 (word loads by pointer cast: byte-order dependent). Same chain everywhere: $dot on word windows -> restructure (no border
tests, no peeled copies, unroll) -> full bundles. No piece pays alone.

## Steps
1. Macro layer (clang/lib/Headers/apara.h): real types (vi8x8 = 8 int8 lanes in a word, vi16x4, ...), a LEGAL big-endian
   word load from byte arrays, __dot / __dot_acc -> $dot, __pack -> $pack (needs the -apara-pack lowering), __cmov ->
   $cmov, __slice. Each macro: one instruction, gcc semantics in golden stubs (oracle stays valid).
2. dm001 rewritten BY HAND in APARA-C (readable loops, not generated straight code) -> measure vs 119 / 333 / 156.
3. Converter (this folder, rewrite.py rules): C -> APARA-C rule by rule. First rule family: padded stencils (dm001,
   dm002, h037) -> word windows + $dot, block-outer, unroll. Existing verified rule: R1c (column dot -> packed $dot).
4. Every rule: trigger as a property of the code; census over all program sets; fresh 10/10/30 set; correctness checked
   against the ORIGINAL program's results (rwtable.py: return value), never only the t1 PASS label.
5. Scorecard (20 programs) + unseen sets after each rule; report unseen numbers first.

## Carried uncommitted (all opt-in, default off): -apara-pack lowering, -apara-pad-copy fix, -apara-unroll-analyze (U2).

## PLAN (2026-12-05, low token budget -- follow in order, one step per session if needed)
1. Build: ninja -j4 llc clang apara-c-convert (log ~/llvm_src/build_macros_20261205.log). Fix compile errors only.
2. EMITS: clang --target=apara -O2 -S -emit-llvm tests/emit_all.c | llc -march=apara -> python3 tests/check_emit.py -> N/698.
3. VALUE: t1 runner on tests/flat/val_*.c (each result array = one macro; FAIL names the macro). Fix to 698/698.
4. Converter rule A: apara-c-convert on the ~100 hand-written programs (HIL testdata + unseen_dm hand set); run
   original vs converted (rwtable.py: return value + ticks); record closeness to hand per program.
5. Speed rules into the tool (C++), each measured on the same set: B dot loops (port R1c), C byte windows ->
   ap_ld_be64 + ap_dot (dm001 shape), D wide copies u128/u256, E pack/slice. Keep only rules that pay.
6. Goal ladder: closeness to hand first, then IPB 7-8 on EVERY program (ML + general). 10/10/30 per rule.

## Converter = WHOLE ISA (owner 2026-12-05). Rule A written (arith/bitwise/shift, loads, int casts, simple select).
To add: floats + fsqrt + float casts, stores + post-inc loads, u128/u256 copies, BE word loads, $dot/$accumulate,
$v (+replicate), $vreduce, $abs, vector casts, $pack/$slice/$set, $cmov all conditions.
## C <-> APARA mismatches -- OWNER DECISIONS PENDING (suggestion in brackets)
1 scalar $max/$min crash [compare+$cmov]; 2 signed scalar $abs wrong, i64/u64 -> 0 [negate+$cmov; $abs vectors/unsigned
only]; 3 $cast ignores dest [source tag, done]; 4 cmov/branch test vs 0 only, test reg clobbered [sub then test];
5 u64 test treated signed [== != only]; 6 unsigned $vreduce: simulator sign-extends, ISA says zero-extend [OWNER: hw or
doc bug?]; 7 C subset forbids float but ISA has f4..f64 [OWNER: allow f32/f64 in C, or floats only via ap_*];
8 / on f4-f16 crash, no fsqrt below f32, no bitwise on floats [excluded]; 9 f4-f16 round half-up [accept];
10 no 4-bit memory access [packed-byte macros]; 11 big-endian, B37 refuses pointer-cast word loads [ap_ld_be64];
12 $pack 64 from 8 byte regs needs an 8-register class [add to compiler]; 13 float $dot ignores accumulator [add
separately]; 14 $v on 4-bit lanes wrong [8-bit lanes]; 15 branch-decrement / post-inc are control [compiler does them];
16 imm10 / $set 16-bit / aligned non-negative addresses [split constants, refuse misaligned].
17 f4 top exponent: simulator (McodeNumeric fp_convert) reads f4 0x6 / 0x7 as inf / NaN (IEEE-like); gcc reference
   reads E2M1 without inf/NaN (4.0 / 6.0). 25 val_cast failures, all this one cause [OWNER: hw or reference? ISA doc says
   "E2M1" only]. (Also check: reference header comment says f8 = E4M3, simulator converts f8 as E5M2.)

## STATE 2026-12-05 evening
- EMITS 674/674 (tests/emit_all.c, -DSKIP_PAIR). Fixed: ldpi clang crash (ClangBuiltin removed, CGBuiltin lowers it);
  policy allows __builtin_apara_*; u256 test args by pointer; macro ld/st [reg + reg] forms (XI_ldr_/XI_str_, {MN}).
- OPEN: 128-bit pair macros (widening vcast x27, ld/st_u128, pack_128_32) crash: v2i64 is ILLEGAL on purpose
  (223a3388d / b58524d64: legal v2i64 changed vectorizer plans). Plan: intrinsics return / take {i64, i64}, CGBuiltin
  repacks the C vector, ISelDAGToDAG selects Untyped + EXTRACT_SUBREG / REG_SEQUENCE. Do NOT make v2i64 legal.
- OPEN VALUE: val_alu / val_vec do not fit IMEM (split files); val_mem uses `aligned` (run T1_NOPOLICY=1).
- Converter: macro operands fixed (Lexer::makeFileCharRange; `rr * W` lost W), constant expressions left as C.
- Rule A result (h000): correct (golden same) but kernel 969 -> 4,810 ticks: opaque ap_* intrinsics block LLVM
  (vectorizer, $dot, LSR, SWP). Macro intrinsics also carry no memory operand info (no getTgtMemIntrinsic) ->
  conservative ordering. Full 20: baseline/runs_ruleA_20261205, score: baseline/score_ruleA.py.
- RULE A RESULT (baseline/CLOSENESS_ruleA_20261205.md): 20/20 correct (PASS + golden same). Original reproduces the
  scorecard (ML 11.22x hand, general 7.84x, IPB 2.11). Converted: ML 38.96x, general 17.01x, median IPB 2.32 / 1.50;
  19/20 slower (1.1x-7.9x), dg008 0.986. Cause: opaque intrinsics. OWNER DECISION: (a) clang lowers plain macros
  (int add/sub/mul/logic/shift/ld/st/cast where C meaning == instruction) to ordinary IR, only special ops ($dot, $pack,
  BE loads, $cmov, float types) stay intrinsics; or (b) the converter emits only special ops. Rule A as is = not kept.

## CONVERTER FLOW = TWO COMPILES (owner 2026-12-05, replaces "rule A on everything")
Converter stays OUTSIDE LLVM (C -> C). It does not predict the compiler: it reads what the compiler reported.
1. COMPILE 1 (plain C): normal t1run -> result.txt (baseline, always kept) + REPORT (report1.py):
   - hot C lines/loops: simulator trace (m.log.gz) + line map (lines.txt) -> ticks per source line
   - why each loop failed: clang remarks (-Rpass-missed / -Rpass-analysis loop-vectorize, slp-vectorizer)
   - what was used: $dot / $pack / word loads per loop (from m.mcode + line map)
2. SELECT: only loops that are HOT (together >= 90 % of kernel ticks) AND reported FAILED (not vectorized / no $dot).
   Nothing selected -> done after 1 compile.
3. CONVERT: a pattern rule rewrites only the selected loops (special macros: ap_ld_be64, ap_dot, ap_pack, padding /
   border reshaping). Everything else stays plain C (readable).
4. COMPILE 2: t1run on the converted C. Correct = PASS AND gcc golden values identical to compile 1 (score_ruleA.py).
5. KEEP the faster correct version (best-of). Slower -> try each changed loop alone (compile 3..), cap 1+1+N (<= 5).
   Every loss goes into LEARNING_LOG.md (why mispredicted).
Order: dm001 by hand first (compile 1 report -> hand-convert failed pixel loop -> compile 2); build the rule only if
it wins; then dm002 / h037 (same family); then 10/10/30. Timing (2026-12-05): one run 2 s / 6.5 s / 67 s (h000 /
dm001 / dg006), trace dominates; 20 programs x 2 runs = 7 min.
- 2026-12-05 late: INSTRUCTION_CATALOGUE.md = every APARA family -> C pattern -> rule (W D P V R S C A X N); owner:
  EVERY instruction, not only $dot. Use table: hand uses $dot 16/20, $pack 6, $slice 4, $vreduce 3, $v 9; ours 2/0/0/0/3.
- Flow built: report1.py (compile-1 report), flow/compile.sh, flow/check2.py (compile-2 verdict), flow/kernel2.py.
- dm001 hand conversion (W + P + D, readable loops): CORRECT (golden identical); whole program 17,217 -> 16,267 ticks;
  kernel ~2,879 -> ~1,929 (x1.49, from totals). MEASUREMENT BUG: macro code inlined from apara_c.h has line ap_xxx:0 in
  lines.txt (call site lost) -> kernel counters drop it (rule A kernel numbers were too LOW: h000 total 2,459 -> 12,257).
  Fix needed: -apara-line-map must record the inlined call site. Until then judge by whole-program ticks.
  Remaining in dm001 c2: branches 23 %, border tests + j==0/7 tests, tap arrays T spilled (27 spills), IPB 1.6.

## OWNER DECISION 2026-12-05 late: combinations are CHOSEN BY THE COMPILER, never fixed from studied programs
- Menu = building blocks from the ISA (isa_spec / apara_c.h meaning + legality) + general restructurings (load once,
  unroll, interchange, branch removal). Per hot loop: generate candidate combinations, compile + measure each,
  keep the fastest correct (search + measurement; Isaria / Diospyros / best-of style). No "pattern -> recipe" rules.
- Blind agent results (dg001, dg009) = TEST of the search (it must reach at least the agents' result) and a check
  of the menu (missing building blocks), NOT rules. dm001 / hand codes = yardsticks only.
- Order: 1 finish blind-agent experiment; 2 careful plan of the menu + search (owner review); 3 build; 4 test on
  dm001 without the hand-made version, then unseen programs.

## BLIND AGENT EXPERIMENT RESULTS (2026-12-05, verified: check2 CORRECT, after-kernel identical, totals agree)
| program | original kernel | blind agent best | hand | compiles | instructions combined |
|---|---|---|---|---|---|
| dg001 hist+clamp | 13,053 / IPB 1.51 | 1,556 / 6.10 (x8.4) | 998 / 6.60 | 22 | word load + $slice, reciprocal (exact all inputs, brute-force checked), LUT, 8 private sub-histograms, $cmov clamps + max tree |
| dg009 bit ops | 3,652 / 6.89 | 1,058 / 7.24 (x3.45) | ~1,093 | ~25 | $pack 2 words/reg, $dot vu4 popcount, lane $v * 2^s (reverse), $vcast vf32 exponent (ctz/clz), $nor, $cmov, hand-interleaved pairs |
COMPILE-1 INFORMATION (diag1.py) vs the agents' winning ideas: dg001 6/6 visible (S-NARROW, S-DIV, S-RMW + S-BOUND
serial x5.7, S-SMALLDOM, S-BRANCH, S-REDUCE). dg009: IR already names llvm.ctpop / llvm.bitreverse (S-IDIOM) -- the
back end expands them; agent rebuilt them as lane ops in v1-v12. Not visible yet: legality (lane byte order, overflow,
$cmov u32 compares 64 bits), code size / pressure (IMEM, spills), scheduler does not interleave unrolled iterations
(dg009 v4->v5 1,987: hand-interleaving the source was the big win = back-end item), dm001 multiply-sum + invariant packing.

## REPORT-ONLY TEST (2026-12-05, blind Sonnet agents, report + diagnosis only, max 2 compiles, unstudied programs)
| program | original | 1 compile from the report | predicted | hand |
|---|---|---|---|---|
| h052 softmax | 2,275 | 1,475 (x1.54) CORRECT | ~1,300 | 388 |
| dg003 crc16 | 3,138 | 2,983 (x1.05) CORRECT | ~1,900 (wrong) | 506 |
Verified by me: check2 CORRECT, after-kernel identical, totals agree; h052 reciprocal exact for all 207 e values x all
sums 65,554..655,360 (numpy brute force). Legality note: h052 word-loads past the end of g_x (same memory word; safe on
APARA, converter must prove). Conclusion: report gives DIRECTION (useful: S-DIV, S-BOUND serial, S-SMALLDOM, S-NARROW)
but not enough: 1 compile = x1.05-1.54 vs trial-and-error x3.5-8.4. "2 compiles is enough" NOT proven.

## NEXT PHASE (owner 2026-12-05): SMART REPORT + COST MODEL (plan carefully with owner before building)
A. Smart report (what is wrong + why): true serial chains (needs algorithm change), data alignment, work repeated
   across loops, register pressure, LLVM-recognised operations, no false alarms (dg003 S-BRANCH / S-REDUCE).
B. Cost model (how much, before compiling): instruction latencies (div, $dot, loads), table build cost, dependent-load
   chains, 8 slots / 4 memory ops, code size (4,096 words), spills, type-wrap casts.
C. Loop: compile 1 -> report -> menu options -> cost model ranks + legality -> compile 2 best -> measured vs predicted
   feeds the model.
D. Training / test data already measured: dm001 (6 versions), dg001 (22), dg009 (~25), h052 (1), dg003 (1) + hand
   codes; the cost model must first predict these, then fresh unseen programs.

## WHAT THE REST OF THE COMPILER DID (kernel-line remarks of every pass, 5 programs, 2026-12-05)
- loop-unroll: worked (full / x2-x12). LICM: worked. GVN: dg001 histogram reload "not eliminated" (alias).
- idiom recognition: WORKED (ctpop, bitreverse dg009; smax h052) -> APARA back end expands to scalar (no APARA lowering).
- LoopVectorize: REFUSED in 5/5: "cost model: not beneficial" (dm001, dg009, h052), "unsafe dependent memory"
  (dg001), "not identified as reduction" (dg001 argmax, dg003 crc), "cannot optimize for size" (dm001 L19).
- SLP: "possible but not beneficial": dm001 horizontal byte reduction priced 115-184 (= one $dot on APARA).
- APARA $dot matcher: needs vectors from the vectorizer -> 2/20 programs. Scheduler: no interleave of unrolled copies.
  RA / addressing: copies, spills, store-base $set.
- Missing everywhere: privatisation (histogram), runtime-divisor reciprocal, small-domain table, CRC combine.
=> COST MODEL work includes LLVM's APARA TTI (vectorizer / SLP prices), so existing passes act; plus APARA lowerings
   for recognised idioms (ctpop, bitreverse, smax/smin, ctlz/cttz) built from APARA instructions.
- HUB TEST (flow/hub_test/DECISIONS.md): me as hub, switches from the report only: only pad-copy pays (dm001 x2.03,
  correct); 4/5 programs unchanged. "Knowledge switched off" mostly FALSE here -> gaps are real: vector/$dot/reduction
  prices in TTI, privatisation, runtime reciprocal, tables, APARA lowering of ctpop/bitreverse/smax, scheduler interleave.

## OWNER RULES FOR THE COST MODEL (2026-12-05)
- Prices = single instruction x data type (ISA table + simulator measurement) + machine rules (8 slots, <= 4 memory ops
  per bundle, latencies, 28 registers, IMEM 4,096 words). NO combination prices from programs: the cost of any
  candidate combination is CALCULATED (sum + schedule under the machine rules) by the compiler.
- Every APARA family, not $dot: word / post-inc loads, $pack, $slice, $set, $v + - * ($replicate), $vreduce + max min,
  $dot / $accumulate, $abs, $cmov, vector $cast, nor / nand / xnor.
- INTEGER ONLY: i4 i8 i16 i32 i64, u4 u8 u16 u32 u64, vi4..vi32, vu4..vu32. Floats written off (no hardware now):
  f4..f64, vf*, $fsqrt, int<->float casts. NOTE: dg009 agent best (1,058) uses $vcast vf32 for clz -> NOT ALLOWED;
  needs an integer-only version.
- ISA is fixed (professor): "missing tools" = compiler transformations using existing instructions only.
