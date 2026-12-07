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
    int32_t mx = g_x[r * N];
    for (int j = 1; j < N; j++)
      if (g_x[r * N + j] > mx) mx = g_x[r * N + j];
    int32_t sum = 0;
    for (int j = 0; j < N; j++) {
      int32_t d = mx - g_x[r * N + j];
      int32_t base = 65536 >> (d >> 4);
      sum += base - (((base >> 1) * (d & 15)) >> 4);
    }
    for (int j = 0; j < N; j++) {
      int32_t d = mx - g_x[r * N + j];
      int32_t base = 65536 >> (d >> 4);
      int32_t e = base - (((base >> 1) * (d & 15)) >> 4);
      g_out[r * N + j] = (uint8_t)((e * 255 + sum / 2) / sum);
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
