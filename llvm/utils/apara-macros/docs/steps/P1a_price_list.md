# P1a  Price list, part a: timing facts of every integer APARA instruction x type (measured)
- Date: 2026-12-05. Branch: ~/llvm_src apara-c-macros-20261205 (uncommitted). No compiler involved: hand-made mcode on
  the simulator + assembler tools of the worktree (engine/.../engine_isp/assembler/bin).
- Goal: know, for every integer instruction x data type, (1) how many bundles until its result can be used (latency)
  and (2) how many fit in one bundle -- measured, not assumed.
- Why: plan Part 1 (PLAN_NEXT_PHASE.md). The fact table (APARAFacts.h, TUNING_INPUTS.md A1-A5) listed latency 1,
  4 memory ops and 1 divide per bundle with source "known: APARA.td" -- i.e. not measured (only A16, divide
  occupancy, was measured). The price list must stand on measured facts.

## Inputs and sources
- Instruction list: isa/isa_spec.json (= engine_isp/docs/APARA_ISA_VERIFIED.md section 10, 'Y' cells; 698 rows).
- Owner scope (2026-12-05): integer only. Skipped: every f / vf type, $fsqrt, int<->float casts. 432 rows remain.
- ISA text: engine_isp/isa/isa.txt l.97-142 (bundle execution, restrictions).
- Assembler bundle rules: engine_isp/assembler/src/McodeProgram.cpp, McodeProgram::alignFullBundleToLanes (l.190).

## Method (re-run: python3 price/bench_timing.py OUTDIR [--filter REGEX], ~10 s for all rows)
Per row, three programs (start + register setup + body + $halt), each aligned -> assembled -> simulated:
- BASE: no body (3 ticks).
- CHAIN: 32 bundles, each ONE instruction reading the previous result -> latency = (ticks - BASE) / 32.
  Loads chain through the address (pointer chase on zeroed memory); post-increment loads through the index.
- WIDTH: 16 bundles of K independent copies, K = 8, 4, 2, 1 (largest accepted) -> ticks per bundle; for memory
  also K = 5. An "Error:" line from the aligner / assembler counts as a refusal (see finding 2).
Output: price/runs/timing_20261205/timing.tsv (432 rows) + progs/ (every program, aligned file, log).

## Results (timing.tsv)
| family | rows | latency (bundles) | max per bundle |
|---|---|---|---|
| scalar ALU + - * & \| ^ nor nand xnor << >> (incl. imm forms) | 120 | 1 | 8 |
| divide / (i4..i64, u4..u64) | 10 | 1 | 1 |
| $v + - * ($replicate), $vreduce + max min, $dot / $accumulate, $abs | 90 | 1 | 8 |
| $cast scalar and vector (integer) | 120 | 1 | 8 |
| $cmov (6 conditions x types) | 54 | 1 | 8 |
| $set, $slice, $pack 64/32, $pack 128/64 | 4 | 1 | 8 |
| $ld (incl. post-increment) / $st, all widths incl. u128 / u256 | 30 | 1 | 4 |
| $pack 64/16, 64/8, 128/32, 256/64 | 4 | refused by the assembler: "Pack: number of input regs > 2" | - |
(1.03 in the tsv = one extra tick over the whole 32-bundle chain, not a longer latency.)

## Findings
1. Every integer instruction's result is usable in the next bundle (latency 1), every family, every type. A
   scheduler / cost model needs no per-instruction latency table: the timing rules are 8 slots, <= 4 loads/stores,
   <= 1 divide, <= 1 control transfer per bundle, no two writes of one register in a bundle (isa.txt).
2. The 4-memory and 1-divide limits are ASSEMBLER rules (alignFullBundleToLanes: loads/stores go to slots 4-7,
   divide/sqrt to slot 1, control transfer to slot 0). isa.txt does not mention them. The aligner prints
   "Error: Too many ..." but exits 0, and the simulator then runs the illegal bundle at full speed. TRAP: a tool that
   only checks exit codes or simulator ticks accepts illegal code. Any "Error:" from mcode_align must fail a build.
3. The limits only apply to FULL bundles (the check runs when a bundle has 8 instructions; smaller bundles are
   padded to the next legal size). Our compiler respects 4 / 1 everywhere (APARA.td, bundler) -- correct.
4. isa_spec.json lists 4 $pack forms as usable that the assembler refuses (> 2 input registers). Usable $pack:
   64/32 (two 32-bit halves) and 128/64. (Known before for 64/16; now confirmed for all four.)
5. APARA.td's scheduling model (APARAModel / APARAModelSM: IssueWidth 8, latency 1, MEM 4, DIV 1, CTI 1) MATCHES the
   measurements. So the timing part of the price list was already right. The wrong prices that make the vectorizer /
   SLP refuse (e.g. a byte reduction priced 115-184) are NOT timing: they are LLVM's count of how many instructions
   an operation becomes on APARA. That is P1b.

## Checks
- Every row ran on the simulator; refusals recorded with the tool's own message. No compiler code changed.

## Decisions + owner rules
- Integer only (floats skipped). ISA untouched (measurement only). No program used: facts come from the ISA list.

## Open questions / not covered
- Hardware vs simulator: the simulator does not enforce the 4 / 1 limits; the assembler does. Treated as hardware
  rules (assembler = the hardware's encoding). Owner may confirm with the hardware team.
- Not measured here: what the COMPILER emits per operation x type (instruction counts) -> P1b.

## Files
- price/bench_timing.py (generator + runner), price/runs/timing_20261205/timing.tsv, progs/, timing_20261205.log
- archive: ~/llvm_src/archive_apara/bench_timing.py.v1 (first version: missed "Error:" with exit 0)
