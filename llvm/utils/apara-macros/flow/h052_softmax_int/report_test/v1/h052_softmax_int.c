#include <apara_c.h>
/* Integer softmax approximation per row of int8 logits: exp(-d/16*ln2) approximated by a
   power-of-two shift with linear interpolation, normalised to uint8 (sum ~ 255). */
#include <stdint.h>
#define ROWS 25
#define N 10
int8_t g_x[ROWS * N];
uint8_t g_out[ROWS * N];
uint8_t g_ref[ROWS * N];
int32_t g_checksum;

int main(void) {
  /* KERNEL BEGIN */
  for (int r = 0; r < ROWS; r++) {
    int o = r * N;
    int s = (o & 7) * 8;
    uint64_t w0 = (uint64_t)ap_ld_be64(&g_x[o & ~7]);
    uint64_t w1 = (uint64_t)ap_ld_be64(&g_x[(o & ~7) + 8]);
    uint64_t A = (w0 << s) | ((w1 >> 1) >> (63 - s));
    int32_t mx = (int32_t)ap_vreduce_max_vi8(A);
    int32_t x8 = g_x[o + 8], x9 = g_x[o + 9];
    if (x8 > mx) mx = x8;
    if (x9 > mx) mx = x9;
    int32_t e[N];
    _Pragma("clang loop unroll(full)")
    for (int j = 0; j < N; j++) {
      int32_t d = mx - g_x[o + j];
      int32_t base = 65536 >> (d >> 4);
      e[j] = base - (((base >> 1) * (d & 15)) >> 4);
    }
    int32_t sum = (((e[0] + e[1]) + (e[2] + e[3])) + ((e[4] + e[5]) + (e[6] + e[7]))) + (e[8] + e[9]);
    uint32_t us = (uint32_t)sum;
    uint32_t M = 0xFFFFFFFFu / us;
    uint32_t half = us >> 1;
    _Pragma("clang loop unroll(full)")
    for (int j = 0; j < N; j++) {
      uint32_t n = (uint32_t)e[j] * 255u + half;
      uint32_t t = (uint32_t)(((uint64_t)n * M) >> 32);
      uint32_t rem = n - t * us;
      t += (rem >= us);
      g_out[o + j] = (uint8_t)t;
    }
  }
  /* KERNEL END */
  for (int r = ROWS - 1; r >= 0; r--) {
    int32_t ev[N];
    int32_t m = -128;
    for (int j = 0; j < N; j++) if (m < g_x[r * N + j]) m = g_x[r * N + j];
    int32_t tot = 0;
    for (int j = 0; j < N; j++) {
      int32_t d = m - g_x[r * N + j];
      int32_t b = 65536;
      for (int k = 0; k < d / 16; k++) b /= 2;
      ev[j] = b - ((b / 2) * (d % 16)) / 16;
      tot += ev[j];
    }
    for (int j = 0; j < N; j++) g_ref[r * N + j] = (uint8_t)((ev[j] * 255 + tot / 2) / tot);
  }
  uint32_t cs = 0;
  for (int k = 0; k < ROWS * N; k++) {
    if (g_out[k] != g_ref[k]) return 3;
    cs = cs * 31u + g_out[k];
  }
  g_checksum = (int32_t)cs;
  return 0;
}
