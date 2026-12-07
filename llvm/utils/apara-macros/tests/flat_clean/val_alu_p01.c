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
ap_word r_add_i8[8]; ap_word r_add_i16[8]; ap_word r_add_i32[8]; ap_word r_add_i64[8]; ap_word r_add_u8[8]; ap_word r_add_u16[8]; ap_word r_add_u32[8]; ap_word r_add_u64[8]; ap_word r_add_i4[8]; ap_word r_add_u4[8]; ap_word r_sub_i8[8]; ap_word r_sub_i16[8]; ap_word r_sub_i32[8]; ap_word r_sub_i64[8]; ap_word r_sub_u8[8]; ap_word r_sub_u16[8]; ap_word r_sub_u32[8]; ap_word r_sub_u64[8]; ap_word r_sub_i4[8]; ap_word r_sub_u4[8]; ap_word r_mul_i8[8]; ap_word r_mul_i16[8]; ap_word r_mul_i32[8]; ap_word r_mul_i64[8]; ap_word r_mul_u8[8]; ap_word r_mul_u16[8]; ap_word r_mul_u32[8]; ap_word r_mul_u64[8]; ap_word r_mul_i4[8]; ap_word r_mul_u4[8]; ap_word r_or_i8[8]; ap_word r_or_i16[8]; ap_word r_or_i32[8]; ap_word r_or_i64[8]; ap_word r_or_u8[8]; ap_word r_or_u16[8]; ap_word r_or_u32[8]; ap_word r_or_u64[8]; ap_word r_or_i4[8]; ap_word r_or_u4[8]; ap_word r_and_i8[8]; ap_word r_and_i16[8]; ap_word r_and_i32[8]; ap_word r_and_i64[8]; ap_word r_and_u8[8]; ap_word r_and_u16[8]; ap_word r_and_u32[8]; ap_word r_and_u64[8]; ap_word r_and_i4[8]; ap_word r_and_u4[8]; ap_word r_xor_i8[8]; ap_word r_xor_i16[8]; ap_word r_xor_i32[8]; ap_word r_xor_i64[8]; ap_word r_xor_u8[8]; ap_word r_xor_u16[8]; ap_word r_xor_u32[8]; ap_word r_xor_u64[8]; ap_word r_xor_i4[8]; ap_word r_xor_u4[8]; ap_word r_nor_i8[8]; ap_word r_nor_i16[8]; ap_word r_nor_i32[8]; ap_word r_nor_i64[8]; ap_word r_nor_u8[8]; ap_word r_nor_u16[8]; ap_word r_nor_u32[8]; ap_word r_nor_u64[8]; ap_word r_nor_i4[8]; ap_word r_nor_u4[8]; ap_word r_nand_i8[8]; ap_word r_nand_i16[8]; ap_word r_nand_i32[8]; ap_word r_nand_i64[8]; ap_word r_nand_u8[8]; ap_word r_nand_u16[8]; ap_word r_nand_u32[8]; ap_word r_nand_u64[8]; ap_word r_nand_i4[8]; ap_word r_nand_u4[8]; ap_word r_xnor_i8[8]; ap_word r_xnor_i16[8]; ap_word r_xnor_i32[8]; ap_word r_xnor_i64[8]; ap_word r_xnor_u8[8]; ap_word r_xnor_u16[8]; ap_word r_xnor_u32[8]; ap_word r_xnor_u64[8]; ap_word r_xnor_i4[8]; ap_word r_xnor_u4[8]; ap_word r_div_i8[8]; ap_word r_div_i16[8]; ap_word r_div_i32[8]; ap_word r_div_i64[8]; ap_word r_div_u8[8]; ap_word r_div_u16[8]; ap_word r_div_u32[8]; ap_word r_div_u64[8]; ap_word r_div_i4[8]; ap_word r_div_u4[8]; ap_word r_shl_i8[8]; ap_word r_shl_i16[8]; ap_word r_shl_i32[8]; ap_word r_shl_i64[8]; ap_word r_shl_u8[8]; ap_word r_shl_u16[8]; ap_word r_shl_u32[8]; ap_word r_shl_u64[8]; ap_word r_shl_i4[8]; ap_word r_shl_u4[8]; ap_word r_shr_i8[8]; ap_word r_shr_i16[8]; ap_word r_shr_i32[8]; ap_word r_shr_i64[8]; ap_word r_shr_u8[8]; ap_word r_shr_u16[8]; ap_word r_shr_u32[8]; ap_word r_shr_u64[8]; ap_word r_shr_i4[8]; ap_word r_shr_u4[8]; ap_word r_addi_i8[8]; ap_word r_addi_i16[8]; ap_word r_addi_i32[8]; ap_word r_addi_i64[8]; ap_word r_addi_u8[8]; ap_word r_addi_u16[8]; ap_word r_addi_u32[8]; ap_word r_addi_u64[8]; ap_word r_addi_i4[8]; ap_word r_addi_u4[8];
ap_word r_add_f4[8]; ap_word r_sub_f4[8]; ap_word r_mul_f4[8]; ap_word r_add_f8[8]; ap_word r_sub_f8[8]; ap_word r_mul_f8[8]; ap_word r_add_f16[8]; ap_word r_sub_f16[8]; ap_word r_mul_f16[8]; ap_word r_add_f32[8]; ap_word r_sub_f32[8]; ap_word r_mul_f32[8]; ap_word r_div_f32[8]; ap_word r_add_f64[8]; ap_word r_sub_f64[8]; ap_word r_mul_f64[8]; ap_word r_div_f64[8];
ap_word r_fsqrt_f32[8], r_fsqrt_f64[8];
int main(void) {
  val_inputs();
  for (int i = 0; i < 8; i++) r_add_i8[i] = ap_add_i8(cn_i8(A[i]), cn_i8(B[i]));
  for (int i = 0; i < 8; i++) r_add_i16[i] = ap_add_i16(cn_i16(A[i]), cn_i16(B[i]));
  for (int i = 0; i < 8; i++) r_add_i32[i] = ap_add_i32(cn_i32(A[i]), cn_i32(B[i]));
  for (int i = 0; i < 8; i++) r_add_i64[i] = ap_add_i64(A[i], B[i]);
  for (int i = 0; i < 8; i++) r_add_u8[i] = ap_add_u8(cn_u8(A[i]), cn_u8(B[i]));
  for (int i = 0; i < 8; i++) r_add_u16[i] = ap_add_u16(cn_u16(A[i]), cn_u16(B[i]));
  for (int i = 0; i < 8; i++) r_add_u32[i] = ap_add_u32(cn_u32(A[i]), cn_u32(B[i]));
  for (int i = 0; i < 8; i++) r_add_u64[i] = ap_add_u64(A[i], B[i]);
  for (int i = 0; i < 8; i++) r_add_i4[i] = ap_add_i4(cn_i4(A[i]), cn_i4(B[i]));
  for (int i = 0; i < 8; i++) r_add_u4[i] = ap_add_u4(cn_u4(A[i]), cn_u4(B[i]));
  for (int i = 0; i < 8; i++) r_sub_i8[i] = ap_sub_i8(cn_i8(A[i]), cn_i8(B[i]));
  for (int i = 0; i < 8; i++) r_sub_i16[i] = ap_sub_i16(cn_i16(A[i]), cn_i16(B[i]));
  for (int i = 0; i < 8; i++) r_sub_i32[i] = ap_sub_i32(cn_i32(A[i]), cn_i32(B[i]));
  for (int i = 0; i < 8; i++) r_sub_i64[i] = ap_sub_i64(A[i], B[i]);
  for (int i = 0; i < 8; i++) r_sub_u8[i] = ap_sub_u8(cn_u8(A[i]), cn_u8(B[i]));
  for (int i = 0; i < 8; i++) r_sub_u16[i] = ap_sub_u16(cn_u16(A[i]), cn_u16(B[i]));
  for (int i = 0; i < 8; i++) r_sub_u32[i] = ap_sub_u32(cn_u32(A[i]), cn_u32(B[i]));
  for (int i = 0; i < 8; i++) r_sub_u64[i] = ap_sub_u64(A[i], B[i]);
  for (int i = 0; i < 8; i++) r_sub_i4[i] = ap_sub_i4(cn_i4(A[i]), cn_i4(B[i]));
  for (int i = 0; i < 8; i++) r_sub_u4[i] = ap_sub_u4(cn_u4(A[i]), cn_u4(B[i]));
  for (int i = 0; i < 8; i++) r_mul_i8[i] = ap_mul_i8(cn_i8(A[i]), cn_i8(B[i]));
  for (int i = 0; i < 8; i++) r_mul_i16[i] = ap_mul_i16(cn_i16(A[i]), cn_i16(B[i]));
  for (int i = 0; i < 8; i++) r_mul_i32[i] = ap_mul_i32(cn_i32(A[i]), cn_i32(B[i]));
  for (int i = 0; i < 8; i++) r_mul_i64[i] = ap_mul_i64(A[i], B[i]);
  for (int i = 0; i < 8; i++) r_mul_u8[i] = ap_mul_u8(cn_u8(A[i]), cn_u8(B[i]));
  for (int i = 0; i < 8; i++) r_mul_u16[i] = ap_mul_u16(cn_u16(A[i]), cn_u16(B[i]));
  for (int i = 0; i < 8; i++) r_mul_u32[i] = ap_mul_u32(cn_u32(A[i]), cn_u32(B[i]));
  for (int i = 0; i < 8; i++) r_mul_u64[i] = ap_mul_u64(A[i], B[i]);
  for (int i = 0; i < 8; i++) r_mul_i4[i] = ap_mul_i4(cn_i4(A[i]), cn_i4(B[i]));
  for (int i = 0; i < 8; i++) r_mul_u4[i] = ap_mul_u4(cn_u4(A[i]), cn_u4(B[i]));
  for (int i = 0; i < 8; i++) r_or_i8[i] = ap_or_i8(cn_i8(A[i]), cn_i8(B[i]));
  for (int i = 0; i < 8; i++) r_or_i16[i] = ap_or_i16(cn_i16(A[i]), cn_i16(B[i]));
  for (int i = 0; i < 8; i++) r_or_i32[i] = ap_or_i32(cn_i32(A[i]), cn_i32(B[i]));
  for (int i = 0; i < 8; i++) r_or_i64[i] = ap_or_i64(A[i], B[i]);
  for (int i = 0; i < 8; i++) r_or_u8[i] = ap_or_u8(cn_u8(A[i]), cn_u8(B[i]));
  for (int i = 0; i < 8; i++) r_or_u16[i] = ap_or_u16(cn_u16(A[i]), cn_u16(B[i]));
  for (int i = 0; i < 8; i++) r_or_u32[i] = ap_or_u32(cn_u32(A[i]), cn_u32(B[i]));
  for (int i = 0; i < 8; i++) r_or_u64[i] = ap_or_u64(A[i], B[i]);
  for (int i = 0; i < 8; i++) r_or_i4[i] = ap_or_i4(cn_i4(A[i]), cn_i4(B[i]));
  for (int i = 0; i < 8; i++) r_or_u4[i] = ap_or_u4(cn_u4(A[i]), cn_u4(B[i]));
  for (int i = 0; i < 8; i++) r_and_i8[i] = ap_and_i8(cn_i8(A[i]), cn_i8(B[i]));
  for (int i = 0; i < 8; i++) r_and_i16[i] = ap_and_i16(cn_i16(A[i]), cn_i16(B[i]));
  for (int i = 0; i < 8; i++) r_and_i32[i] = ap_and_i32(cn_i32(A[i]), cn_i32(B[i]));
  for (int i = 0; i < 8; i++) r_and_i64[i] = ap_and_i64(A[i], B[i]);
  for (int i = 0; i < 8; i++) r_and_u8[i] = ap_and_u8(cn_u8(A[i]), cn_u8(B[i]));
  for (int i = 0; i < 8; i++) r_and_u16[i] = ap_and_u16(cn_u16(A[i]), cn_u16(B[i]));
  for (int i = 0; i < 8; i++) r_and_u32[i] = ap_and_u32(cn_u32(A[i]), cn_u32(B[i]));
  for (int i = 0; i < 8; i++) r_and_u64[i] = ap_and_u64(A[i], B[i]);
  for (int i = 0; i < 8; i++) r_and_i4[i] = ap_and_i4(cn_i4(A[i]), cn_i4(B[i]));
  for (int i = 0; i < 8; i++) r_and_u4[i] = ap_and_u4(cn_u4(A[i]), cn_u4(B[i]));
  for (int i = 0; i < 8; i++) r_xor_i8[i] = ap_xor_i8(cn_i8(A[i]), cn_i8(B[i]));
  for (int i = 0; i < 8; i++) r_xor_i16[i] = ap_xor_i16(cn_i16(A[i]), cn_i16(B[i]));
  for (int i = 0; i < 8; i++) r_xor_i32[i] = ap_xor_i32(cn_i32(A[i]), cn_i32(B[i]));
  for (int i = 0; i < 8; i++) r_xor_i64[i] = ap_xor_i64(A[i], B[i]);
  for (int i = 0; i < 8; i++) r_xor_u8[i] = ap_xor_u8(cn_u8(A[i]), cn_u8(B[i]));
  for (int i = 0; i < 8; i++) r_xor_u16[i] = ap_xor_u16(cn_u16(A[i]), cn_u16(B[i]));
  for (int i = 0; i < 8; i++) r_xor_u32[i] = ap_xor_u32(cn_u32(A[i]), cn_u32(B[i]));
  for (int i = 0; i < 8; i++) r_xor_u64[i] = ap_xor_u64(A[i], B[i]);
  for (int i = 0; i < 8; i++) r_xor_i4[i] = ap_xor_i4(cn_i4(A[i]), cn_i4(B[i]));
  for (int i = 0; i < 8; i++) r_xor_u4[i] = ap_xor_u4(cn_u4(A[i]), cn_u4(B[i]));
  return 0;
}
