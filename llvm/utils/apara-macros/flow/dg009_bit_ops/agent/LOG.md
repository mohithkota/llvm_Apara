# LOG dg009_bit_ops (original kernel: 3,652 ticks, IPB 6.89, 25,166 instr)
Kernel ticks = kernel2.py. Generator scripts: gen*.py (gen12.py = final generator; best = v16 = `gen12.py out.c 8 01342 0 4,8,16`).
Key setup: 2 input words per 64-bit register (ap_pack_64_32 of two scalar u32 loads); the loop is hand-interleaved in the source (statement order step-major over P=8 pairs).

| ver | change / why | ticks | IPB | CORRECT |
|---|---|---|---|---|
| v1 | process 2 words per u64 (SWAR on 64 bit: pop 3 steps, rev 5 steps, clz smear+pop), dot_vu8 against 0x01..00/0x..01 masks to get per-word popcount from byte counts ($dot replaces multiply+shift) | 4,226 | 2.91 | first try used ap_ld_be64/ap_st_u64 on the int arrays: FAIL (oracle treats int arrays as little-endian host memory, hardware is big-endian -> the macros disagree on int/word arrays). Fixed with 2 scalar u32 loads + ap_pack_64_32 and 2 scalar u32 stores; then CORRECT |
| v2 | clang unroll_count(4) | 3,715 | 3.50 | yes |
| v3 | clz smear per word without masks (separate 32-bit-in-64 words, pack after) | 3,842 | 3.46 | yes (not better) |
| v4 | loop fission into 3 loops (pop / rev / clz), unroll 8 | 5,481 | 2.25 | yes. Learned: LLVM's scheduler does NOT interleave unrolled iterations of long dependent chains -> serial, IPB ~2 |
| v5 | HAND-INTERLEAVED source: 4 pairs per iteration, every step emitted for all pairs before the next step (gen.py) | 1,987 | 6.87 | yes. Big win: scheduler follows source order |
| vp2/vp8/vp16 | same with 2/8/16 pairs | 2,562 / 1,779 / ~2,280 | 5.08/7.48/- | yes (P=16 spills; kernel2 mis-attributes it, 2,280 from total-tick delta) |
| v6 | clz = popcount(~(v \| -v)) of the reversed word, -v lane-wise with ap_vsub_vu32(0,v) (no borrow between the two words): replaces 5-step smear (15 ops) with 2 ops + the pop | 1,331 | 7.53 | yes |
| v7 | total popcount: add the p vectors (byte lanes <= 8 each) then ONE ap_dot_acc_vu8 per iteration instead of 2 adds per pair | 1,267 | 7.57 | yes |
| v8 | rev steps 4/8/16: left part (v&m)<<s done by ONE lane-wise ap_vmul_rep_vu8/vu16/vu32 by 2^s (lane wrap = the mask) | 1,251 | 7.36 | yes |
| v9 | popcount stops after the 4-bit step (drops 3 ops/pair, twice): ap_dot_vu4 sums the 4-bit lanes directly; total via ap_dot_acc_vu4 per pair | 1,138 | 7.43 | yes (first attempt lost the pop/par stores in my generator: FAIL, fixed) |
| v10 | rev step1 from popcount's intermediates: t1=(X>>1)&m5, p=X-t1, rev1=(p<<1)-t1 (2 ops instead of 3) | 1,138 | 7.01 | yes (7,977 instr, fewer but same ticks: schedule-bound) |
| v11 | ~(a\|b) as ap_nor_u64 | 1,122 | 7.07 | yes |
| v12 | clz by float exponent: l = v & -v (lowest set bit, power of 2); ap_vcast_vf32_from_vu32(l)>>23 gives 127+ctz in each lane; ap_vsub_rep_vu32(...,127); zero input fixed with ap_cmov_eq_u32 (test word==0 -> 32). Replaces the 10-op pop-of-mask with ~6 ops and drops 4-bit constants | 1,090 | 7.04 | yes |
| v13 | drop the (uint32_t) casts around cmov tests | - | - | FAIL: hardware $cmov ($u32) compares more than the low 32 bits of a 64-bit register for the low word; cast needed (only hi word, tested as v>>32, is cast-free) |
| v14 | test words by the loaded scalars a/b instead | 1,555 | 6.03 | yes but much worse (keeps 16 values live -> spills) |
| v15 | cast only on the low-word cmov test | 1,090 | 6.97 | yes (-80 instr, same ticks) |
| v16 | BEST: same ops, statement order pop-A, rev, clz, pop-B-and-stores (order flag 01342) | **1,058** | 7.24 | yes |
| order variants | 01324: 1,058 (more instr), 01234: 1,090; tot grouped-adds variant 1,091-1,115 | | | yes |
| v17 | total popcount from g_pop bytes after the loop (ap_ld_be64 + ap_dot_acc_vu8, 8 chains): -170 instr | 1,087 | 6.89 | yes (worse: loop tail latency, memory-ordering) |
| vm_* | vmul only for some of rev steps 4/8/16 (others shift+and+shift) | 1,074 (4,8 or 8,16) / 1,106 (16 only) / 1,154 (none) | | yes. all three vmul is best |
| vq2/vq4/vq16 | pairs per iteration 2/4/16 with v10 code | ~1,500 / 1,250 / ~1,260 | | yes. P=8 best |
| tried, not available | ap_vmul_rep_vu4 (swap 2-bit groups in one op): compile error, vu4 has only dot | | | - |

Learned: (1) the front end schedules in source order, so independent work must be interleaved by hand in C; (2) 64-bit wide word tricks need the int arrays loaded as scalars + ap_pack_64_32 because the oracle and hardware disagree on the lane order of ap_ld_be64/ap_st_u64 for int arrays; wide byte-array stores cannot be used for the same reason; (3) lane-wise multiply by 2^s is a free masked shift-left; dot_vu4/vu8 doubles as per-lane-group reduce; float cast exponent = exact log2 for powers of two.
