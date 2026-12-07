#include <stdint.h>

#define N 1024
uint32_t g_seed;
uint32_t Out[N]; uint32_t g_cs;
int main(void) {
  /* KERNEL BEGIN */
  uint32_t x = g_seed; for (int i = 0; i < N; i++) { x = x * 1103515245u + 12345u; Out[i] = x >> 16; }
  /* KERNEL END */
  uint32_t s = 0; for (int i = 0; i < N; i++) s = s * 31u + Out[i]; g_cs = s; return 0; }
