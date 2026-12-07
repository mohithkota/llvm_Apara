base=open('6d5239ad_c027_hist_equalize.c').read()
base=base.replace('#include <stdint.h>','#include <apara_c.h>\n#include <stdint.h>',1)
def rep(s,a,b):
    assert a in s, a[:40]
    return s.replace(a,b,1)
LUT0='''  for (int v = 0; v < 256; v++)
    g_lut[v] = (uint8_t)(n == cmin ? v : (g_cdf[v] > cmin ? ((g_cdf[v] - cmin) * 255) / (n - cmin) : 0));
'''
LUT1='''  {
    int32_t d = n - cmin; uint64_t m = d > 0 ? ((1ULL << 40) / (uint64_t)d + 1) : 0;
    for (int v = 0; v < 256; v++) {
      int32_t c = g_cdf[v];
      g_lut[v] = (uint8_t)(n == cmin ? v : (c > cmin ? (int)((((uint64_t)((c - cmin) * 255)) * m) >> 40) : 0));
    }
  }
'''
H20='''  while (p > 0) {
    p--;
    g_hist2[g_in[(p / g_w) * WM + p % g_w]]++;
  }
'''
H2n='''  for (int y = 0; y < g_h; y++)
    for (int x = 0; x < g_w; x++) g_hist2[g_in[y * WM + x]]++;
  p = 0;
'''
REF0=base[base.index('  for (int y = 0; y < g_h; y++)\n    for (int x = 0; x < g_w; x++) {\n      int v = g_in'):base.index('  int rc = 0;')]
REFB4='''  {
    int32_t d = n - cmin2; uint64_t m = d > 0 ? ((1ULL << 40) / (uint64_t)d + 1) : 0;
    for (int y = 0; y < g_h; y++)
      for (int x = 0; x < g_w; x++) {
        int v = g_in[y * WM + x];
        int32_t c = g_cdf2[v];
        g_ref[y * WM + x] = (uint8_t)(n == cmin2 ? v : (c > cmin2 ? (int)((((uint64_t)((c - cmin2) * 255)) * m) >> 40) : 0));
      }
  }
'''
REFTAB='''  {
    int32_t d = n - cmin2; uint64_t m = d > 0 ? ((1ULL << 40) / (uint64_t)d + 1) : 0;
    uint8_t lut2[256];
    for (int v = 0; v < 256; v++) {
      int32_t c = g_cdf2[v];
      lut2[v] = (uint8_t)(n == cmin2 ? v : (c > cmin2 ? (int)((((uint64_t)((c - cmin2) * 255)) * m) >> 40) : 0));
    }
    for (int y = 0; y < g_h; y++)
      for (int x = 0; x < g_w; x++) g_ref[y * WM + x] = lut2[g_in[y * WM + x]];
  }
'''
CMP0='''  for (int i = 0; i < NEL(g_out); i++) if (g_out[i] != g_ref[i]) rc = 29;
  uint32_t cs = 0;
  for (int i = 0; i < NEL(g_out); i++) cs = cs * 31u + (uint32_t)g_out[i];
'''
P=[1]
for _ in range(8): P.append((P[-1]*31)&0xFFFFFFFF)
CMPW='''  for (int i = 0; i < NEL(g_out); i += 8) if (ap_ld_be64(&g_out[i]) != ap_ld_be64(&g_ref[i])) rc = 29;
  uint32_t cs = 0;
  for (int i = 0; i < NEL(g_out); i += 8) cs = cs * 31u + (uint32_t)g_out[i];
'''
def csblk(): 
    t=''
    for k in range(8): t+=f' + (uint32_t)ap_slice(w, {63-8*k}, {56-8*k}) * {P[7-k]}u'
    return t[3:]
CS8='''  uint32_t cs = 0;
  for (int i = 0; i < NEL(g_out); i += 8) {
    ap_word w = ap_ld_be64(&g_out[i]);
    cs = cs * %du + (%s);
  }
''' % (P[8], csblk())
CMPonly='''  for (int i = 0; i < NEL(g_out); i += 8) if (ap_ld_be64(&g_out[i]) != ap_ld_be64(&g_ref[i])) rc = 29;
'''
CMP_orig_cmp='  for (int i = 0; i < NEL(g_out); i++) if (g_out[i] != g_ref[i]) rc = 29;\n'
CS_orig='  uint32_t cs = 0;\n  for (int i = 0; i < NEL(g_out); i++) cs = cs * 31u + (uint32_t)g_out[i];\n'
def build(lut=False,h2=False,ref=None,cmp=False,cs=False):
    s=base
    if lut: s=rep(s,LUT0,LUT1)
    if h2: s=rep(s,H20,H2n)
    if ref=='b4': s=rep(s,REF0,REFB4)
    if ref=='tab': s=rep(s,REF0,REFTAB)
    if cmp: s=rep(s,CMP_orig_cmp,CMPonly)
    if cs: s=rep(s,CS_orig,CS8)
    return s
C={
 'H1':dict(lut=True,ref='b4'),
 'H2':dict(ref='tab'),
 'H3':dict(h2=True),
 'H4':dict(cs=True),
 'H5':dict(cmp=True),
 'H6':dict(lut=True,h2=True,ref='tab',cmp=True,cs=True),
 'H7':dict(lut=True,h2=True,ref='tab'),
 'H8':dict(cmp=True,cs=True),
}
for k,v in C.items(): open(k+'.c','w').write(build(**v))
H6s=build(**C['H6'])
HIST1='''  for (int y = 0; y < g_h; y++)
    for (int x = 0; x < g_w; x++) g_hist[g_in[y * WM + x]]++;
'''
FUSE='''  for (int y = 0; y < g_h; y++)
    for (int x = 0; x < g_w; x++) { int pv = g_in[y * WM + x]; g_hist[pv]++; g_hist2[pv]++; }
'''
s9=rep(H6s,HIST1,FUSE); s9=rep(s9,H2n,'  p = 0;\n')
open('H9.c','w').write(s9)
SUB='''  {
    int32_t hh[4][256]; for (int v = 0; v < 256; v++) { hh[0][v] = 0; hh[1][v] = 0; hh[2][v] = 0; hh[3][v] = 0; }
    for (int y = 0; y < g_h; y++) {
      int x = 0;
      for (; x + 3 < g_w; x += 4) { hh[0][g_in[y * WM + x]]++; hh[1][g_in[y * WM + x + 1]]++; hh[2][g_in[y * WM + x + 2]]++; hh[3][g_in[y * WM + x + 3]]++; }
      for (; x < g_w; x++) hh[0][g_in[y * WM + x]]++;
    }
    for (int v = 0; v < 256; v++) { int32_t t = hh[0][v] + hh[1][v] + hh[2][v] + hh[3][v]; g_hist[v] = t; g_hist2[v] = t; }
  }
'''
s10=rep(H6s,HIST1,'  /*SUB*/\n'+SUB); s10=rep(s10,H2n,'  p = 0;\n')
open('H10.c','w').write(s10)
