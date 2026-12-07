#include <stdint.h>

#define N 512
int8_t A[N];
int8_t B[N];
int32_t g_dot; uint32_t g_cs;
int main(void) {
  /* KERNEL BEGIN */
  int32_t s = 0; for (int i = 0; i < N; i++) s += A[i] * B[i];
  /* KERNEL END */
  g_dot = s; g_cs = (uint32_t)s * 2654435761u; return 0; }
