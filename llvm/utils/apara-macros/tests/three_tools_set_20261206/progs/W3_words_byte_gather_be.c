#include <stdint.h>

#define N 512
uint8_t Bt[N];
uint64_t Wd[N / 8]; uint32_t g_cs;
int main(void) {
  /* KERNEL BEGIN */
  for (int k = 0; k < N / 8; k++) { uint64_t x = 0; for (int d = 0; d < 8; d++) x = x << 8 | Bt[8 * k + d]; Wd[k] = x; }
  /* KERNEL END */
  uint32_t s = 0; for (int k = 0; k < N / 8; k++) s = s * 31u + (uint32_t)(Wd[k] >> 17); g_cs = s; return 0; }
