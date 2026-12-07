#include <stdint.h>

#define N 512
int16_t A[N];
int16_t B[N];
int16_t C[N]; int32_t g_sum; uint32_t g_cs;
int main(void) {
  /* KERNEL BEGIN */
  int32_t s = 0;
  for (int i = 0; i < N; i++) { int16_t v = (int16_t)(A[i] * 3 + B[i]); C[i] = v; s += v; }
  /* KERNEL END */
  g_sum = s; uint32_t t = 0; for (int i = 0; i < N; i++) t = t * 31u + (uint16_t)C[i]; g_cs = t ^ (uint32_t)s; return 0; }
