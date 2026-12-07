#include <stdint.h>

#define N 1024
int32_t A[N];
int64_t g_sum; uint32_t g_cs;
int main(void) {
  /* KERNEL BEGIN */
  int64_t s = 0; for (int i = 0; i < N; i++) s += (int64_t)A[i] * (i & 7);
  /* KERNEL END */
  g_sum = s; g_cs = (uint32_t)(s ^ (s >> 32)); return 0; }
