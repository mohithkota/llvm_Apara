base=open('a03_i16_fir8.c').read()
base=base.replace('#include <stdint.h>','#include <apara_c.h>\n#include <stdint.h>',1)
i0=base.index('  /* apara-macros R1x PACK')   # after init
init=base[:i0]
pack_and_y=base[i0:base.index('  for (int n = 0; n < NO + NT - 1; n++) {')]
ref_orig=base[base.index('  for (int n = 0; n < NO + NT - 1; n++) {'):base.index('  int bad = 0;')]
cmp_orig=base[base.index('  int bad = 0;'):]
UF='_Pragma("clang loop unroll(full)")'
# F1: gather scalar reference with h in registers (B2 + B10)
REF1='''  {
    int32_t h0 = h[0], h1 = h[1], h2 = h[2], h3 = h[3], h4 = h[4], h5 = h[5], h6 = h[6], h7 = h[7];
    for (int o = 0; o < NO; o++)
      ref[o] = h0 * x[o] + h1 * x[o + 1] + h2 * x[o + 2] + h3 * x[o + 3] + h4 * x[o + 4] + h5 * x[o + 5] + h6 * x[o + 6] + h7 * x[o + 7];
  }
'''
# F2: gather ref via dot on packed copies (B13)
REF2='''  for (int i = 0; i < NO; i++) {
    long long __d = __dot_acc_vi16(__dot_acc_vi16(0, __apx1_0[i][0], __apx1_1[0]), __apx1_0[i][1], __apx1_1[1]);
    ref[i] = (int32_t)(unsigned long long)__d;
  }
'''
# F3: word-load windows instead of packed arrays; y and ref both from the dot (B1 + B10 + B13 + B2)
F3='''  {
    typedef unsigned long long U;
    static long long __apx1_0[100][2];
    static long long __apx1_1[2];
    ap_word hw0 = ap_ld_be64(&h[0]), hw1 = ap_ld_be64(&h[4]);
    __apx1_1[0] = hw0; __apx1_1[1] = hw1;
    for (int q = 0; q < 25; q++) {
      ap_word W0 = ap_ld_be64(&x[4 * q]), W1 = ap_ld_be64(&x[4 * q + 4]), W2 = ap_ld_be64(&x[4 * q + 8]);
      ap_word a0[4], a1[4];
      a0[0] = W0; a1[0] = W1;
      a0[1] = (ap_word)(((U)W0 << 16) | ((U)W1 >> 48)); a1[1] = (ap_word)(((U)W1 << 16) | ((U)W2 >> 48));
      a0[2] = (ap_word)(((U)W0 << 32) | ((U)W1 >> 32)); a1[2] = (ap_word)(((U)W1 << 32) | ((U)W2 >> 32));
      a0[3] = (ap_word)(((U)W0 << 48) | ((U)W1 >> 16)); a1[3] = (ap_word)(((U)W1 << 48) | ((U)W2 >> 16));
      '''+UF+'''
      for (int s = 0; s < 4; s++) { __apx1_0[4 * q + s][0] = a0[s]; __apx1_0[4 * q + s][1] = a1[s]; }
    }
    for (int i = 0; i < NO; i++) {
      int32_t v = (int32_t)(U)ap_dot_acc_vi16(ap_dot_vi16(__apx1_0[i][0], __apx1_1[0]), __apx1_0[i][1], __apx1_1[1]);
      y[i] = v;
      REFSTORE
    }
  }
'''
F3y=F3.replace('      REFSTORE\n','')
F3r=F3.replace('REFSTORE','ref[i] = v;')
# checksum split (B3): blocks of 4 with constant powers of 31
CMP5='''  int bad = 0;
  {
    int32_t c = 0;
    for (int i = 0; i < NO; i += 4) {
      if (y[i] != ref[i]) bad = 1; if (y[i + 1] != ref[i + 1]) bad = 1; if (y[i + 2] != ref[i + 2]) bad = 1; if (y[i + 3] != ref[i + 3]) bad = 1;
      uint32_t blk = (uint32_t)y[i] * 29791u + (uint32_t)y[i + 1] * 961u + (uint32_t)y[i + 2] * 31u + (uint32_t)y[i + 3];
      c = (int32_t)((uint32_t)c * 923521u + blk);
    }
    g_checksum = c;
  }
/* KERNEL END */
  return bad ? 1 : 0;
}
'''
pre_y=pack_and_y
cands={
 'F1':(pack_and_y,REF1,cmp_orig),
 'F2':(pack_and_y,REF2,cmp_orig),
 'F3':(None,F3y,None),   # word windows, y only; orig scatter ref
 'F4':(None,F3r,None),   # word windows, y and ref from the same dot
 'F5':(pack_and_y,REF2,CMP5),
 'F6':(None,F3r,CMP5),
}
for k,(p,r,c) in cands.items():
    if p is None:
        src=init+r+(ref_orig if k=='F3' else '')+(c or cmp_orig)
    else: src=init+p+r+c
    open(k+'.c','w').write(src)
