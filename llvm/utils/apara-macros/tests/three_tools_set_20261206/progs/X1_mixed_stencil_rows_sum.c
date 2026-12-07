#include <stdint.h>

#define RR 7
#define W 77
int16_t X[RR * W];
int16_t Y[(RR - 2) * W]; int64_t g_tot; uint32_t g_cs;
int main(void) {
  /* KERNEL BEGIN */
  int64_t tot = 0;
  for (int r = 1; r < RR - 1; r++) for (int c = 0; c < W; c++) {
    int16_t v = (int16_t)(X[(r - 1) * W + c] + 2 * X[r * W + c] + X[(r + 1) * W + c]); Y[(r - 1) * W + c] = v; tot += v; }
  /* KERNEL END */
  g_tot = tot; uint32_t s = 0; for (int i = 0; i < (RR - 2) * W; i++) s = s * 31u + (uint16_t)Y[i];
  g_cs = s ^ (uint32_t)tot; return 0; }
