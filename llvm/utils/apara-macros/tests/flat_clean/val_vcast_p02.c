#include <apara_c.h>
static inline ap_word cn_i4(ap_word v) { return (ap_word)((long long)((unsigned long long)v << 60) >> 60); }
static inline ap_word cn_i8(ap_word v) { return (ap_word)((long long)((unsigned long long)v << 56) >> 56); }
static inline ap_word cn_i16(ap_word v) { return (ap_word)((long long)((unsigned long long)v << 48) >> 48); }
static inline ap_word cn_i32(ap_word v) { return (ap_word)((long long)((unsigned long long)v << 32) >> 32); }
static inline ap_word cn_u4(ap_word v) { return (ap_word)((unsigned long long)v & 0xfULL); }
static inline ap_word cn_u8(ap_word v) { return (ap_word)((unsigned long long)v & 0xffULL); }
static inline ap_word cn_u16(ap_word v) { return (ap_word)((unsigned long long)v & 0xffffULL); }
static inline ap_word cn_u32(ap_word v) { return (ap_word)((unsigned long long)v & 0xffffffffULL); }
ap_word A[8], B[8], BD[8], BS[8];
ap_word F4[8], F8[8], F16[8], F32[8], F64[8], G4[8], G8[8], G16[8], G32[8], G64[8];
static void val_inputs(void) {
  static const unsigned long long a[8] = {0x0ULL, 0x1ULL, 0xffffffffffffffffULL, 0x7fULL, 0x80ULL, 0x0123456789abcdefULL,
                                          0xfedcba9876543210ULL, 0x8000000000000001ULL};
  static const unsigned long long b[8] = {0x5ULL, 0xfffffffffffffff3ULL, 0x3ULL, 0x7fffULL, 0xff80ULL, 0x00000000ffff0001ULL,
                                          0x13579bdf2468ace0ULL, 0x2ULL};
  static const long long bd[8] = {3, -7, 5, 1, 2, -3, 11, 13};
  static const long long bs[8] = {0, 1, 2, 3, 5, 6, 7, 4};
  static const unsigned long long f4[8] = {0x2, 0x4, 0x3, 0xa, 0x5, 0x1, 0x6, 0x7};
  static const unsigned long long g4[8] = {0x2, 0x1, 0x4, 0x2, 0x9, 0x3, 0x1, 0xc};
  static const unsigned long long f8[8] = {0x38, 0x40, 0x3c, 0xb8, 0x44, 0x30, 0x01, 0x77};
  static const unsigned long long g8[8] = {0x30, 0x38, 0x40, 0x44, 0xb0, 0x3c, 0x01, 0x38};
  static const unsigned long long f16[8] = {0x3c00, 0x4000, 0x3e00, 0xbc00, 0x4200, 0x3800, 0x0001, 0x7bff};
  static const unsigned long long g16[8] = {0x3800, 0x3c00, 0x4000, 0x4200, 0xb800, 0x3e00, 0x0001, 0x3c00};
  static const unsigned long long f32[8] = {0x3f800000, 0x40000000, 0x3fc00000, 0xbf800000, 0x40400000, 0x3f000000, 0x3eaaaaab, 0x7f7fffff};
  static const unsigned long long g32[8] = {0x3f000000, 0x3f800000, 0x40000000, 0x40400000, 0xbf000000, 0x3fc00000, 0x40490fdb, 0x3f800000};
  static const unsigned long long f64[8] = {0x3ff0000000000000ULL, 0x4000000000000000ULL, 0x3ff8000000000000ULL, 0xbff0000000000000ULL,
                                            0x4008000000000000ULL, 0x3fe0000000000000ULL, 0x3fd5555555555555ULL, 0x400921fb54442d18ULL};
  static const unsigned long long g64[8] = {0x3fe0000000000000ULL, 0x3ff0000000000000ULL, 0x4000000000000000ULL, 0x4008000000000000ULL,
                                            0xbfe0000000000000ULL, 0x3ff8000000000000ULL, 0x4005bf0a8b145769ULL, 0x3ff0000000000000ULL};
  for (int i = 0; i < 8; i++) {
    A[i] = (ap_word)a[i]; B[i] = (ap_word)b[i]; BD[i] = bd[i]; BS[i] = bs[i];
    F4[i] = (ap_word)f4[i]; F8[i] = (ap_word)f8[i]; F16[i] = (ap_word)f16[i]; F32[i] = (ap_word)f32[i]; F64[i] = (ap_word)f64[i];
    G4[i] = (ap_word)g4[i]; G8[i] = (ap_word)g8[i]; G16[i] = (ap_word)g16[i]; G32[i] = (ap_word)g32[i]; G64[i] = (ap_word)g64[i];
  }
}
ap_word VF4[8], VF8[8], VF16[8], VF32[8];
static ap_word lanes(const ap_word *src, int n, int i) {
  unsigned long long w = 0;
  for (int k = 0; k < 64 / n; k++) w = (w << n) | ((unsigned long long)src[(i + k) % 8] & ((1ULL << n) - 1));
  return (ap_word)w;
}
ap_word r_vcast_vi4_from_vi4[8]; ap_word r_vcast_vi8_from_vi8[8]; ap_word r_vcast_vi16_from_vi16[8]; ap_word r_vcast_vi32_from_vi32[8]; ap_word r_vcast_vi4_from_vu4[8]; ap_word r_vcast_vi8_from_vu8[8]; ap_word r_vcast_vi16_from_vu16[8]; ap_word r_vcast_vi32_from_vu32[8]; ap_word r_vcast_vi4_from_vf4[8]; ap_word r_vcast_vi8_from_vf8[8]; ap_word r_vcast_vi16_from_vf16[8]; ap_word r_vcast_vi32_from_vf32[8]; ap_word r_vcast_vu4_from_vi4[8]; ap_word r_vcast_vu8_from_vi8[8]; ap_word r_vcast_vu16_from_vi16[8]; ap_word r_vcast_vu32_from_vi32[8]; ap_word r_vcast_vu4_from_vu4[8]; ap_word r_vcast_vu8_from_vu8[8]; ap_word r_vcast_vu16_from_vu16[8]; ap_word r_vcast_vu32_from_vu32[8]; ap_word r_vcast_vu4_from_vf4[8]; ap_word r_vcast_vu8_from_vf8[8]; ap_word r_vcast_vu16_from_vf16[8]; ap_word r_vcast_vu32_from_vf32[8]; ap_word r_vcast_vf4_from_vi4[8]; ap_word r_vcast_vf8_from_vi8[8]; ap_word r_vcast_vf16_from_vi16[8]; ap_word r_vcast_vf32_from_vi32[8]; ap_word r_vcast_vf4_from_vu4[8]; ap_word r_vcast_vf8_from_vu8[8]; ap_word r_vcast_vf16_from_vu16[8]; ap_word r_vcast_vf32_from_vu32[8]; ap_word r_vcast_vf4_from_vf4[8]; ap_word r_vcast_vf8_from_vf8[8]; ap_word r_vcast_vf16_from_vf16[8]; ap_word r_vcast_vf32_from_vf32[8]; ap_word r_vcast_vi8_from_vi4[2 * 8]; ap_word r_vcast_vi16_from_vi8[2 * 8]; ap_word r_vcast_vi32_from_vi16[2 * 8]; ap_word r_vcast_vi8_from_vu4[2 * 8]; ap_word r_vcast_vi16_from_vu8[2 * 8]; ap_word r_vcast_vi32_from_vu16[2 * 8]; ap_word r_vcast_vi8_from_vf4[2 * 8]; ap_word r_vcast_vi16_from_vf8[2 * 8]; ap_word r_vcast_vi32_from_vf16[2 * 8]; ap_word r_vcast_vu8_from_vi4[2 * 8]; ap_word r_vcast_vu16_from_vi8[2 * 8]; ap_word r_vcast_vu32_from_vi16[2 * 8]; ap_word r_vcast_vu8_from_vu4[2 * 8]; ap_word r_vcast_vu16_from_vu8[2 * 8]; ap_word r_vcast_vu32_from_vu16[2 * 8]; ap_word r_vcast_vu8_from_vf4[2 * 8]; ap_word r_vcast_vu16_from_vf8[2 * 8]; ap_word r_vcast_vu32_from_vf16[2 * 8]; ap_word r_vcast_vf8_from_vi4[2 * 8]; ap_word r_vcast_vf16_from_vi8[2 * 8]; ap_word r_vcast_vf32_from_vi16[2 * 8]; ap_word r_vcast_vf8_from_vu4[2 * 8]; ap_word r_vcast_vf16_from_vu8[2 * 8]; ap_word r_vcast_vf32_from_vu16[2 * 8]; ap_word r_vcast_vf8_from_vf4[2 * 8]; ap_word r_vcast_vf16_from_vf8[2 * 8]; ap_word r_vcast_vf32_from_vf16[2 * 8]; ap_word r_vcast_vi4_from_vi8[8]; ap_word r_vcast_vi8_from_vi16[8]; ap_word r_vcast_vi16_from_vi32[8]; ap_word r_vcast_vi4_from_vu8[8]; ap_word r_vcast_vi8_from_vu16[8]; ap_word r_vcast_vi16_from_vu32[8]; ap_word r_vcast_vi4_from_vf8[8]; ap_word r_vcast_vi8_from_vf16[8]; ap_word r_vcast_vi16_from_vf32[8]; ap_word r_vcast_vu4_from_vi8[8]; ap_word r_vcast_vu8_from_vi16[8]; ap_word r_vcast_vu16_from_vi32[8]; ap_word r_vcast_vu4_from_vu8[8]; ap_word r_vcast_vu8_from_vu16[8]; ap_word r_vcast_vu16_from_vu32[8]; ap_word r_vcast_vu4_from_vf8[8]; ap_word r_vcast_vu8_from_vf16[8]; ap_word r_vcast_vu16_from_vf32[8]; ap_word r_vcast_vf4_from_vi8[8]; ap_word r_vcast_vf8_from_vi16[8]; ap_word r_vcast_vf16_from_vi32[8]; ap_word r_vcast_vf4_from_vu8[8]; ap_word r_vcast_vf8_from_vu16[8]; ap_word r_vcast_vf16_from_vu32[8]; ap_word r_vcast_vf4_from_vf8[8]; ap_word r_vcast_vf8_from_vf16[8]; ap_word r_vcast_vf16_from_vf32[8];
int main(void) {
  val_inputs();
  for (int i = 0; i < 8; i++) { ap_u128 p = ap_vcast_vi8_from_vu4(A[i]); r_vcast_vi8_from_vu4[2 * i] = p[0]; r_vcast_vi8_from_vu4[2 * i + 1] = p[1]; }
  for (int i = 0; i < 8; i++) { ap_u128 p = ap_vcast_vi16_from_vu8(A[i]); r_vcast_vi16_from_vu8[2 * i] = p[0]; r_vcast_vi16_from_vu8[2 * i + 1] = p[1]; }
  for (int i = 0; i < 8; i++) { ap_u128 p = ap_vcast_vi32_from_vu16(A[i]); r_vcast_vi32_from_vu16[2 * i] = p[0]; r_vcast_vi32_from_vu16[2 * i + 1] = p[1]; }
  for (int i = 0; i < 8; i++) { ap_u128 p = ap_vcast_vi8_from_vf4(VF4[i]); r_vcast_vi8_from_vf4[2 * i] = p[0]; r_vcast_vi8_from_vf4[2 * i + 1] = p[1]; }
  for (int i = 0; i < 8; i++) { ap_u128 p = ap_vcast_vi16_from_vf8(VF8[i]); r_vcast_vi16_from_vf8[2 * i] = p[0]; r_vcast_vi16_from_vf8[2 * i + 1] = p[1]; }
  for (int i = 0; i < 8; i++) { ap_u128 p = ap_vcast_vi32_from_vf16(VF16[i]); r_vcast_vi32_from_vf16[2 * i] = p[0]; r_vcast_vi32_from_vf16[2 * i + 1] = p[1]; }
  for (int i = 0; i < 8; i++) { ap_u128 p = ap_vcast_vu8_from_vi4(A[i]); r_vcast_vu8_from_vi4[2 * i] = p[0]; r_vcast_vu8_from_vi4[2 * i + 1] = p[1]; }
  for (int i = 0; i < 8; i++) { ap_u128 p = ap_vcast_vu16_from_vi8(A[i]); r_vcast_vu16_from_vi8[2 * i] = p[0]; r_vcast_vu16_from_vi8[2 * i + 1] = p[1]; }
  for (int i = 0; i < 8; i++) { ap_u128 p = ap_vcast_vu32_from_vi16(A[i]); r_vcast_vu32_from_vi16[2 * i] = p[0]; r_vcast_vu32_from_vi16[2 * i + 1] = p[1]; }
  for (int i = 0; i < 8; i++) { ap_u128 p = ap_vcast_vu8_from_vu4(A[i]); r_vcast_vu8_from_vu4[2 * i] = p[0]; r_vcast_vu8_from_vu4[2 * i + 1] = p[1]; }
  for (int i = 0; i < 8; i++) { ap_u128 p = ap_vcast_vu16_from_vu8(A[i]); r_vcast_vu16_from_vu8[2 * i] = p[0]; r_vcast_vu16_from_vu8[2 * i + 1] = p[1]; }
  for (int i = 0; i < 8; i++) { ap_u128 p = ap_vcast_vu32_from_vu16(A[i]); r_vcast_vu32_from_vu16[2 * i] = p[0]; r_vcast_vu32_from_vu16[2 * i + 1] = p[1]; }
  for (int i = 0; i < 8; i++) { ap_u128 p = ap_vcast_vu8_from_vf4(VF4[i]); r_vcast_vu8_from_vf4[2 * i] = p[0]; r_vcast_vu8_from_vf4[2 * i + 1] = p[1]; }
  for (int i = 0; i < 8; i++) { ap_u128 p = ap_vcast_vu16_from_vf8(VF8[i]); r_vcast_vu16_from_vf8[2 * i] = p[0]; r_vcast_vu16_from_vf8[2 * i + 1] = p[1]; }
  for (int i = 0; i < 8; i++) { ap_u128 p = ap_vcast_vu32_from_vf16(VF16[i]); r_vcast_vu32_from_vf16[2 * i] = p[0]; r_vcast_vu32_from_vf16[2 * i + 1] = p[1]; }
  for (int i = 0; i < 8; i++) { ap_u128 p = ap_vcast_vf8_from_vi4(A[i]); r_vcast_vf8_from_vi4[2 * i] = p[0]; r_vcast_vf8_from_vi4[2 * i + 1] = p[1]; }
  for (int i = 0; i < 8; i++) { ap_u128 p = ap_vcast_vf16_from_vi8(A[i]); r_vcast_vf16_from_vi8[2 * i] = p[0]; r_vcast_vf16_from_vi8[2 * i + 1] = p[1]; }
  for (int i = 0; i < 8; i++) { ap_u128 p = ap_vcast_vf32_from_vi16(A[i]); r_vcast_vf32_from_vi16[2 * i] = p[0]; r_vcast_vf32_from_vi16[2 * i + 1] = p[1]; }
  for (int i = 0; i < 8; i++) { ap_u128 p = ap_vcast_vf8_from_vu4(A[i]); r_vcast_vf8_from_vu4[2 * i] = p[0]; r_vcast_vf8_from_vu4[2 * i + 1] = p[1]; }
  for (int i = 0; i < 8; i++) { ap_u128 p = ap_vcast_vf16_from_vu8(A[i]); r_vcast_vf16_from_vu8[2 * i] = p[0]; r_vcast_vf16_from_vu8[2 * i + 1] = p[1]; }
  for (int i = 0; i < 8; i++) { ap_u128 p = ap_vcast_vf32_from_vu16(A[i]); r_vcast_vf32_from_vu16[2 * i] = p[0]; r_vcast_vf32_from_vu16[2 * i + 1] = p[1]; }
  for (int i = 0; i < 8; i++) { ap_u128 p = ap_vcast_vf8_from_vf4(VF4[i]); r_vcast_vf8_from_vf4[2 * i] = p[0]; r_vcast_vf8_from_vf4[2 * i + 1] = p[1]; }
  for (int i = 0; i < 8; i++) { ap_u128 p = ap_vcast_vf16_from_vf8(VF8[i]); r_vcast_vf16_from_vf8[2 * i] = p[0]; r_vcast_vf16_from_vf8[2 * i + 1] = p[1]; }
  for (int i = 0; i < 8; i++) { ap_u128 p = ap_vcast_vf32_from_vf16(VF16[i]); r_vcast_vf32_from_vf16[2 * i] = p[0]; r_vcast_vf32_from_vf16[2 * i + 1] = p[1]; }
  for (int i = 0; i < 8; i++) r_vcast_vi4_from_vi8[i] = ap_vcast_vi4_from_vi8(A[i], A[(i + 3) % 8]);
  for (int i = 0; i < 8; i++) r_vcast_vi8_from_vi16[i] = ap_vcast_vi8_from_vi16(A[i], A[(i + 3) % 8]);
  for (int i = 0; i < 8; i++) r_vcast_vi16_from_vi32[i] = ap_vcast_vi16_from_vi32(A[i], A[(i + 3) % 8]);
  for (int i = 0; i < 8; i++) r_vcast_vi4_from_vu8[i] = ap_vcast_vi4_from_vu8(A[i], A[(i + 3) % 8]);
  for (int i = 0; i < 8; i++) r_vcast_vi8_from_vu16[i] = ap_vcast_vi8_from_vu16(A[i], A[(i + 3) % 8]);
  for (int i = 0; i < 8; i++) r_vcast_vi16_from_vu32[i] = ap_vcast_vi16_from_vu32(A[i], A[(i + 3) % 8]);
  for (int i = 0; i < 8; i++) r_vcast_vi4_from_vf8[i] = ap_vcast_vi4_from_vf8(VF8[i], VF8[(i + 3) % 8]);
  for (int i = 0; i < 8; i++) r_vcast_vi8_from_vf16[i] = ap_vcast_vi8_from_vf16(VF16[i], VF16[(i + 3) % 8]);
  for (int i = 0; i < 8; i++) r_vcast_vi16_from_vf32[i] = ap_vcast_vi16_from_vf32(VF32[i], VF32[(i + 3) % 8]);
  for (int i = 0; i < 8; i++) r_vcast_vu4_from_vi8[i] = ap_vcast_vu4_from_vi8(A[i], A[(i + 3) % 8]);
  for (int i = 0; i < 8; i++) r_vcast_vu8_from_vi16[i] = ap_vcast_vu8_from_vi16(A[i], A[(i + 3) % 8]);
  for (int i = 0; i < 8; i++) r_vcast_vu16_from_vi32[i] = ap_vcast_vu16_from_vi32(A[i], A[(i + 3) % 8]);
  for (int i = 0; i < 8; i++) r_vcast_vu4_from_vu8[i] = ap_vcast_vu4_from_vu8(A[i], A[(i + 3) % 8]);
  for (int i = 0; i < 8; i++) r_vcast_vu8_from_vu16[i] = ap_vcast_vu8_from_vu16(A[i], A[(i + 3) % 8]);
  for (int i = 0; i < 8; i++) r_vcast_vu16_from_vu32[i] = ap_vcast_vu16_from_vu32(A[i], A[(i + 3) % 8]);
  for (int i = 0; i < 8; i++) r_vcast_vu4_from_vf8[i] = ap_vcast_vu4_from_vf8(VF8[i], VF8[(i + 3) % 8]);
  return 0;
}
