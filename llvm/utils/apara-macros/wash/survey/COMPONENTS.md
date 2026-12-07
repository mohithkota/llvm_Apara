# LLVM for APARA -- the components, their duties, and how they connect

Written during the wash survey (2026-12-07). Every decision value named here has a row in `LLVM_WASH_SURVEY.xlsx`
(sheet F_tuning, filter by file). Counts per component are in the table at the end (generated).

## 1. The whole path of one APARA program

```
 C source
   |  clang Driver (clang/lib/Driver)          picks the toolchain for --target=apara, builds the command line
   |  APARAPolicy plugin (clang/tools/apara-policy)  refuses C outside the APARA subset BEFORE anything is compiled
   v
 clang front end: Lexer -> Parser -> Sema -> AST            (language rules only: no CPU tuning here)
   v
 clang CodeGen (clang/lib/CodeGen)            AST -> LLVM IR. First code-shape decisions: how to initialise locals
   |                                          (memset + stores vs copy), aggregate copies, switch form, struct layout
   v
 LLVM IR  --->  MIDDLE END (opt pipeline, llvm/lib/Passes/PassBuilderPipelines.cpp; 74 passes run for APARA)
   |   function simplification: SROA, EarlyCSE, InstCombine, SimplifyCFG, JumpThreading, CVP, Reassociate ...
   |   inliner (CGSCC): InlineCost decides per call; after each inline the callee body is re-simplified
   |   loop pipeline: LoopRotate -> LICM -> SimpleLoopUnswitch -> IndVars -> LoopIdiom -> LoopDeletion -> full unroll
   |   late: GVN, MemCpyOpt, DSE, LoopVectorize, SLPVectorize, LoopUnroll (partial / runtime), final InstCombine / SimplifyCFG
   |   APARA passes inserted here: APARADecide, APARABranchIC1, APARAAlignGlobals, APARAVaStart
   v
 optimised IR ---> BACK END (llc pipeline, llvm/lib/CodeGen/TargetPassConfig.cpp + APARATargetMachine; 113 passes)
   |   IR-level CodeGen passes: CodeGenPrepare (address sinking, select->branch), ExpandMemCmp, ConstantHoisting,
   |                            MergeICmps, HardwareLoops, LSR (Loop Strength Reduce)
   |   instruction selection: SelectionDAGBuilder (IR -> DAG, switch lowering) -> DAGCombiner -> Legalize ->
   |                          APARA DAG->DAG selection (APARAISelDAGToDAG, .td patterns) -> list scheduler
   |   machine SSA passes: early if-conversion, early tail-dup, MachineLICM, MachineCSE, MachineSink, peephole,
   |                       MachinePipeliner (production flag -apara-swp)
   |   register allocation: PHI elimination, two-address, RegisterCoalescer, Greedy RA (SplitKit, InlineSpiller,
   |                        SpillPlacement, CalcSpillWeights), virtual-register rewriter
   |   post-RA: prologue/epilogue, block placement, tail duplication, post-RA scheduler, branch folding
   |   APARA back end: count-down loops, $u256 load/store merge, decrementing branch, non-negative compares,
   |                   packetizer (8-slot bundles), post-sched, image layout (APARAImage), .mcode printer
   v
 APARA image (.mcode + data.map)
```

## 2. The two ways a decision reaches the code

1. **Hard-coded in the generic pass** -- a `cl::opt` default or a plain number inside the pass (inline threshold 225,
   unroll threshold 150, PHI-folding 2 / 4, unswitch 50 ...). A target cannot change these today except by passing
   `-mllvm -x=...`. These are the main F list.
2. **Asked from the target** through a hook: TargetTransformInfo (TTI, middle end: costs, legal immediates, unroll
   preferences, register count), TargetLowering (TLI, back end: legal types / operations, memcpy limits, jump
   tables, "is this select cheaper than a branch"), TargetInstrInfo / TargetRegisterInfo / TargetSubtargetInfo /
   the scheduling model. When APARA does not override a hook, the generic DEFAULT answer is used -- those defaults
   are foreign too (sheet TTI_hooks: 258 TTI defaults, APARA overrides 58). Example: `getCallInstrCost` = 10 and
   `getPredictableBranchThreshold` = 99 % are not overridden.

So "remove every foreign value" = (a) replace the hard-coded values, and (b) answer every hook APARA does not yet
answer, so no generic default is left in force.

## 3. Components and their duties (pipeline order)

| component | duty | main decision points (F values) | asks the target |
|---|---|---|---|
| clang Driver | choose toolchain, default flags for -O2 | none for APARA beyond flags | -- |
| APARAPolicy | refuse C outside the subset | APARA's own | -- |
| clang CodeGen | AST -> IR | local init: memset+stores budget 6 (CGDecl), aggregate init memset > 16 bytes and < 1/4 non-zero (CGExprAgg), constant struct >= 8 trailing zero bytes (CGExprConstant) | TargetInfo (APARA.h), ABI |
| PassBuilderPipelines | which passes run, in which order, with which options | pre-inline thresholds 75 / 325, pass on/off switches (loop flatten, interchange, unroll-and-jam, NewGVN, ...) | -- |
| SROA | split stack aggregates into SSA values | bit-vector cap (C) | DataLayout |
| EarlyCSE | remove repeated expressions early | MemorySSA cap 500 (C) | -- |
| InstCombine | canonicalise / simplify instruction patterns | almost none: memcpy/memset <= 8 bytes -> one load/store (assumes 8-byte registers), sinking to single user | TTI (instCombineIntrinsic) |
| SimplifyCFG | merge / fold branches, if-convert to select, switch transforms | PHI folding 2, two-entry PHI 4 (if-conversion budget), branch-fold threshold 2, small-block 10, switch density 40 %, lookup tables >= 3/4 cases, speculate one expensive inst | TTI costs, isProfitableToHoist, shouldBuildLookupTables |
| JumpThreading | duplicate blocks to thread known conditions | threshold 6, implication 3, max PHIs 76, bonuses 6 / 8 / 3 | TTI |
| CorrelatedValuePropagation | use value ranges | signed -> unsigned compare switch | -- |
| Inliner + InlineCost | inline or not per call site | threshold 225 (O3 250, Os 50, Oz 5), hint 325, cold 45, instr cost 5, call penalty 25, loop penalty 25, last-call-to-static bonus 15000, single-BB bonus 50 %, vector bonus 150 %, switch cost formulas | TTI: inlining multiplier (APARA sets), call cost, inliner vector bonus |
| GlobalOpt / IPSCCP / FunctionSpecialization / ArgumentPromotion | whole-program cleanups | SRA globals <= 16 parts, heap->global < 2048 bytes, coldcc 2 %, specialisation: 3 clones, min size 300, growth 3x, savings 20 % / 40 %; arg promotion 2 elements | -- |
| LoopRotate | turn while loops into do-while | header size 16 | -- |
| LICM | hoist / sink loop-invariant code, promote memory to registers | promotion on, MSSA caps 100 / 250 (cap that changes code) | TTI isProfitableToHoist |
| SimpleLoopUnswitch | version a loop on an invariant branch | threshold 50, non-trivial off at O2, cost multiplier, inject invariant conditions | TTI costs |
| IndVarSimplify | canonical induction variables, exit tests | LFTR on, IV widening on (i32 -> i64), expansion budget 4 | TTI |
| LoopIdiomRecognize | loops -> memset / memcpy / popcount | idioms on, popcount body < 20, needs fast popcount | TTI getPopcntSupport (APARA hook) |
| LoopUnroll (full / partial / runtime) / LoopPeel | unroll | threshold 150 (300 at O3), partial 150, boost 400 %, runtime count 8, max upper bound 8, flat trip count 5, peel max 7, BEInsns 2 | TTI getUnrollingPreferences / getPeelingPreferences (APARA overrides much of it) |
| LoopVectorize | vectorise loops (VF) and interleave (UF) | min trip count 16, tiny-trip interleave 128, small-loop cost 20, runtime-check budgets 16 / 128, epilogue VF 16, predicated block 1/2, bypass weights 1:127 | TTI register width, costs, max interleave (APARA overrides most) |
| SLPVectorizer | pack independent scalars into vectors | min tree 3, look-ahead scores 4/3/2, max/min reg size 128 (fallback), reduction limits 4/4/128 | TTI (APARA overrides; APARA lane switches added) |
| GVN / MemCpyOpt / DSE | redundancy, memory ops | PRE on, load PRE on; stores -> memset >= 4 stores or >= 16 bytes; DSE caps (C) | -- |
| CodeGenPrepare | last IR shaping before ISel: sink addresses, split selects, etc. | caps (C); select->branch uses TLI | TLI isSelectSupported, isCheapToSpeculate..., addressing modes |
| LSR | choose induction variables / addressing | instruction count first, symbolic immediate 64, max chains 8 | TTI isLSRCostLess (APARA overrides), isLegalAddressingMode (APARA) |
| ExpandMemCmp / MergeICmps | memcmp expansion | max 8 loads (4 at Os) | TLI |
| SelectionDAG (Builder / Combiner / Legalize / Lowering) | IR -> target instructions | switch lowering: jump table vs bit tests (>= 6 compares, <= 3 dests), peel dominant case, cluster pivot balance | TLI: legal types/ops, getMinimumJumpTableEntries, isSelectSupported, isCheapToSpeculate*, shouldFoldConstantShift..., many defaults |
| Machine passes | machine-level cleanups | early if-conversion (crit limit = mispredict / 2), MachineLICM (25-successor cap), tail dup size 2, block placement probabilities (50 %, cold 20 %, exit bias), stack colouring >= 16 bytes | sched model, TII |
| Register allocation | registers & spills | spill weights (+25 distance, x3, x1.01, x0.5), small-class priority, split thresholds, spill hoist 90 % | TRI, register classes (28 + 28) |
| Schedulers | order instructions | pre-RA list scheduler (IPC < 2 without hazard rec.), MachineScheduler pressure margin 2, pipeliner (Hexagon-era heuristics) | APARA sched model, APARAPacketizer |
| APARA back end | APARA-specific: bundles, image, loops, merges | APARA's own (class A) -- checked in W2 step 8 | -- |

## 4. What is NOT tuning (so it stays)
Bit widths (i8/i16/i32/i64), operand indices, PHI sizes, IR encodings, DWARF / object formats, container growth
factors, hash constants, C language rules (float.h values, integer promotions), APARA ABI. These are class S.

## 5. Where the foreign-CPU code was
- Removed from the branch: 25 other back ends (llvm/lib/Target/*), ~1.57 M lines.
- Still present but marked X (removal in the change step, needs care because shared code calls it):
  TargetParser CPU tables (x86 / ARM / RISCV ...), clang per-CPU target info and ABI files, x86/ARM intrinsic
  headers, other-CPU intrinsic definitions, x86/ARM/GPU branches inside shared passes (sheet X_foreign_lines).
