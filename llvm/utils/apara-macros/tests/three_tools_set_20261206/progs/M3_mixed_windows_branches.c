#include <stdint.h>

#define RR 6
#define W 61
int16_t X[RR * W];
int16_t Y[W]; uint32_t g_cs;
int main(void) {
  /* KERNEL BEGIN */
  for (int c = 0; c < W; c++) {
    int32_t s = 0; for (int r = 0; r < RR; r++) s += X[r * W + c];
    if (s > 2000) s = 2000; else if (s < -2000) s = -2000;
    Y[c] = (int16_t)s; }
  /* KERNEL END */
  uint32_t t = 0; for (int c = 0; c < W; c++) t = t * 31u + (uint16_t)Y[c]; g_cs = t; return 0; }
