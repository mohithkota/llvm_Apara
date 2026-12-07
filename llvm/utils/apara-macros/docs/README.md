# APARA next phase -- documentation index
One document per step, same layout (docs/STEP_TEMPLATE.md). Plan: ../PLAN_NEXT_PHASE.md. Owner rules: PLAN_NEXT_PHASE.md section 2.
Every number in a step document must name its source (file + command) so it can be re-made.

| step | document | status |
|---|---|---|
| P1a price list: timing facts per instruction x integer type | steps/P1a_price_list.md | DONE 2026-12-05 |
| P1b TTI prices: measured (P1b-1) | steps/P1b_tti_prices.md | P1b-1 DONE 2026-12-05; P1b-2 (correction) next |
| P1b-2 corrections: 2a cttz crash fix, 2b $vreduce + (-apara-vreduce), 2c price table (-apara-price-table); 2d deferred | steps/P1b2_corrections.md | DONE 2026-12-05 (2a-2c) |
| P1c check: 5 + 20 programs | steps/P1c_check.md | DONE 2026-12-05: vreduce neutral (fires nowhere); price table HARMFUL (h010 x2.40, dm009 x1.36) -> off |

## Held items (recorded, not acted on -- owner 2026-12-05)
| item | where found | status |
|---|---|---|
| isa_spec.json lists 4 $pack forms the assembler refuses (64/16, 64/8, 128/32, 256/64) | P1a | held |
| aligner prints "Error: Too many ..." but exits 0 (t1run.sh checks it; hand tools may not) | P1a | held |
| $vreduce max/min correctness (old study ISA_VECTOR_REFERENCE section 12) | P1b | held |
| unsigned $vreduce: simulator sign-extends, ISA says zero-extend (PLAN item 6) | P1b | held |
| cttz i32 / i64 back-end crash (ConstantPool) | P1b | FIXED P1b-2a (value-tested) |
