import sys
base=open('8a140467_c14_sobel.c').read()
a=base.index('  for (int y = 1; y < N - 1; y++) for (int x = 1; x < N - 1; x++) {\n    int gx')
b=base.index('  /*CP')
pre=base[:a].replace('#include <stdint.h>','#include <apara_c.h>\n#include <stdint.h>'); post=base[b:]
cands={}
LANE='''  {
    typedef unsigned long long U;
    for (int y = 1; y < N - 1; y++) {
      ap_word t[5], m[5], b[5];
      for (int j = 0; j < 5; j++) { t[j] = ap_ld_be64(&im[y - 1][4 * j]); m[j] = ap_ld_be64(&im[y][4 * j]); b[j] = ap_ld_be64(&im[y + 1][4 * j]); }
      for (int j = 0; j < 5; j++) {
        ap_word tl = (j == 0) ? (ap_word)((U)t[0] >> 16) : (ap_word)(((U)t[j - 1] << 48) | ((U)t[j] >> 16));
        ap_word ml = (j == 0) ? (ap_word)((U)m[0] >> 16) : (ap_word)(((U)m[j - 1] << 48) | ((U)m[j] >> 16));
        ap_word bl = (j == 0) ? (ap_word)((U)b[0] >> 16) : (ap_word)(((U)b[j - 1] << 48) | ((U)b[j] >> 16));
        ap_word tr = (j == 4) ? (ap_word)((U)t[4] << 16) : (ap_word)(((U)t[j] << 16) | ((U)t[j + 1] >> 48));
        ap_word mr = (j == 4) ? (ap_word)((U)m[4] << 16) : (ap_word)(((U)m[j] << 16) | ((U)m[j + 1] >> 48));
        ap_word br = (j == 4) ? (ap_word)((U)b[4] << 16) : (ap_word)(((U)b[j] << 16) | ((U)b[j + 1] >> 48));
        ap_word tc = t[j], bc = b[j];
        ap_word dx0 = ap_vsub_vi16(tr, tl), dx1 = ap_vsub_vi16(mr, ml), dx2 = ap_vsub_vi16(br, bl);
        ap_word gx = ap_vadd_vi16(ap_vadd_vi16(dx0, dx2), ap_vadd_vi16(dx1, dx1));
        ap_word dy0 = ap_vsub_vi16(bl, tl), dy1 = ap_vsub_vi16(bc, tc), dy2 = ap_vsub_vi16(br, tr);
        ap_word gy = ap_vadd_vi16(ap_vadd_vi16(dy0, dy2), ap_vadd_vi16(dy1, dy1));
        ap_word mm = ap_vadd_vi16(ap_abs_vi16(gx), ap_abs_vi16(gy));
        ap_word fl = (ap_word)(((U)ap_vadd_vi16(mm, 0x7F007F007F007F00LL) & 0x8000800080008000ULL) >> 15);
        ap_word res = ap_vadd_vi16(mm, ap_vmul_vi16(fl, ap_vsub_vi16(0x00FF00FF00FF00FFLL, mm)));
        if (j == 0) res &= 0x0000FFFFFFFFFFFFLL;
        if (j == 4) res &= (ap_word)0xFFFFFFFFFFFF0000ULL;
        ap_st_u64(&mag[y][4 * j], res);
      }
    }
  }
'''
orig=base[a:b]
# check loop variants
chk_i=orig.index('  int bad = 0;') if '  int bad' in orig else None
cands['S1']=LANE
for k,v in cands.items():
    open(f'{k}.c','w').write(pre+v+post)
UF='_Pragma("clang loop unroll(full)") '
LANEu=LANE.replace('      for (int j = 0; j < 5; j++) { t[j]', '      '+UF+'for (int j = 0; j < 5; j++) { t[j]').replace('      for (int j = 0; j < 5; j++) {\n        ap_word tl','      '+UF+'for (int j = 0; j < 5; j++) {\n        ap_word tl')
postk=post.replace('for (int k = 0; k < 9; k++)',UF+'for (int k = 0; k < 9; k++)')
assert postk!=post and LANEu!=LANE
# S2: scalar sliding window (load once), orig check
SCAL='''  for (int y = 1; y < N - 1; y++) {
    int a0 = im[y - 1][0], a1 = im[y - 1][1], b0 = im[y][0], b1 = im[y][1], c0 = im[y + 1][0], c1 = im[y + 1][1];
    for (int x = 1; x < N - 1; x++) {
      int a2 = im[y - 1][x + 1], b2 = im[y][x + 1], c2 = im[y + 1][x + 1];
      int gx = -a0 + a2 - 2 * b0 + 2 * b2 - c0 + c2;
      int gy = -a0 - 2 * a1 - a2 + c0 + 2 * c1 + c2;
      int m = (gx < 0 ? -gx : gx) + (gy < 0 ? -gy : gy);
      mag[y][x] = (int16_t)(m > 255 ? 255 : m);
      a0 = a1; a1 = a2; b0 = b1; b1 = b2; c0 = c1; c1 = c2;
    }
  }
'''
# S5: dot form on word windows (3 rows x lanes) per pixel
DOT='''  {
    typedef unsigned long long U;
    const ap_word WX = 0xFFFF000000010000ULL; /* lanes: -1 0 1 0 */
    const ap_word WX2 = 0xFFFE000000020000ULL; /* -2 0 2 0 */
    const ap_word WY0 = 0xFFFFFFFEFFFF0000ULL; /* -1 -2 -1 0 */ 
    for (int y = 1; y < N - 1; y++) {
      for (int x = 1; x < N - 1; x++) {
        /* window of 4 lanes starting at column x-1, per row */
        int c = x - 1, j = c >> 2, s = (c & 3) * 16, j2 = j < 4 ? 4 * j + 4 : 16;
        ap_word tw = ap_ld_be64(&im[y - 1][4 * j]), tw2 = ap_ld_be64(&im[y - 1][j2]);
        ap_word mw = ap_ld_be64(&im[y][4 * j]), mw2 = ap_ld_be64(&im[y][j2]);
        ap_word bw = ap_ld_be64(&im[y + 1][4 * j]), bw2 = ap_ld_be64(&im[y + 1][j2]);
        ap_word T = s ? (ap_word)(((U)tw << s) | ((U)tw2 >> (64 - s))) : tw;
        ap_word M = s ? (ap_word)(((U)mw << s) | ((U)mw2 >> (64 - s))) : mw;
        ap_word B = s ? (ap_word)(((U)bw << s) | ((U)bw2 >> (64 - s))) : bw;
        int gx = (int)ap_dot_acc_vi16(ap_dot_acc_vi16(ap_dot_vi16(T, WX), M, WX2), B, WX);
        int gy = (int)ap_dot_acc_vi16(ap_dot_vi16(T, WY0), B, (ap_word)0x0001000200010000ULL);
        int m = (gx < 0 ? -gx : gx) + (gy < 0 ? -gy : gy);
        mag[y][x] = (int16_t)(m > 255 ? 255 : m);
      }
    }
  }
'''
cands={'S1u':LANEu,'S2':SCAL,'S3':orig,'S4':LANEu,'S5':DOT,'S6':SCAL}
for k,v in cands.items():
    p=postk if k in('S3','S4','S6') else post
    open(f'{k}.c','w').write(pre+v+p)
