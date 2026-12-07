// Sobel gradient magnitude (|gx| + |gy|) of a 20x20 int16 image with clamp to 255.
#include <apara_c.h>
#include <stdint.h>
#define N 20
int16_t im[N][N]; int16_t mag[N][N];
int32_t g_checksum;
int main(void) {
/* KERNEL BEGIN */
  for (int y = 0; y < N; y++) for (int x = 0; x < N; x++) im[y][x] = (int16_t)(((y * 29 + x * 31 + (y ^ x) * 5) % 256));
  {
    typedef unsigned long long U;
    for (int y = 1; y < N - 1; y++) {
      ap_word t[5], m[5], b[5];
      _Pragma("clang loop unroll(full)") for (int j = 0; j < 5; j++) { t[j] = ap_ld_be64(&im[y - 1][4 * j]); m[j] = ap_ld_be64(&im[y][4 * j]); b[j] = ap_ld_be64(&im[y + 1][4 * j]); }
      _Pragma("clang loop unroll(full)") for (int j = 0; j < 5; j++) {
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
  /*CP mag[4][4] += 1;*/
  int bad = 0;
  for (int y = 1; y < N - 1; y++) for (int x = 1; x < N - 1; x++) {
    int a = 0, b = 0; int kx[9] = {-1, 0, 1, -2, 0, 2, -1, 0, 1}, ky[9] = {-1, -2, -1, 0, 0, 0, 1, 2, 1};
    _Pragma("clang loop unroll(full)") for (int k = 0; k < 9; k++) { int v = im[y + k / 3 - 1][x + k % 3 - 1]; a += kx[k] * v; b += ky[k] * v; }
    int m = (a > 0 ? a : -a) + (b > 0 ? b : -b); if (m > 255) m = 255;
    if (m != mag[y][x]) bad = 1;
    g_checksum += m;
  }
/* KERNEL END */
  return bad ? 1 : 0;
}
