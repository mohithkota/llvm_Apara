// 1-D convolution of int16 signal with a 7-tap int8 kernel, int32 output; signal length from a global.
#include <stdint.h>
#define MAXN 300
#define T 7
int16_t x[MAXN]; int8_t h[T]; int32_t y[MAXN];
int g_n;
int32_t g_checksum;
int main(void) {
  /* KERNEL BEGIN */
  g_n = 283;
  for (int i = 0; i < MAXN; i++) x[i] = (int16_t)((i * 211 + 3) % 2001 - 1000);
  for (int t = 0; t < T; t++) h[t] = (int8_t)(t * 5 - 12);
  
#pragma clang loop unroll_count(4)
for (int i = 0; i + T <= g_n; i++) { int32_t s = 0; for (int t = 0; t < T; t++) s += x[i + t] * h[t]; y[i] = s; }
  /*CP y[100] += 1;*/
  int bad = 0;
  for (int t = 0; t < T; t++) for (int i = 0; i + T <= g_n; i++) {
    static int32_t acc[MAXN];
    if (t == 0) acc[i] = 0;
    acc[i] += (int32_t)h[t] * x[t + i];
    if (t == T - 1 && acc[i] != y[i]) bad = 1;
  }
  for (int i = 0; i + T <= g_n; i++) g_checksum ^= y[i];
  /* KERNEL END */
  return bad ? 1 : 0;
}
