#include <stdint.h>

#define N 512
int16_t A[N];
int16_t B[N];
int16_t C[N]; uint32_t g_cs;
int main(void) {
  /* KERNEL BEGIN */
  for (int i = 0; i < N; i++) C[i] = (int16_t)(A[i] + B[i] * 3 - (A[i] & B[i]));
  /* KERNEL END */
  uint32_t s = 0; for (int i = 0; i < N; i++) s = s * 31u + (uint16_t)C[i]; g_cs = s; return 0; }
