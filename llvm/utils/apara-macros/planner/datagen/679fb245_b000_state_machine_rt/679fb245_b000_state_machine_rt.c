// BASELINE: run() and check() inlined by hand into main (kernel markers added). Original: see .orig.c
#include <stdint.h>
#define MW 64
int g_n;
int8_t g_in[MW]; int32_t g_out[MW], g_ref[MW]; int32_t g_checksum;
int main(void) {
  /* KERNEL BEGIN */
  for (int i = 0; i < MW; i++) g_in[i] = (int8_t)((i * 37 + 11) % 23 - 11);
  static const int sz[7] = {0, 1, 2, 3, 7, 25, 64};
  for (int t = 0; t < 7; t++) { g_n = sz[t];
    { int32_t s = 0, prev = 0;
      for (int x = 0; x < g_n; x++) {
        if (x == 0 || x == g_n - 1) s = g_in[x] * 4 + s / 2;
        else s = (s * 3 + g_in[x]) / 4;
        g_out[x] = s + prev;
        prev = g_in[x];
      } }
    { int32_t s = 0, prev = 0; int bad = 0;
      for (int i = 0; i < g_n; i++) g_ref[i] = 0;
      if (g_n >= 1) { s = g_in[0] * 4; g_ref[0] = s; prev = g_in[0]; }
      int x = 1;
      while (x < g_n - 1) { s = (s * 3 + g_in[x]) / 4; g_ref[x] = s + prev; prev = g_in[x]; x++; }
      if (g_n >= 2) { s = g_in[g_n - 1] * 4 + s / 2; g_ref[g_n - 1] = s + prev; }
      for (int i = 0; i < g_n; i++) { if (g_ref[i] != g_out[i]) bad = 1;
        g_checksum = (int32_t)((uint32_t)g_checksum * 31u + (uint32_t)g_out[i]); }
      if (bad) return t + 1; }
  }
  /* KERNEL END */
  return 0;
}
