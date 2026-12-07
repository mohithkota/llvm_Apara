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
ap_word r_set[8], r_slice[8], r_pack_64_32[8], r_pack_64_16[8], r_pack_128_32[2 * 8];
ap_word r_cmov_eq_i8[8]; ap_word r_cmov_eq_i16[8]; ap_word r_cmov_eq_i32[8]; ap_word r_cmov_eq_i64[8]; ap_word r_cmov_eq_u8[8]; ap_word r_cmov_eq_u16[8]; ap_word r_cmov_eq_u32[8]; ap_word r_cmov_eq_i4[8]; ap_word r_cmov_eq_u4[8]; ap_word r_cmov_eq_f4[8]; ap_word r_cmov_eq_f8[8]; ap_word r_cmov_eq_f16[8]; ap_word r_cmov_eq_f32[8]; ap_word r_cmov_eq_f64[8]; ap_word r_cmov_gt_i8[8]; ap_word r_cmov_gt_i16[8]; ap_word r_cmov_gt_i32[8]; ap_word r_cmov_gt_i64[8]; ap_word r_cmov_gt_u8[8]; ap_word r_cmov_gt_u16[8]; ap_word r_cmov_gt_u32[8]; ap_word r_cmov_gt_i4[8]; ap_word r_cmov_gt_u4[8]; ap_word r_cmov_gt_f4[8]; ap_word r_cmov_gt_f8[8]; ap_word r_cmov_gt_f16[8]; ap_word r_cmov_gt_f32[8]; ap_word r_cmov_gt_f64[8]; ap_word r_cmov_lt_i8[8]; ap_word r_cmov_lt_i16[8]; ap_word r_cmov_lt_i32[8]; ap_word r_cmov_lt_i64[8]; ap_word r_cmov_lt_u8[8]; ap_word r_cmov_lt_u16[8]; ap_word r_cmov_lt_u32[8]; ap_word r_cmov_lt_i4[8]; ap_word r_cmov_lt_u4[8]; ap_word r_cmov_lt_f4[8]; ap_word r_cmov_lt_f8[8]; ap_word r_cmov_lt_f16[8]; ap_word r_cmov_lt_f32[8]; ap_word r_cmov_lt_f64[8]; ap_word r_cmov_ge_i8[8]; ap_word r_cmov_ge_i16[8]; ap_word r_cmov_ge_i32[8]; ap_word r_cmov_ge_i64[8]; ap_word r_cmov_ge_u8[8]; ap_word r_cmov_ge_u16[8]; ap_word r_cmov_ge_u32[8]; ap_word r_cmov_ge_i4[8]; ap_word r_cmov_ge_u4[8]; ap_word r_cmov_ge_f4[8]; ap_word r_cmov_ge_f8[8]; ap_word r_cmov_ge_f16[8]; ap_word r_cmov_ge_f32[8]; ap_word r_cmov_ge_f64[8]; ap_word r_cmov_le_i8[8]; ap_word r_cmov_le_i16[8]; ap_word r_cmov_le_i32[8]; ap_word r_cmov_le_i64[8]; ap_word r_cmov_le_u8[8]; ap_word r_cmov_le_u16[8]; ap_word r_cmov_le_u32[8]; ap_word r_cmov_le_i4[8]; ap_word r_cmov_le_u4[8]; ap_word r_cmov_le_f4[8]; ap_word r_cmov_le_f8[8]; ap_word r_cmov_le_f16[8]; ap_word r_cmov_le_f32[8]; ap_word r_cmov_le_f64[8]; ap_word r_cmov_ne_i8[8]; ap_word r_cmov_ne_i16[8]; ap_word r_cmov_ne_i32[8]; ap_word r_cmov_ne_i64[8]; ap_word r_cmov_ne_u8[8]; ap_word r_cmov_ne_u16[8]; ap_word r_cmov_ne_u32[8]; ap_word r_cmov_ne_i4[8]; ap_word r_cmov_ne_u4[8]; ap_word r_cmov_ne_f4[8]; ap_word r_cmov_ne_f8[8]; ap_word r_cmov_ne_f16[8]; ap_word r_cmov_ne_f32[8]; ap_word r_cmov_ne_f64[8];
int main(void) {
  val_inputs();
  r_set[0] = ap_set(0, 0x1234); r_set[1] = ap_set(1, 0xffff); r_set[2] = ap_set(2, 7); r_set[3] = ap_set(3, 0x8001);
  r_set[4] = ap_set(4, 0xabcd); r_set[5] = ap_set(5, 1); r_set[6] = ap_set(6, 0x7fff); r_set[7] = ap_set(0, 0);
  r_slice[0] = ap_slice(A[5], 63, 0); r_slice[1] = ap_slice(A[5], 7, 0); r_slice[2] = ap_slice(A[6], 63, 56); r_slice[3] = ap_slice(A[6], 47, 8);
  r_slice[4] = ap_slice(A[7], 0, 0); r_slice[5] = ap_slice(A[7], 63, 63); r_slice[6] = ap_slice(B[6], 31, 16); r_slice[7] = ap_slice(B[5], 40, 1);
  for (int i = 0; i < 8; i++) {
    r_pack_64_32[i] = ap_pack_64_32(A[i], B[i]);
    ap_u256 q = {A[i], B[i], A[(i + 1) % 8], B[(i + 2) % 8]};
    r_pack_64_16[i] = ap_pack_64_16(q);
    ap_u128 p = ap_pack_128_32(q); r_pack_128_32[2 * i] = p[0]; r_pack_128_32[2 * i + 1] = p[1];
  }
  for (int i = 0; i < 8; i++) r_cmov_eq_i8[i] = ap_cmov_eq_i8(cn_i8(A[i]), cn_i8(B[i]), cn_i8(BD[i]));
  for (int i = 0; i < 8; i++) r_cmov_eq_i16[i] = ap_cmov_eq_i16(cn_i16(A[i]), cn_i16(B[i]), cn_i16(BD[i]));
  for (int i = 0; i < 8; i++) r_cmov_eq_i32[i] = ap_cmov_eq_i32(cn_i32(A[i]), cn_i32(B[i]), cn_i32(BD[i]));
  for (int i = 0; i < 8; i++) r_cmov_eq_i64[i] = ap_cmov_eq_i64(A[i], B[i], BD[i]);
  for (int i = 0; i < 8; i++) r_cmov_eq_u8[i] = ap_cmov_eq_u8(cn_u8(A[i]), cn_u8(B[i]), cn_u8(BD[i]));
  for (int i = 0; i < 8; i++) r_cmov_eq_u16[i] = ap_cmov_eq_u16(cn_u16(A[i]), cn_u16(B[i]), cn_u16(BD[i]));
  for (int i = 0; i < 8; i++) r_cmov_eq_u32[i] = ap_cmov_eq_u32(cn_u32(A[i]), cn_u32(B[i]), cn_u32(BD[i]));
  for (int i = 0; i < 8; i++) r_cmov_eq_i4[i] = ap_cmov_eq_i4(cn_i4(A[i]), cn_i4(B[i]), cn_i4(BD[i]));
  for (int i = 0; i < 8; i++) r_cmov_eq_u4[i] = ap_cmov_eq_u4(cn_u4(A[i]), cn_u4(B[i]), cn_u4(BD[i]));
  for (int i = 0; i < 8; i++) r_cmov_eq_f4[i] = ap_cmov_eq_f4(F4[i], B[i], BD[i]);
  for (int i = 0; i < 8; i++) r_cmov_eq_f8[i] = ap_cmov_eq_f8(F8[i], B[i], BD[i]);
  for (int i = 0; i < 8; i++) r_cmov_eq_f16[i] = ap_cmov_eq_f16(F16[i], B[i], BD[i]);
  for (int i = 0; i < 8; i++) r_cmov_eq_f32[i] = ap_cmov_eq_f32(F32[i], B[i], BD[i]);
  for (int i = 0; i < 8; i++) r_cmov_eq_f64[i] = ap_cmov_eq_f64(F64[i], B[i], BD[i]);
  for (int i = 0; i < 8; i++) r_cmov_gt_i8[i] = ap_cmov_gt_i8(cn_i8(A[i]), cn_i8(B[i]), cn_i8(BD[i]));
  for (int i = 0; i < 8; i++) r_cmov_gt_i16[i] = ap_cmov_gt_i16(cn_i16(A[i]), cn_i16(B[i]), cn_i16(BD[i]));
  for (int i = 0; i < 8; i++) r_cmov_gt_i32[i] = ap_cmov_gt_i32(cn_i32(A[i]), cn_i32(B[i]), cn_i32(BD[i]));
  for (int i = 0; i < 8; i++) r_cmov_gt_i64[i] = ap_cmov_gt_i64(A[i], B[i], BD[i]);
  for (int i = 0; i < 8; i++) r_cmov_gt_u8[i] = ap_cmov_gt_u8(cn_u8(A[i]), cn_u8(B[i]), cn_u8(BD[i]));
  for (int i = 0; i < 8; i++) r_cmov_gt_u16[i] = ap_cmov_gt_u16(cn_u16(A[i]), cn_u16(B[i]), cn_u16(BD[i]));
  for (int i = 0; i < 8; i++) r_cmov_gt_u32[i] = ap_cmov_gt_u32(cn_u32(A[i]), cn_u32(B[i]), cn_u32(BD[i]));
  for (int i = 0; i < 8; i++) r_cmov_gt_i4[i] = ap_cmov_gt_i4(cn_i4(A[i]), cn_i4(B[i]), cn_i4(BD[i]));
  for (int i = 0; i < 8; i++) r_cmov_gt_u4[i] = ap_cmov_gt_u4(cn_u4(A[i]), cn_u4(B[i]), cn_u4(BD[i]));
  for (int i = 0; i < 8; i++) r_cmov_gt_f4[i] = ap_cmov_gt_f4(F4[i], B[i], BD[i]);
  for (int i = 0; i < 8; i++) r_cmov_gt_f8[i] = ap_cmov_gt_f8(F8[i], B[i], BD[i]);
  for (int i = 0; i < 8; i++) r_cmov_gt_f16[i] = ap_cmov_gt_f16(F16[i], B[i], BD[i]);
  for (int i = 0; i < 8; i++) r_cmov_gt_f32[i] = ap_cmov_gt_f32(F32[i], B[i], BD[i]);
  for (int i = 0; i < 8; i++) r_cmov_gt_f64[i] = ap_cmov_gt_f64(F64[i], B[i], BD[i]);
  for (int i = 0; i < 8; i++) r_cmov_lt_i8[i] = ap_cmov_lt_i8(cn_i8(A[i]), cn_i8(B[i]), cn_i8(BD[i]));
  for (int i = 0; i < 8; i++) r_cmov_lt_i16[i] = ap_cmov_lt_i16(cn_i16(A[i]), cn_i16(B[i]), cn_i16(BD[i]));
  for (int i = 0; i < 8; i++) r_cmov_lt_i32[i] = ap_cmov_lt_i32(cn_i32(A[i]), cn_i32(B[i]), cn_i32(BD[i]));
  for (int i = 0; i < 8; i++) r_cmov_lt_i64[i] = ap_cmov_lt_i64(A[i], B[i], BD[i]);
  for (int i = 0; i < 8; i++) r_cmov_lt_u8[i] = ap_cmov_lt_u8(cn_u8(A[i]), cn_u8(B[i]), cn_u8(BD[i]));
  for (int i = 0; i < 8; i++) r_cmov_lt_u16[i] = ap_cmov_lt_u16(cn_u16(A[i]), cn_u16(B[i]), cn_u16(BD[i]));
  for (int i = 0; i < 8; i++) r_cmov_lt_u32[i] = ap_cmov_lt_u32(cn_u32(A[i]), cn_u32(B[i]), cn_u32(BD[i]));
  for (int i = 0; i < 8; i++) r_cmov_lt_i4[i] = ap_cmov_lt_i4(cn_i4(A[i]), cn_i4(B[i]), cn_i4(BD[i]));
  for (int i = 0; i < 8; i++) r_cmov_lt_u4[i] = ap_cmov_lt_u4(cn_u4(A[i]), cn_u4(B[i]), cn_u4(BD[i]));
  for (int i = 0; i < 8; i++) r_cmov_lt_f4[i] = ap_cmov_lt_f4(F4[i], B[i], BD[i]);
  return 0;
}
