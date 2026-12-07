#include <stdint.h>

#define RR 9
#define W 61
int16_t X[RR * W];
int32_t Y[W]; uint32_t g_cs;
int main(void) {
  /* KERNEL BEGIN */
  for (int c = 0; c < W; c++) { int32_t s = 0; for (int r = 0; r < RR; r++) s += X[r * W + c]; Y[c] = s; }
  /* KERNEL END */
  uint32_t t = 0; for (int c = 0; c < W; c++) t = t * 31u + (uint32_t)Y[c]; g_cs = t; return 0; }
