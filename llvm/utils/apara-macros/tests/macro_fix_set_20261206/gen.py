#!/usr/bin/env python3
"""gen.py: targeted verification set for the 2026-12-06 macro fixes (-apara-vcast-widen-fix, -apara-macro-memops).
F* = should fire (vcast / memops), N* = must not fire (image identical on/off), B* = blind random mixes (seed fixed).
Every program: deterministic init in main, results in globals, returns 0; correctness = simulator equals the
big-endian gcc reference (t1run oracle)."""
import os, random
D = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'progs')
HDR = '#include <stdint.h>\n#include <apara_c.h>\ntypedef unsigned long long U;\n'
def put(name, body):
    open(os.path.join(D, name + '.c'), 'w').write(HDR + body)
# ---------- F-vc: widening vcast, all 8 integer mappings + loops ----------
maps = [('vi16', 'vi8'), ('vu16', 'vi8'), ('vi16', 'vu8'), ('vu16', 'vu8'),
        ('vi32', 'vi16'), ('vu32', 'vi16'), ('vi32', 'vu16'), ('vu32', 'vu16')]
for k, (d, s) in enumerate(maps):
    put(f'Fvc{k:02d}_{d}_from_{s}', f'''
int64_t g_in[6]; int64_t g_lo[6], g_hi[6];
int main(void) {{
    for (int i = 0; i < 6; i++) g_in[i] = (int64_t)(0x8001FF7F00807FFFULL * (U)(i + 1) ^ (U)(0x0123456789ABCDEFULL >> i));
    for (int i = 0; i < 6; i++) {{ ap_u128 r = ap_vcast_{d}_from_{s}((ap_word)g_in[i]); g_lo[i] = r[0]; g_hi[i] = r[1]; }}
    return 0;
}}
''')
for k, (d, s) in enumerate([('vi32', 'vi16'), ('vi16', 'vi8'), ('vi32', 'vu16'), ('vu16', 'vu8')]):
    lane = 'vi32' if d.endswith('32') else 'vi16'
    put(f'Fvc{8 + k:02d}_loop_{d}_from_{s}', f'''
int16_t A[64]; int64_t acc0, acc1; int64_t g_out[2];
int main(void) {{
    for (int i = 0; i < 64; i++) A[i] = (int16_t)((i * 2731 + 17) % 65536 - 32768);
    ap_word s0 = 0, s1 = 0;
    for (int w = 0; w < 16; w++) {{
        ap_u128 r = ap_vcast_{d}_from_{s}(ap_ld_be64(&A[4 * w]));
        s0 = ap_vadd_{lane}(s0, r[0]); s1 = ap_vsub_{lane}(s1, r[1]);
    }}
    g_out[0] = s0; g_out[1] = s1;
    return 0;
}}
''')
# ---------- F-mm: memory macros, incl. cases that MUST stay ordered ----------
mm = {
 'Fmm00_copy_distinct': '''
uint16_t S[256], Dd[256]; int64_t g_x;
int main(void) { for (int i = 0; i < 256; i++) S[i] = (uint16_t)(i * 40503u);
  for (int k = 0; k < 64; k += 4) { ap_word a = ap_ld_be64(&S[4*k]), b = ap_ld_be64(&S[4*k+4]), c = ap_ld_be64(&S[4*k+8]), d = ap_ld_be64(&S[4*k+12]);
    ap_st_u64(&Dd[4*k], a); ap_st_u64(&Dd[4*k+4], b); ap_st_u64(&Dd[4*k+8], c); ap_st_u64(&Dd[4*k+12], d); }
  U s = 0; for (int i = 0; i < 256; i++) s = s * 31 + Dd[i]; g_x = (int64_t)s; return 0; }
''',
 'Fmm01_store_then_load_same': '''
uint32_t A[64]; int64_t g_x;
int main(void) { for (int i = 0; i < 64; i++) A[i] = (uint32_t)(i * 2654435761u);
  U s = 0; for (int k = 0; k < 32; k++) { ap_st_u64(&A[2*k], (ap_word)(0x1111111100000000ULL * (U)k + (U)k)); s += (U)ap_ld_be64(&A[2*k]); s ^= (U)ap_ld_be64(&A[(2*k + 2) & 63]); }
  g_x = (int64_t)s; return 0; }
''',
 'Fmm02_shift_overlap_fwd': '''
uint16_t A[132]; int64_t g_x;
int main(void) { for (int i = 0; i < 132; i++) A[i] = (uint16_t)(i * 977u + 3);
  for (int k = 0; k < 32; k++) ap_st_u64(&A[4*k], ap_ld_be64(&A[4*k + 4]));     /* move left by one word, in order */
  U s = 0; for (int i = 0; i < 132; i++) s = s * 131 + A[i]; g_x = (int64_t)s; return 0; }
''',
 'Fmm03_shift_overlap_bwd': '''
uint16_t A[132]; int64_t g_x;
int main(void) { for (int i = 0; i < 132; i++) A[i] = (uint16_t)(i * 977u + 3);
  for (int k = 31; k >= 0; k--) ap_st_u64(&A[4*k + 4], ap_ld_be64(&A[4*k]));    /* move right by one word, in order */
  U s = 0; for (int i = 0; i < 132; i++) s = s * 131 + A[i]; g_x = (int64_t)s; return 0; }
''',
 'Fmm04_halfstore_then_word': '''
uint16_t A[64]; int64_t g_x;
int main(void) { for (int i = 0; i < 64; i++) A[i] = (uint16_t)i;
  U s = 0; for (int k = 0; k < 16; k++) { ap_st_u16(&A[4*k + (k & 3)], (ap_word)(0xBEEF + k)); s = s * 7 + (U)ap_ld_be64(&A[4*k]); }
  g_x = (int64_t)s; return 0; }
''',
 'Fmm05_bytestore_then_word': '''
uint8_t A[128]; int64_t g_x;
int main(void) { for (int i = 0; i < 128; i++) A[i] = (uint8_t)(i * 13);
  U s = 0; for (int k = 0; k < 16; k++) { ap_st_u8(&A[8*k + (k & 7)], (ap_word)(0xA5 ^ k)); s = s * 3 + (U)ap_ld_be64(&A[8*k]); s += A[8*k + 7]; }
  g_x = (int64_t)s; return 0; }
''',
 'Fmm06_cstore_then_macro_load': '''
uint16_t A[64]; int64_t g_x;
int main(void) { for (int i = 0; i < 64; i++) A[i] = (uint16_t)(i * 5);
  U s = 0; for (int k = 0; k < 16; k++) { A[4*k + 2] = (uint16_t)(k * 1000 + 7); s = s * 5 + (U)ap_ld_be64(&A[4*k]); }
  g_x = (int64_t)s; return 0; }
''',
 'Fmm07_macro_store_then_cload': '''
uint16_t A[64]; int64_t g_x;
int main(void) { for (int i = 0; i < 64; i++) A[i] = (uint16_t)(i * 5);
  U s = 0; for (int k = 0; k < 16; k++) { ap_st_u64(&A[4*k], (ap_word)(0x0102030405060708ULL * (U)(k + 1))); s = s * 5 + A[4*k + 1] + A[4*k + 3]; }
  g_x = (int64_t)s; return 0; }
''',
 'Fmm08_maybe_alias_params': '''
uint16_t A[128]; int64_t g_x, g_y;
U mv(uint16_t *d, const uint16_t *s, int n) { U t = 0;
  for (int k = 0; k < n; k++) { ap_st_u64(d + 4*k, ap_ld_be64(s + 4*k)); t += (U)ap_ld_be64(d + 4*k); } return t; }
int main(void) { for (int i = 0; i < 128; i++) A[i] = (uint16_t)(i * 321u);
  g_x = (int64_t)mv(A, A + 4, 16); g_y = (int64_t)mv(A + 64, A + 60, 8);
  U s = 0; for (int i = 0; i < 128; i++) s = s * 31 + A[i]; g_x ^= (int64_t)s; return 0; }
''',
 'Fmm09_rmw_words': '''
uint32_t A[64]; int64_t g_x;
int main(void) { for (int i = 0; i < 64; i++) A[i] = (uint32_t)(i * 7919u);
  for (int r = 0; r < 3; r++) for (int k = 0; k < 32; k++) ap_st_u64(&A[2*k], (ap_word)((U)ap_ld_be64(&A[2*k]) * 3 + (U)ap_ld_be64(&A[(2*k + 2) & 63])));
  U s = 0; for (int i = 0; i < 64; i++) s = s * 31 + A[i]; g_x = (int64_t)s; return 0; }
''',
 'Fmm10_two_arrays_interleaved': '''
uint16_t A[128], B[128]; int64_t g_x;
int main(void) { for (int i = 0; i < 128; i++) { A[i] = (uint16_t)i; B[i] = (uint16_t)(1000 - i); }
  for (int k = 0; k < 32; k++) { ap_word a = ap_ld_be64(&A[4*k]), b = ap_ld_be64(&B[4*k]); ap_st_u64(&A[4*k], b); ap_st_u64(&B[4*k], a); }
  U s = 0; for (int i = 0; i < 128; i++) s = s * 31 + A[i] * 3 + B[i]; g_x = (int64_t)s; return 0; }
''',
 'Fmm11_u128_copy': '''
uint32_t A[64], B[64]; int64_t g_x;
int main(void) { for (int i = 0; i < 64; i++) A[i] = (uint32_t)(i * 2246822519u);
  for (int k = 0; k < 16; k++) ap_st_u128(&B[4*k], ap_ld_u128(&A[4*k]));
  for (int k = 0; k < 15; k++) ap_st_u128(&A[4*k + 4], ap_ld_u128(&A[4*k]));
  U s = 0; for (int i = 0; i < 64; i++) s = s * 31 + A[i] + B[i]; g_x = (int64_t)s; return 0; }
''',
 'Fmm12_same_word_two_stores': '''
uint64_t A[16]; int64_t g_x;
int main(void) { for (int i = 0; i < 16; i++) A[i] = (uint64_t)i;
  U s = 0; for (int k = 0; k < 16; k++) { ap_st_u64(&A[k], (ap_word)(k * 3)); ap_st_u32(&A[k], (ap_word)(0xCAFE0000u + k)); s = s * 11 + (U)ap_ld_be64(&A[k]); }
  g_x = (int64_t)s; return 0; }
''',
 'Fmm13_vcast_and_memops': '''
int16_t A[64]; int32_t Out[64]; int64_t g_x;
int main(void) { for (int i = 0; i < 64; i++) A[i] = (int16_t)((i * 1237) % 4001 - 2000);
  for (int w = 0; w < 16; w++) { ap_u128 r = ap_vcast_vi32_from_vi16(ap_ld_be64(&A[4*w])); ap_st_u64(&Out[4*w], r[0]); ap_st_u64(&Out[4*w + 2], r[1]); }
  U s = 0; for (int i = 0; i < 64; i++) s = s * 31 + (uint32_t)Out[i]; g_x = (int64_t)s; return 0; }
''',
}
for n, b in mm.items(): put(n, b)
# ---------- N: must not fire (plain C, ldpi) ----------
plain = {
 'N00_plain_copy': 'uint16_t S[256], Dd[256]; int64_t g_x;\nint main(void) { for (int i = 0; i < 256; i++) S[i] = (uint16_t)(i * 40503u); for (int i = 0; i < 256; i++) Dd[i] = S[i]; U s = 0; for (int i = 0; i < 256; i++) s = s * 31 + Dd[i]; g_x = (int64_t)s; return 0; }\n',
 'N01_plain_sext': 'int16_t A[64]; int32_t B[64]; int64_t g_x;\nint main(void) { for (int i = 0; i < 64; i++) A[i] = (int16_t)(i * 1237 - 30000); for (int i = 0; i < 64; i++) B[i] = A[i] * 3; U s = 0; for (int i = 0; i < 64; i++) s = s * 31 + (uint32_t)B[i]; g_x = (int64_t)s; return 0; }\n',
 'N02_plain_dot': 'int8_t A[64], B[64]; int32_t g_x;\nint main(void) { for (int i = 0; i < 64; i++) { A[i] = (int8_t)(i * 7 - 100); B[i] = (int8_t)(50 - i); } int32_t s = 0; for (int i = 0; i < 64; i++) s += A[i] * B[i]; g_x = s; return 0; }\n',
 'N03_plain_shift_overlap': 'uint16_t A[132]; int64_t g_x;\nint main(void) { for (int i = 0; i < 132; i++) A[i] = (uint16_t)(i * 977u + 3); for (int i = 0; i < 128; i++) A[i] = A[i + 4]; U s = 0; for (int i = 0; i < 132; i++) s = s * 131 + A[i]; g_x = (int64_t)s; return 0; }\n',
 'N04_plain_hist': 'uint8_t A[200]; int32_t H[16]; int64_t g_x;\nint main(void) { for (int i = 0; i < 200; i++) A[i] = (uint8_t)(i * 37 + 11); for (int i = 0; i < 200; i++) H[A[i] & 15]++; U s = 0; for (int i = 0; i < 16; i++) s = s * 31 + (uint32_t)H[i]; g_x = (int64_t)s; return 0; }\n',
 'N05_plain_vcast_free_lanes': 'int64_t g_in[4], g_out[4];\nint main(void) { for (int i = 0; i < 4; i++) g_in[i] = (int64_t)(0x0001000200030004ULL * (U)(i + 1)); for (int i = 0; i < 4; i++) g_out[i] = ap_vadd_vi16((ap_word)g_in[i], (ap_word)g_in[(i + 1) & 3]); return 0; }\n',
 'N06_plain_matmul': 'int16_t A[8][8], B[8][8]; int32_t C[8][8]; int64_t g_x;\nint main(void) { for (int i = 0; i < 8; i++) for (int j = 0; j < 8; j++) { A[i][j] = (int16_t)(i * 3 - j); B[i][j] = (int16_t)(j * 5 - i); } for (int i = 0; i < 8; i++) for (int j = 0; j < 8; j++) { int32_t s = 0; for (int k = 0; k < 8; k++) s += A[i][k] * B[k][j]; C[i][j] = s; } U t = 0; for (int i = 0; i < 8; i++) for (int j = 0; j < 8; j++) t = t * 31 + (uint32_t)C[i][j]; g_x = (int64_t)t; return 0; }\n',
 'N07_plain_struct': 'struct P { int16_t x, y; int32_t w; }; struct P Q[32]; int64_t g_x;\nint main(void) { for (int i = 0; i < 32; i++) { Q[i].x = (int16_t)i; Q[i].y = (int16_t)(-i); Q[i].w = i * i; } U s = 0; for (int i = 0; i < 32; i++) s = s * 31 + (uint32_t)(Q[i].x * Q[i].y + Q[i].w); g_x = (int64_t)s; return 0; }\n',
}
for n, b in plain.items(): put(n, b)
put('N08_ldpi_walk', '''
int16_t A[64]; int64_t g_x;
int main(void) { for (int i = 0; i < 64; i++) A[i] = (int16_t)(i * 99 - 3000);
  long long ix = 0; U s = 0; for (int k = 0; k < 64; k++) s = s * 7 + (U)ap_ldpi_i16(A, &ix, 1); g_x = (int64_t)s; return 0; }
''')
put('N09_ldpi_stride', '''
int32_t A[64]; int64_t g_x;
int main(void) { for (int i = 0; i < 64; i++) A[i] = i * 7919;
  long long ix = 0; U s = 0; for (int k = 0; k < 32; k++) s = s * 13 + (U)ap_ldpi_i32(A, &ix, 2); g_x = (int64_t)s; return 0; }
''')
# ---------- B: blind random mixes (seed fixed, written before any run) ----------
R = random.Random(20261206)
for b in range(18):
    n16 = 4 * R.randint(8, 24); shift = 4 * R.randint(0, 2); rounds = R.randint(1, 3)
    use_vc = R.random() < 0.5; use_cst = R.random() < 0.5; use_byte = R.random() < 0.4; back = R.random() < 0.5
    d, s = R.choice(maps[4:])
    L = [f'int16_t A[{n16 + 16}]; int16_t B[{n16 + 16}]; int32_t W[{2 * n16 + 32}]; int64_t g_x, g_y;',
         'int main(void) {',
         f'  for (int i = 0; i < {n16 + 16}; i++) {{ A[i] = (int16_t)((i * {R.randint(3, 9999)} + {R.randint(0, 99)}) % 65536 - 32768); B[i] = (int16_t)(i * {R.randint(3, 99)}); }}',
         f'  for (int i = 0; i < {2 * n16 + 32}; i++) W[i] = 0;',
         f'  for (int r = 0; r < {rounds}; r++) {{']
    rng = f'for (int k = {n16 // 4 - 1}; k >= 0; k--)' if back else f'for (int k = 0; k < {n16 // 4}; k++)'
    L.append(f'    {rng} {{')
    L.append(f'      ap_word a = ap_ld_be64(&A[4*k + {shift}]); ap_word b = ap_ld_be64(&B[4*k]);')
    if use_cst: L.append(f'      A[4*k + {R.randint(0, 3)}] = (int16_t)(k * {R.randint(1, 50)});')
    L.append(f'      ap_st_u64(&B[4*k], ap_vadd_vi16(a, b));')
    if use_byte: L.append(f'      ap_st_u8(&W[{R.randint(0, 7)}], (ap_word)(k + r));')
    if use_vc:
        L.append(f'      ap_u128 c = ap_vcast_{d}_from_{s}(ap_ld_be64(&B[4*k]));')
        L.append(f'      ap_st_u64(&W[4*k], c[0]); ap_st_u64(&W[4*k + 2], c[1]);')
    L.append(f'      ap_st_u64(&A[4*k + {shift}], ap_vsub_vi16(ap_ld_be64(&A[4*k + {shift}]), ap_ld_be64(&B[4*k])));')
    L.append('    }')
    L.append('  }')
    L.append(f'  U s = 0; for (int i = 0; i < {n16 + 16}; i++) s = s * 31 + (uint16_t)A[i] * 3 + (uint16_t)B[i];')
    L.append(f'  U t = 0; for (int i = 0; i < {2 * n16 + 32}; i++) t = t * 131 + (uint32_t)W[i];')
    L.append('  g_x = (int64_t)s; g_y = (int64_t)t; return 0;\n}')
    put(f'B{b:02d}_mix', '\n'.join(L) + '\n')
print(len(os.listdir(D)), 'programs')
