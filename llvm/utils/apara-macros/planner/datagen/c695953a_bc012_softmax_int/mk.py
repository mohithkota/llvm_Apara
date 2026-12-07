base=open('c695953a_bc012_softmax_int.c').read()
base=base.replace('#include <stdint.h>','#include <apara_c.h>\n#include <stdint.h>',1)
def rep(s,a,b):
    assert a in s, a[:50]; return s.replace(a,b,1)
CQ='      int32_t q = nd / 16, rr = nd % 16;\n      int32_t e = (q >= 24) ? 0 : ((32 - rr) * 2048) >> q;\n'
CQ2='      uint32_t un = (uint32_t)nd; int32_t q = (int32_t)(un >> 4), rr = (int32_t)(un & 15u);\n      int32_t e = (q >= 24) ? 0 : ((32 - rr) * 2048) >> q;\n'
CQ4='      int32_t q = nd / 16, rr = nd % 16;\n      int32_t e = ((32 - rr) * 2048) >> (q < 31 ? q : 31);\n'
CQ24='      uint32_t un = (uint32_t)nd; int32_t q = (int32_t)(un >> 4), rr = (int32_t)(un & 15u);\n      int32_t e = ((32 - rr) * 2048) >> (q < 31 ? q : 31);\n'
CD='    for (int c = 0; c < g_cols; c++) g_out[r * g_cols + c] = (uint8_t)(g_e[r * g_cols + c] * 255 / sum);\n'
CD3='    { uint64_t msum = (1ULL << 48) / (uint64_t)sum + 1;\n      for (int c = 0; c < g_cols; c++) g_out[r * g_cols + c] = (uint8_t)(((uint64_t)(g_e[r * g_cols + c] * 255) * msum) >> 48); }\n'
RQ='      int32_t v = (32 - nd % 16) * 2048;\n      int32_t t = 0, q = nd / 16;\n      while (t < q && t < 24) { v /= 2; t++; }\n      if (q >= 24) v = 0;\n'
RQ1='      int32_t v = (32 - nd % 16) * 2048;\n      int32_t q = nd / 16;\n      v = (q >= 24) ? 0 : (v >> q);\n'
RQ2='      uint32_t un = (uint32_t)nd; int32_t v = (32 - (int32_t)(un & 15u)) * 2048;\n      int32_t q = (int32_t)(un >> 4);\n      v = (q >= 24) ? 0 : (v >> q);\n'
RQ4='      int32_t v = (32 - nd % 16) * 2048;\n      int32_t q = nd / 16;\n      v >>= (q < 31 ? q : 31);\n'
RQ24='      uint32_t un = (uint32_t)nd; int32_t v = (32 - (int32_t)(un & 15u)) * 2048;\n      int32_t q = (int32_t)(un >> 4);\n      v >>= (q < 31 ? q : 31);\n'
RD='    c = g_cols - 1;\n    while (c >= 0) { g_ref[r * g_cols + c] = (uint8_t)(g_eref[r * g_cols + c] * 255 / sum); c--; }\n'
RD3='    { uint64_t msum = (1ULL << 48) / (uint64_t)sum + 1;\n      for (c = g_cols - 1; c >= 0; c--) g_ref[r * g_cols + c] = (uint8_t)(((uint64_t)(g_eref[r * g_cols + c] * 255) * msum) >> 48); }\n'
def build(c=None, r=None, cd=False, rd=False):
    s=base
    if c: s=rep(s,CQ,c)
    if r: s=rep(s,RQ,r)
    if cd: s=rep(s,CD,CD3)
    if rd: s=rep(s,RD,RD3)
    return s
C={
 'K1':dict(r=RQ1),
 'K2':dict(c=CQ2,r=RQ2),
 'K3':dict(r=RQ1,cd=True,rd=True),
 'K4':dict(c=CQ4,r=RQ4),
 'K5':dict(c=CQ24,r=RQ24,cd=True,rd=True),
 'K6':dict(cd=True,rd=True),
 'K7':dict(c=CQ2,r=RQ2),
}
del C['K7']
for k,v in C.items(): open(k+'.c','w').write(build(**v))
TAIL='''  uint32_t s = 0;
  for (int i = 0; i < g_rows * g_cols; i++) {
    if (g_out[i] != g_ref[i] || g_e[i] != g_eref[i]) return 13;
    s = s * 31u + g_out[i];
  }
'''
TAIL7='''  uint32_t s = 0;
  {
    int nt = g_rows * g_cols; int i = 0; uint32_t badacc = 0;
    for (; i + 3 < nt; i += 4) {
      badacc |= (uint32_t)(g_out[i] ^ g_ref[i]) | (uint32_t)(g_e[i] ^ g_eref[i]) | (uint32_t)(g_out[i + 1] ^ g_ref[i + 1]) | (uint32_t)(g_e[i + 1] ^ g_eref[i + 1])
              | (uint32_t)(g_out[i + 2] ^ g_ref[i + 2]) | (uint32_t)(g_e[i + 2] ^ g_eref[i + 2]) | (uint32_t)(g_out[i + 3] ^ g_ref[i + 3]) | (uint32_t)(g_e[i + 3] ^ g_eref[i + 3]);
      s = s * 923521u + ((uint32_t)g_out[i] * 29791u + (uint32_t)g_out[i + 1] * 961u + (uint32_t)g_out[i + 2] * 31u + (uint32_t)g_out[i + 3]);
    }
    for (; i < nt; i++) { badacc |= (uint32_t)(g_out[i] ^ g_ref[i]) | (uint32_t)(g_e[i] ^ g_eref[i]); s = s * 31u + g_out[i]; }
    if (badacc) return 13;
  }
'''
s=build(**C['K5']); s=rep(s,TAIL,TAIL7); open('K7.c','w').write(s)
# K8: only tail change on c1 (single block B3/B6)
s=rep(base,TAIL,TAIL7); open('K8.c','w').write(s)
s=base
s=rep(s,'    for (int c = 1; c < g_cols; c++) if (g_x[r * g_cols + c] > mx) mx = g_x[r * g_cols + c];','    for (int c = 1; c < g_cols; c++) { int32_t xv = g_x[r * g_cols + c]; mx = (int32_t)ap_cmov_lt_i32((ap_word)(mx - xv), (ap_word)xv, (ap_word)mx); }')
s=rep(s,'    while (c < g_cols) { if (g_x[r * g_cols + c] > mx) mx = g_x[r * g_cols + c]; c++; }','    while (c < g_cols) { int32_t xv = g_x[r * g_cols + c]; mx = (int32_t)ap_cmov_lt_i32((ap_word)(mx - xv), (ap_word)xv, (ap_word)mx); c++; }')
open('K9.c','w').write(s)
