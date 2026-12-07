#include <stdint.h>

#define N 800
int16_t A[N];
int32_t g_max, g_cnt; uint32_t g_cs;
int main(void) {
  /* KERNEL BEGIN */
  int32_t mx = -32768, cnt = 0;
  for (int i = 0; i < N; i++) { int32_t v = A[i]; if (v > mx) mx = v; if (v > 5000) cnt++; else if (v < -5000) cnt += 2; }
  /* KERNEL END */
  g_max = mx; g_cnt = cnt; g_cs = (uint32_t)mx * 31u + (uint32_t)cnt; return 0; }
