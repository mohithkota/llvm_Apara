/* repro attempt (2026-12-06): local (stack) lookup tables built inside the kernel, read with data-dependent indexes.
   m022's agent reported "stack lookup tables gave wrong values"; this checks the shapes it described. gcc oracle (BE). */
#include <stdint.h>
#define N 64
#define UNROLL_PRAGMA _Pragma("clang loop unroll_count(4)")
#ifndef UNROLL_PRAGMA
#define UNROLL_PRAGMA
#endif
uint8_t g_in[N];
int32_t g_k; int32_t g_k; int32_t g_o1[N], g_o2[N], g_o3[N]; uint8_t g_o4[N]; int64_t g_o5[N];
int main(void) {
  /* g_in comes from memory (inputs.json): no compile-time folding */
  /* KERNEL BEGIN */
  int32_t m[10]; int32_t h[10]; int32_t K = g_k | 1; uint8_t t8[16]; int64_t t64[4];
  for (int c = 1; c < 10; c++) { m[c] = (K << 10) / c + 1; h[c] = (20 - c) & 15; }      /* reciprocal-style table */
  m[0] = 0; h[0] = 0;
  for (int k = 0; k < 16; k++) t8[k] = (uint8_t)(k * k + K);
  for (int k = 0; k < 4; k++) t64[k] = (int64_t)(0x0102030405060708ULL * (uint64_t)(k + K));   /* unsigned: no overflow UB */
  UNROLL_PRAGMA
  for (int i = 0; i < N; i++) {
    int c = 1 + g_in[i] % 9;                     /* 1..9, data dependent */
    g_o1[i] = (int32_t)(((int64_t)g_in[i] * m[c]) >> h[c]);
    g_o2[i] = m[(g_in[i] >> 4) % 10];
    g_o3[i] = h[c] + m[9 - (c % 9)];
    g_o4[i] = t8[g_in[i] & 15];
    g_o5[i] = t64[g_in[i] & 3];
  }
  /* KERNEL END */
  return 0;
}
