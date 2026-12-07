#include <stdint.h>

#define N 512
uint8_t Bt[N];
uint64_t g_acc; uint32_t g_cs;
int main(void) {
  /* KERNEL BEGIN */
  uint64_t acc = 0;
  for (int k = 0; k < N / 8; k++) { uint64_t x = 0; for (int d = 0; d < 8; d++) x = x << 8 | Bt[8 * k + d]; acc += x >> 3; }
  /* KERNEL END */
  g_acc = acc; g_cs = (uint32_t)(acc ^ (acc >> 32)); return 0; }
