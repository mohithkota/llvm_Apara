import sys
N=sys.argv[1]; LU=sys.argv[2]; UC=int(sys.argv[3])
k="""    int64_t M35 = 35 * ((((int64_t)1 << 22) + width - 1) / width);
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
def look(w,name):
    s=f"        ap_word {name}w = ap_ld_be64(&g_px[{w}]);\n"
    for j in range(8): s+=f"        uint32_t {name}{j} = lut[ap_slice({name}w, {63-8*j}, {56-8*j})];\n"
    return s
k+="    uint32_t "+", ".join(f"p{j}" for j in range(8))+";\n    {\n"+look(0,'f')+"".join(f"        p{j} = f{j};\n" for j in range(8))+"    }\n"
if UC>1: k+=f'    _Pragma("clang loop unroll_count({UC})")\n'
k+="    for (int32_t i = 0; i < NPIX - 8; i += 8) {\n"+look('i + 8','n')
for j in range(8): k+=f"        h{j}[p{j}]++;\n"
for j in range(8): k+=f"        p{j} = n{j};\n"
k+="    }\n"
for j in range(8): k+=f"    h{j}[p{j}]++;\n"
for b in range(37):
    k+=f"    int64_t c{b} = "+"+".join(f"h{j}[{b}]" for j in range(8))+f";\n    g_hist[{b}] = (uint16_t)c{b};\n    int64_t m{b} = (c{b} << 6) + {63-b};\n"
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
