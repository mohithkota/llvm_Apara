// Sobel gradient magnitude (|gx| + |gy|) of a 20x20 int16 image with clamp to 255.
#include <apara_c.h>
#include <stdint.h>
#define N 20
int16_t im[N][N]; int16_t mag[N][N];
int32_t g_checksum;
int main(void) {
/* KERNEL BEGIN */
  for (int y = 0; y < N; y++) for (int x = 0; x < N; x++) im[y][x] = (int16_t)(((y * 29 + x * 31 + (y ^ x) * 5) % 256));
  for (int y = 1; y < N - 1; y++) {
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
