import sys
# variants: argv[1]=N, argv[2]=elem type (uint8_t/uint16_t), argv[3]=single array(1)/separate(0)
N,T,single=sys.argv[1],sys.argv[2],int(sys.argv[3])
k="""    for (int32_t b = 0; b < NB; b++)
        g_hist[b] = 0;
    int64_t M35 = 35 * ((((int64_t)1 << 22) + width - 1) / width);
    int64_t K = ((int64_t)1 << 22) - (int64_t)lo * M35;
"""
if single:
    k+=f"    {T} H[320];\n    for (int32_t b = 0; b < 320; b++) H[b] = 0;\n"
else:
    for j in range(8): k+=f"    {T} h{j}[40];\n"
    k+="    for (int32_t b = 0; b < 40; b++) {\n"+"".join(f"        h{j}[b] = 0;\n" for j in range(8))+"    }\n"
k+="    for (int32_t i = 0; i < NPIX; i += 8) {\n        ap_word w = ap_ld_be64(&g_px[i]);\n"
for j in range(8):
    arr = f"H[{40*j} + q]" if single else f"h{j}[q]"
    k+=f"""        {{ int64_t q = ((int64_t)ap_slice(w, {63-8*j}, {56-8*j}) * M35 + K) >> 22;
          q = ap_cmov_gt_i64(q - 36, 36, q);
          q = ap_cmov_lt_i64(q, 0, q);
          {arr}++; }}
"""
k+="    }\n"
if single:
    k+="    for (int32_t b = 0; b < NB; b++)\n        g_hist[b] = (uint16_t)("+"+".join(f"H[{40*j}+b]" for j in range(8))+");\n"
else:
    k+="    for (int32_t b = 0; b < NB; b++)\n        g_hist[b] = (uint16_t)("+"+".join(f"h{j}[b]" for j in range(8))+");\n"
k+="""    int32_t best = 0;
    for (int32_t b = 1; b < NB; b++)
        if (g_hist[b] > g_hist[best])
            best = b;
    g_maxbin = best;
"""
open(f'agent/k{N}.c','w').write(k)
