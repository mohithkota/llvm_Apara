// batchnorm template. switches: CMOV (/256 and clamps via $cmov), CSR (checksum reassociated, independent products), SHARE (ref pass folded into apply:
// (in-mean)*m+beta*256 == in*fm+fb exactly, so one value feeds out and ref), WIDE (in bytes via ld_be32 + $slice), DOTW (per-channel word pack(fm,fb) + $dot_vi32 of pack(in,1) -> in*fm+fb)
#include <apara_c.h>
#include <stdint.h>
#define PIX 36
#define CH 12
int8_t in[PIX * CH];
int16_t gamma_[CH];
int16_t beta_[CH];
int16_t mean_[CH];
uint16_t var_[CH];
int32_t fm[CH];
int32_t fb[CH];
int8_t out[PIX * CH];
int8_t ref[PIX * CH];
int32_t g_checksum;
#ifdef CMOV
#define DIV256(t) ((int32_t)(((t) + (int32_t)ap_cmov_lt_i32((t), 255, 0)) >> 8))
static inline int32_t CLAMP(int32_t v) { int32_t a = (int32_t)ap_cmov_gt_i32(v - 127, 127, v); return (int32_t)ap_cmov_lt_i32(a + 128, -128, a); }
#else
#define DIV256(t) ((t) / 256)
static inline int32_t CLAMP(int32_t v) { return v > 127 ? 127 : (v < -128 ? -128 : v); }
#endif
#define B8(w, k) ((int32_t)(int8_t)ap_slice((w), 31 - 8 * (k), 24 - 8 * (k)))
int main(void) {
  /* KERNEL BEGIN */
  for (int i = 0; i < PIX * CH; i++) in[i] = (int8_t)((i * 59 + 17) % 255 - 127);
  for (int c = 0; c < CH; c++) {
    gamma_[c] = (int16_t)((c * 23) % 61 - 20);
    beta_[c] = (int16_t)((c * 17) % 51 - 25);
    mean_[c] = (int16_t)((c * 29) % 41 - 20);
    var_[c] = (uint16_t)(1 + (c * 13) % 30);
  }
  for (int c = 0; c < CH; c++) {
    fm[c] = gamma_[c] * 256 / (var_[c] + 1);
    fb[c] = beta_[c] * 256 - mean_[c] * fm[c];
  }
#ifdef DOTW
#define W(c) ap_word w##c = ap_pack_64_32(fm[c], fb[c]);
  W(0) W(1) W(2) W(3) W(4) W(5) W(6) W(7) W(8) W(9) W(10) W(11)
#define E(c, wd, k) { int32_t xv = B8(wd, k); int32_t t = (int32_t)ap_dot_vi32(ap_pack_64_32(xv, 1), w##c); int32_t v = CLAMP(DIV256(t)); out[p * CH + c] = (int8_t)v; ref[p * CH + c] = (int8_t)v; }
  for (int p = 0; p < PIX; p++) {
    ap_word a0 = ap_ld_be32(&in[p * CH]), a1 = ap_ld_be32(&in[p * CH + 4]), a2 = ap_ld_be32(&in[p * CH + 8]);
    E(0, a0, 0) E(1, a0, 1) E(2, a0, 2) E(3, a0, 3) E(4, a1, 0) E(5, a1, 1) E(6, a1, 2) E(7, a1, 3) E(8, a2, 0) E(9, a2, 1) E(10, a2, 2) E(11, a2, 3)
  }
#else
#ifdef WIDE
  for (int p = 0; p < PIX; p++) {
    ap_word a0 = ap_ld_be32(&in[p * CH]), a1 = ap_ld_be32(&in[p * CH + 4]), a2 = ap_ld_be32(&in[p * CH + 8]);
#define F(c, wd, k) { int32_t v = CLAMP(DIV256(B8(wd, k) * fm[c] + fb[c])); out[p * CH + c] = (int8_t)v;  SREF(p * CH + c) }
#ifdef SHARE
#define SREF(i) ref[i] = (int8_t)v;
#else
#define SREF(i)
#endif
    F(0, a0, 0) F(1, a0, 1) F(2, a0, 2) F(3, a0, 3) F(4, a1, 0) F(5, a1, 1) F(6, a1, 2) F(7, a1, 3) F(8, a2, 0) F(9, a2, 1) F(10, a2, 2) F(11, a2, 3)
  }
#else
  for (int p = 0; p < PIX; p++)
#ifdef UNRC
    _Pragma("clang loop unroll(full)")
#endif
    for (int c = 0; c < CH; c++) {
      int32_t v = CLAMP(DIV256(in[p * CH + c] * fm[c] + fb[c]));
      out[p * CH + c] = (int8_t)v;
#ifdef SHARE
      ref[p * CH + c] = (int8_t)v;
#endif
    }
#endif
#endif
#if !defined(SHARE) && !defined(DOTW)
  for (int c = 0; c < CH; c++) {
    int32_t m = (int32_t)gamma_[c] * 256 / ((int32_t)var_[c] + 1);
    for (int p = 0; p < PIX; p++) {
      int32_t v = DIV256((in[p * CH + c] - mean_[c]) * m + beta_[c] * 256);
      ref[p * CH + c] = (int8_t)CLAMP(v);
    }
  }
#endif
  /* compare */
  int bad = 0;
  uint32_t cs = 0;
#ifdef CSR
  /* cs after 12 elements of a pixel: cs*31^12 + sum out[k]*31^(11-k)  (uint32 wrap), independent products */
#define PW5 887503681u
#define PW6 1742810335u
#define PW7 2487512833u
#define PW8 4098453791u
#define PW9 2498015937u
#define PW10 129082719u
#define PW11 4001564289u
  for (int p = 0; p < PIX; p++) {
    const int8_t *o = &out[p * CH]; const int8_t *r = &ref[p * CH];
    bad |= (o[0] != r[0]) | (o[1] != r[1]) | (o[2] != r[2]) | (o[3] != r[3]) | (o[4] != r[4]) | (o[5] != r[5]) | (o[6] != r[6]) | (o[7] != r[7]) | (o[8] != r[8]) | (o[9] != r[9]) | (o[10] != r[10]) | (o[11] != r[11]);
    uint32_t s = (uint32_t)o[11] + (uint32_t)o[10] * 31u + (uint32_t)o[9] * 961u + (uint32_t)o[8] * 29791u + (uint32_t)o[7] * 923521u + (uint32_t)o[6] * 28629151u
      + (uint32_t)o[5] * PW5 + (uint32_t)o[4] * PW6 + (uint32_t)o[3] * PW7 + (uint32_t)o[2] * PW8 + (uint32_t)o[1] * PW9 + (uint32_t)o[0] * PW10;
    cs = cs * PW11 + s;
  }
#else
  for (int i = 0; i < PIX * CH; i++) {
    if (out[i] != ref[i]) bad = 1;
    cs = cs * 31u + (uint32_t)out[i];
  }
#endif
  g_checksum = (int32_t)cs;
  /* KERNEL END */
  return bad ? 1 : 0;
}
