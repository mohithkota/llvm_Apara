// fnv template. switches: FUSE2 (h and g chains interleaved in one loop), FUSEI (init loop fused too: byte computed in registers, stored once),
// WORD (bytes taken from ld_be64 word + $slice, 8 per word), UNR8 (unroll_count 8 on the rolled loop), FULL (unroll(full)), DEDUP (g = h, loop-level CSE)
#include <apara_c.h>
#include <stdint.h>
#define MIX(c, v) c = (int32_t)((uint32_t)(c) * 31u + (uint32_t)(v))
#define N 200
uint8_t buf[N];
uint32_t g_h1, g_h2;
int32_t g_checksum;
#if defined(FULL)
#define UP _Pragma("clang loop unroll(full)")
#elif defined(UNR8)
#define UP _Pragma("clang loop unroll_count(8)")
#else
#define UP
#endif
#define BY(w, k) ((uint32_t)ap_slice((w), 63 - 8 * (k), 56 - 8 * (k)))
#define ST(k) { uint32_t b = BY(w, k); h ^= b; h *= 16777619u; g ^= b; g *= 16777619u; }
int main(void) {
  /* KERNEL BEGIN */
#ifdef FUSEI
  uint32_t h = 2166136261u, g = 2166136261u;
  UP
  for (int i = 0; i < N; i++) { uint8_t b = (uint8_t)(i * 73 + (i >> 2)); buf[i] = b; h ^= b; h *= 16777619u; g ^= b; g *= 16777619u; }
  g_h1 = h; g_h2 = g;
#else
  for (int i = 0; i < N; i++) buf[i] = (uint8_t)(i * 73 + (i >> 2));
#ifdef FUSE2
  uint32_t h = 2166136261u, g = 2166136261u;
#ifdef WORD
  for (int i = 0; i < N; i += 8) { ap_word w = ap_ld_be64(&buf[i]); ST(0) ST(1) ST(2) ST(3) ST(4) ST(5) ST(6) ST(7) }
#else
  UP
  for (int i = 0; i < N; i++) { uint32_t b = buf[i]; h ^= b; h *= 16777619u; g ^= b; g *= 16777619u; }
#endif
  g_h1 = h; g_h2 = g;
#else
  uint32_t h = 2166136261u;
  UP
  for (int i = 0; i < N; i++) { h ^= buf[i]; h *= 16777619u; }
  g_h1 = h;
#ifdef DEDUP
  uint32_t g = h;
#else
  uint32_t g = 2166136261u;
  int i = 0;
  while (i < N) {
    g ^= buf[i + 0]; g *= 16777619u;
    g ^= buf[i + 1]; g *= 16777619u;
    g ^= buf[i + 2]; g *= 16777619u;
    g ^= buf[i + 3]; g *= 16777619u;
    i += 4;
  }
#endif
  g_h2 = g;
#endif
#endif
  g_checksum = (int32_t)g_h1;
  /* KERNEL END */
  return g_h1 == g_h2 ? 0 : 1;
}
