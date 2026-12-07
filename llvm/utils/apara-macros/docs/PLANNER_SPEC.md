# APARA planner -- specification ("washed", owner 2026-12-06)
Owner rule: the planner contains NO knowledge from any other processor. From outside planners (LLVM
LoopVectorizationPlanner / VPlan, TVM Ansor / MetaSchedule, Halide autoscheduler) we take ONLY THE METHOD:
generate candidates -> rank -> measure the top few -> learn. Wrong early results are acceptable; results based on
another CPU's pre-tuned values are not.

## Forbidden (the "wash")
- pretrained cost models (e.g. TVM's XGBoost / MLP models trained on x86 / ARM / GPU), tuning logs / databases
- cost tables, latencies, thresholds or heuristics tuned for other targets (e.g. LLVM's tiny-trip-count 16, the masked
  load penalty, BasicTTI prices, x86 / GPU schedule templates)
- "rules of thumb" from general CPU experience used as ranking knowledge (an agent / me must not rank by them either)

## Allowed knowledge (every item names its APARA source)
| knowledge | source |
|---|---|
| machine rules: latency 1, 8 slots, <= 4 loads / stores, 1 divide, 1 branch, 28 registers, IMEM 4,096 words | P1a measurement (docs/steps/P1a_price_list.md), assembler rules, APARAFacts.h |
| what each instruction does per integer type | isa/isa_spec.json, apara_c.h + gcc reference, big-endian reference |
| legality: aligned word loads, big-endian layout, no masked loads, no lane shift / divide, broken forms (128-bit widening, signed scalar $abs, scalar max/min), integer only | measured / documented 2026-12-05/06 |
| which block helps in which report situation | watcher data from APARA runs only (flow/blocks5, later runs) |
| final verdict | APARA simulator run (compile.sh, check2 vs big-endian reference) |

## Parts
1. GENERATOR: compile-1 report signals -> legal candidates: instruction families (INSTRUCTION_CATALOGUE.md, all) x
   integer types x restructurings (load once, copies, reciprocal, table, interleave, unroll).
2. RANKER: starts with ONLY the APARA machine model (count instructions / memory ops / divides / dependence chain of a
   candidate's loop body -> bundles) and nothing learned; then learns ONLY from APARA watcher data (block x situation
   -> measured effect). No prior from elsewhere.
3. JUDGE: measure the top 2-3 on the simulator; keep the fastest CORRECT (else the original); every measurement goes
   back into the watcher data.

## Note on the compiler underneath
LLVM passes below the planner still carry CPU defaults (being fixed one by one). The planner does not import them; their
effect is only seen through APARA measurements, which is acceptable.
