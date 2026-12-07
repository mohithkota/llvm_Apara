// state machine template. switches: PEEL (first/interior/last split), CMOV (signed /4 via $cmov), WIDE (ld_be64 word of inputs + $slice lanes),
// FUSE (run and reference recurrences interleaved in one loop), UNR (interior unrolled x4 with independent in-loads)
#include <apara_c.h>
#include <stdint.h>
#define MW 64
int g_n;
int8_t g_in[MW]; int32_t g_out[MW], g_ref[MW]; int32_t g_checksum;
#ifdef CMOV
#define DIV4(t) ((int32_t)(((t) + (int32_t)ap_cmov_lt_i32((t), 3, 0)) >> 2))
#define DIV2(t) ((int32_t)(((t) + (int32_t)ap_cmov_lt_i32((t), 1, 0)) >> 1))
#else
#define DIV4(t) ((t) / 4)
#define DIV2(t) ((t) / 2)
#endif
#ifdef WIDE
#define IN8(w, i) ((int32_t)(int8_t)ap_slice((w), 63 - 8 * (i), 56 - 8 * (i)))
#define STEP(k) { int32_t a = IN8(w, k); s = DIV4(s * 3 + a); g_out[x + k] = s + prev; prev = a; }
#endif
int main(void) {
  /* KERNEL BEGIN */
  for (int i = 0; i < MW; i++) g_in[i] = (int8_t)((i * 37 + 11) % 23 - 11);
  static const int sz[7] = {0, 1, 2, 3, 7, 25, 64};
  for (int t = 0; t < 7; t++) { int n = sz[t]; g_n = n;
#ifdef PEEL
    { int32_t s = 0, prev = 0;
      if (n >= 1) { int32_t a = g_in[0]; s = a * 4; g_out[0] = s; prev = a; }
#ifdef FUSE
      /* run and ref recurrences interleaved (two independent chains, same inputs loaded once) */
      for (int i = 0; i < n; i++) g_ref[i] = 0;
      { int32_t s2 = s, prev2 = prev; if (n >= 1) g_ref[0] = s2;
        int x = 1;
#ifdef UNR
        _Pragma("clang loop unroll_count(4)")
#endif
        for (; x < n - 1; x++) { int32_t a = g_in[x]; s = DIV4(s * 3 + a); s2 = DIV4(s2 * 3 + a); g_out[x] = s + prev; g_ref[x] = s2 + prev2; prev = a; prev2 = a; }
        if (n >= 2) { int32_t a = g_in[n - 1]; s2 = a * 4 + DIV2(s2); g_ref[n - 1] = s2 + prev2; } }
#else
      int x = 1;
#ifdef WIDE
      for (; x < n - 1 && x < 8; x++) { int32_t a = g_in[x]; s = DIV4(s * 3 + a); g_out[x] = s + prev; prev = a; }
      for (; x + 8 <= n - 1 + 0 && (x & 7) == 0; x += 8) { ap_word w = ap_ld_be64(&g_in[x]);
        STEP(0) STEP(1) STEP(2) STEP(3) STEP(4) STEP(5) STEP(6) STEP(7) }
      for (; x < n - 1; x++) { int32_t a = g_in[x]; s = DIV4(s * 3 + a); g_out[x] = s + prev; prev = a; }
#else
      for (; x < n - 1; x++) { int32_t a = g_in[x]; s = DIV4(s * 3 + a); g_out[x] = s + prev; prev = a; }
#endif
#endif
      if (n >= 2) { int32_t a = g_in[n - 1]; s = a * 4 + DIV2(s); g_out[n - 1] = s + prev; }
    }
#else
    { int32_t s = 0, prev = 0;
      for (int x = 0; x < n; x++) {
        if (x == 0 || x == n - 1) s = g_in[x] * 4 + DIV2(s);
        else s = DIV4(s * 3 + g_in[x]);
        g_out[x] = s + prev;
        prev = g_in[x];
      } }
#endif
    { int32_t s = 0, prev = 0; int bad = 0;
#ifndef FUSE
      for (int i = 0; i < n; i++) g_ref[i] = 0;
      if (n >= 1) { s = g_in[0] * 4; g_ref[0] = s; prev = g_in[0]; }
      int x = 1;
      while (x < n - 1) { s = DIV4(s * 3 + g_in[x]); g_ref[x] = s + prev; prev = g_in[x]; x++; }
      if (n >= 2) { s = g_in[n - 1] * 4 + DIV2(s); g_ref[n - 1] = s + prev; }
#endif
      for (int i = 0; i < n; i++) { if (g_ref[i] != g_out[i]) bad = 1;
        g_checksum = (int32_t)((uint32_t)g_checksum * 31u + (uint32_t)g_out[i]); }
      if (bad) return t + 1; }
  }
  /* KERNEL END */
  return 0;
}
