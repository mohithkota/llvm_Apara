import sys
N=sys.argv[1]; W=int(sys.argv[2]); LU=sys.argv[3]; ORD=sys.argv[4]  # ORD: 'seq' (RMW right after lookup) or 'batch'
k="""    int64_t M35 = 35 * ((((int64_t)1 << 22) + width - 1) / width);
    int64_t K = ((int64_t)1 << 22) - (int64_t)lo * M35;
    uint8_t lut[256];
    uint8_t hA[160];
    uint8_t hB[160];
"""
k+=f"""    _Pragma("clang loop unroll_count({LU})")
    for (int32_t v = 0; v < 256; v++) {{
        int64_t q = (v * M35 + K) >> 22;
        q = ap_cmov_gt_i64(q - 36, 36, q);
        q = ap_cmov_lt_i64(q, 0, q);
        lut[v] = (uint8_t)(q << 2);
    }}
"""
k+="    for (int32_t b = 0; b < 160; b++) {\n        hA[b] = 0;\n        hB[b] = 0;\n    }\n"
k+=f"    for (int32_t i = 0; i < NPIX; i += {8*W}) {{\n"
for w in range(W):
    k+=f"        ap_word w{w} = ap_ld_be64(&g_px[i + {8*w}]);\n"
for w in range(W):
    for j in range(8):
        arr='hA' if j<4 else 'hB'
        if ORD=='batch':
            k+=f"        uint32_t b{w}_{j} = lut[ap_slice(w{w}, {63-8*j}, {56-8*j})];\n"
        else:
            k+=f"        {arr}[lut[ap_slice(w{w}, {63-8*j}, {56-8*j})] + {j&3}]++;\n"
if ORD=='batch':
    for w in range(W):
        for j in range(8):
            arr='hA' if j<4 else 'hB'
            k+=f"        {arr}[b{w}_{j} + {j&3}]++;\n"
k+="    }\n"
for b in range(37):
    k+=f"    int64_t c{b} = "+"+".join(f"hA[{4*b+j}]+hB[{4*b+j}]" for j in range(4))+f";\n    g_hist[{b}] = (uint16_t)c{b};\n    int64_t m{b} = (c{b} << 6) + {63-b};\n"
cur=[f"m{b}" for b in range(37)]; n=0
while len(cur)>1:
    nxt=[]
    for i in range(0,len(cur)-1,2):
        a,b=cur[i],cur[i+1]; name=f"t{n}"; n+=1
        k+=f"    int64_t {name} = ap_cmov_gt_i64({a} - {b}, {a}, {b});\n"; nxt.append(name)
    if len(cur)%2: nxt.append(cur[-1])
    cur=nxt
k+=f"    g_maxbin = (int32_t)(63 - ({cur[0]} & 63));\n"
open(f'agent/k{N}.c','w').write(k)
