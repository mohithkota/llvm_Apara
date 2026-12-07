#include <stdint.h>

#define N 400
int32_t A[N];
int32_t S[N];
int32_t R[N]; uint32_t g_cs;
int main(void) {
  /* KERNEL BEGIN */
  for (int i = 0; i < N; i++) { int32_t s = S[i] & 15; R[i] = (A[i] >> s) / (int32_t)(1 + (s & 7)); }
  /* KERNEL END */
  uint32_t t = 0; for (int i = 0; i < N; i++) t = t * 31u + (uint32_t)R[i]; g_cs = t; return 0; }
