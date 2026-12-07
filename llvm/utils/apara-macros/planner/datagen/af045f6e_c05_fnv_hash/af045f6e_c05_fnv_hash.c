// FNV-1a over a 200-byte buffer (uint32): straight loop vs a 4-way unrolled while loop.
#include <stdint.h>
#define MIX(c, v) c = (int32_t)((uint32_t)(c) * 31u + (uint32_t)(v))
#define N 200
uint8_t buf[N];
uint32_t g_h1, g_h2;
int32_t g_checksum;
int main(void) {
  /* KERNEL BEGIN */
  for (int i = 0; i < N; i++) buf[i] = (uint8_t)(i * 73 + (i >> 2));
  uint32_t h = 2166136261u;
  for (int i = 0; i < N; i++) { h ^= buf[i]; h *= 16777619u; }
  g_h1 = h;
  uint32_t g = 2166136261u;
  int i = 0;
  while (i < N) {
    g ^= buf[i + 0]; g *= 16777619u;
    g ^= buf[i + 1]; g *= 16777619u;
    g ^= buf[i + 2]; g *= 16777619u;
    g ^= buf[i + 3]; g *= 16777619u;
    i += 4;
  }
  g_h2 = g;
  g_checksum = (int32_t)g_h1;
  /* KERNEL END */
  return g_h1 == g_h2 ? 0 : 1;
}
