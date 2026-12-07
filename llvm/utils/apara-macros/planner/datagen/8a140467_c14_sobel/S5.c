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
  /*CP mag[4][4] += 1;*/
  int bad = 0;
  for (int y = 1; y < N - 1; y++) for (int x = 1; x < N - 1; x++) {
    int a = 0, b = 0; int kx[9] = {-1, 0, 1, -2, 0, 2, -1, 0, 1}, ky[9] = {-1, -2, -1, 0, 0, 0, 1, 2, 1};
    for (int k = 0; k < 9; k++) { int v = im[y + k / 3 - 1][x + k % 3 - 1]; a += kx[k] * v; b += ky[k] * v; }
    int m = (a > 0 ? a : -a) + (b > 0 ? b : -b); if (m > 255) m = 255;
    if (m != mag[y][x]) bad = 1;
    g_checksum += m;
  }
/* KERNEL END */
  return bad ? 1 : 0;
}
