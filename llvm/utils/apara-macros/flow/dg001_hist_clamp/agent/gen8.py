import sys
N=sys.argv[1]; U=sys.argv[2]; LU=sys.argv[3]  # main unroll count, lut-build unroll
k="""    for (int32_t b = 0; b < NB; b++)
        g_hist[b] = 0;
    int64_t M35 = 35 * ((((int64_t)1 << 22) + width - 1) / width);
    int64_t K = ((int64_t)1 << 22) - (int64_t)lo * M35;
    uint8_t lut[256];
"""
for j in range(8): k+=f"    uint8_t h{j}[40];\n"
k+=f"""    _Pragma("clang loop unroll_count({LU})")
    for (int32_t v = 0; v < 256; v++) {{
        int64_t q = (v * M35 + K) >> 22;
        q = ap_cmov_gt_i64(q - 36, 36, q);
        q = ap_cmov_lt_i64(q, 0, q);
        lut[v] = (uint8_t)q;
    }}
"""
k+="    for (int32_t b = 0; b < 40; b++) {\n"+"".join(f"        h{j}[b] = 0;\n" for j in range(8))+"    }\n"
k+=f"    _Pragma(\"clang loop unroll_count({U})\")\n    for (int32_t i = 0; i < NPIX; i += 8) {{\n        ap_word w = ap_ld_be64(&g_px[i]);\n"
for j in range(8):
    k+=f"        h{j}[lut[ap_slice(w, {63-8*j}, {56-8*j})]]++;\n"
k+="    }\n"
k+="    for (int32_t b = 0; b < NB; b++)\n        g_hist[b] = (uint16_t)("+"+".join(f"h{j}[b]" for j in range(8))+");\n"
k+="""    int32_t best = 0;
    for (int32_t b = 1; b < NB; b++)
        if (g_hist[b] > g_hist[best])
            best = b;
    g_maxbin = best;
"""
open(f'agent/k{N}.c','w').write(k)
