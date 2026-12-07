#include <stdint.h>

#define W 61
int16_t P[2 * W + 3];
int16_t Q[64];
int32_t Y[W]; uint32_t g_cs;
int main(void) {
  /* KERNEL BEGIN */
  for (int c = 0; c < W; c++) Y[c] = P[W + c] * 5 + Q[c] - P[c];
  /* KERNEL END */
  uint32_t t = 0; for (int c = 0; c < W; c++) t = t * 31u + (uint32_t)Y[c]; g_cs = t; return 0; }
