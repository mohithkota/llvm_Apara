// conv1d template. switches: UNROLLT (full unroll of tap loop), DOT (word windows x dot_vi16, 4 outputs per block),
// PACK32 (use $pack 64_32 for the half-word shift), SLICE (word load + slices, scalar mul), NOCHK (check loop untouched anyway)
#include <apara_c.h>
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
#if defined(DOT) || defined(SLICE)
  { int n = g_n; int outs = n - T + 1; int i = 0;
#ifdef DOT
    /* taps packed as four 16-bit lanes: H0 = h0..h3, H1 = h4..h6,0  (lane 0 = top) */
#define U16(k) ((unsigned long long)(uint16_t)(int16_t)h[k])
    ap_word H0 = (ap_word)((U16(0) << 48) | (U16(1) << 32) | (U16(2) << 16) | U16(3));
    ap_word H1 = (ap_word)((U16(4) << 48) | (U16(5) << 32) | (U16(6) << 16));
    ap_word A = ap_ld_be64(&x[0]), B = ap_ld_be64(&x[4]);
    for (; i + 4 <= outs; i += 4) {
      ap_word C = ap_ld_be64(&x[i + 8]);
      unsigned long long ua = (unsigned long long)A, ub = (unsigned long long)B, uc = (unsigned long long)C;
      ap_word a0 = A, b0 = B;
      ap_word a1 = (ap_word)((ua << 16) | (ub >> 48)), b1 = (ap_word)((ub << 16) | (uc >> 48));
#ifdef PACK32
      ap_word a2 = ap_pack_64_32(A, ap_slice(B, 63, 32)), b2 = ap_pack_64_32(B, ap_slice(C, 63, 32));
#else
      ap_word a2 = (ap_word)((ua << 32) | (ub >> 32)), b2 = (ap_word)((ub << 32) | (uc >> 32));
#endif
      ap_word a3 = (ap_word)((ua << 48) | (ub >> 16)), b3 = (ap_word)((ub << 48) | (uc >> 16));
      y[i + 0] = (int32_t)(ap_dot_vi16(a0, H0) + ap_dot_vi16(b0, H1));
      y[i + 1] = (int32_t)(ap_dot_vi16(a1, H0) + ap_dot_vi16(b1, H1));
      y[i + 2] = (int32_t)(ap_dot_vi16(a2, H0) + ap_dot_vi16(b2, H1));
      y[i + 3] = (int32_t)(ap_dot_vi16(a3, H0) + ap_dot_vi16(b3, H1));
      A = B; B = C;
    }
#else
    int32_t h0 = h[0], h1 = h[1], h2 = h[2], h3 = h[3], h4 = h[4], h5 = h[5], h6 = h[6];
    ap_word A = ap_ld_be64(&x[0]), B = ap_ld_be64(&x[4]);
    for (; i + 4 <= outs; i += 4) {
      ap_word C = ap_ld_be64(&x[i + 8]);
#define X(w, k) ((int32_t)(int16_t)ap_slice((w), 63 - 16 * (k), 48 - 16 * (k)))
      int32_t x0 = X(A, 0), x1 = X(A, 1), x2 = X(A, 2), x3 = X(A, 3), x4 = X(B, 0), x5 = X(B, 1), x6 = X(B, 2), x7 = X(B, 3),
              x8 = X(C, 0), x9 = X(C, 1), x10 = X(C, 2);
      y[i + 0] = x0 * h0 + x1 * h1 + x2 * h2 + x3 * h3 + x4 * h4 + x5 * h5 + x6 * h6;
      y[i + 1] = x1 * h0 + x2 * h1 + x3 * h2 + x4 * h3 + x5 * h4 + x6 * h5 + x7 * h6;
      y[i + 2] = x2 * h0 + x3 * h1 + x4 * h2 + x5 * h3 + x6 * h4 + x7 * h5 + x8 * h6;
      y[i + 3] = x3 * h0 + x4 * h1 + x5 * h2 + x6 * h3 + x7 * h4 + x8 * h5 + x9 * h6;
      A = B; B = C;
    }
#endif
    for (; i < outs; i++) { int32_t s = 0; for (int t = 0; t < T; t++) s += x[i + t] * h[t]; y[i] = s; }
  }
#else
#ifdef UNROLLT
#pragma clang loop unroll_count(4)
  for (int i = 0; i + T <= g_n; i++) { int32_t s = 0;
    _Pragma("clang loop unroll(full)") for (int t = 0; t < T; t++) s += x[i + t] * h[t]; y[i] = s; }
#else
#pragma clang loop unroll_count(4)
  for (int i = 0; i + T <= g_n; i++) { int32_t s = 0; for (int t = 0; t < T; t++) s += x[i + t] * h[t]; y[i] = s; }
#endif
#endif
  /*CP y[100] += 1;*/
  int bad = 0;
  static int32_t acc[MAXN];
#define CHK(idx, v) { acc[idx] = (v); }
#if defined(CHKDOT)
  { int n = g_n; int outs = n - T + 1; int i = 0;
#undef U16
#define U16(k) ((unsigned long long)(uint16_t)(int16_t)h[k])
    ap_word H0 = (ap_word)((U16(0) << 48) | (U16(1) << 32) | (U16(2) << 16) | U16(3));
    ap_word H1 = (ap_word)((U16(4) << 48) | (U16(5) << 32) | (U16(6) << 16));
    ap_word A = ap_ld_be64(&x[0]), B = ap_ld_be64(&x[4]);
    for (; i + 4 <= outs; i += 4) {
      ap_word C = ap_ld_be64(&x[i + 8]);
      unsigned long long ua = (unsigned long long)A, ub = (unsigned long long)B, uc = (unsigned long long)C;
      ap_word a0 = A, b0 = B;
      ap_word a1 = (ap_word)((ua << 16) | (ub >> 48)), b1 = (ap_word)((ub << 16) | (uc >> 48));
#ifdef PACK32
      ap_word a2 = ap_pack_64_32(A, ap_slice(B, 63, 32)), b2 = ap_pack_64_32(B, ap_slice(C, 63, 32));
#else
      ap_word a2 = (ap_word)((ua << 32) | (ub >> 32)), b2 = (ap_word)((ub << 32) | (uc >> 32));
#endif
      ap_word a3 = (ap_word)((ua << 48) | (ub >> 16)), b3 = (ap_word)((ub << 48) | (uc >> 16));
      CHK(i + 0, (int32_t)(ap_dot_vi16(a0, H0) + ap_dot_vi16(b0, H1)));
      CHK(i + 1, (int32_t)(ap_dot_vi16(a1, H0) + ap_dot_vi16(b1, H1)));
      CHK(i + 2, (int32_t)(ap_dot_vi16(a2, H0) + ap_dot_vi16(b2, H1)));
      CHK(i + 3, (int32_t)(ap_dot_vi16(a3, H0) + ap_dot_vi16(b3, H1)));
      A = B; B = C;
    }
    for (; i < outs; i++) { int32_t s = 0; for (int t = 0; t < T; t++) s += x[i + t] * h[t]; CHK(i, s); }
  }
#elif defined(CHKI)
  for (int i = 0; i + T <= g_n; i++) { int32_t s = 0;
    _Pragma("clang loop unroll(full)") for (int t = 0; t < T; t++) s += (int32_t)h[t] * x[t + i];
    CHK(i, s); }
#endif
#if defined(CHKDOT) || defined(CHKI)
  for (int i = 0; i + T <= g_n; i++) if (acc[i] != y[i]) bad = 1;
#else
  for (int t = 0; t < T; t++) for (int i = 0; i + T <= g_n; i++) {

    if (t == 0) acc[i] = 0;
    acc[i] += (int32_t)h[t] * x[t + i];
    if (t == T - 1 && acc[i] != y[i]) bad = 1;
  }
#endif
  for (int i = 0; i + T <= g_n; i++) g_checksum ^= y[i];
  /* KERNEL END */
  return bad ? 1 : 0;
}
