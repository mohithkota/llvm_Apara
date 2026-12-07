/* generated single-file version of val_vec.c (ap_lists.h + val_common.h inlined) */
#include <apara_c.h>
/* ap_lists.h -- the APARA-C name lists for the tests (same families as apara_c.h / BuiltinsAPARA.def). */
#define T_INT(M, op) M(op, i8) M(op, i16) M(op, i32) M(op, i64) M(op, u8) M(op, u16) M(op, u32) M(op, u64) M(op, i4) M(op, u4)
#define T_FLT(M, op) M(op, f4) M(op, f8) M(op, f16) M(op, f32) M(op, f64)
#define T_VEC(M, op) M(op, vi4) M(op, vi8) M(op, vi16) M(op, vi32) M(op, vu4) M(op, vu8) M(op, vu16) M(op, vu32) \
                     M(op, vf4) M(op, vf8) M(op, vf16) M(op, vf32)
#define T_VEC3(M, op) M(op, vi8) M(op, vi16) M(op, vi32) M(op, vu8) M(op, vu16) M(op, vu32) M(op, vf4) M(op, vf8) M(op, vf16) M(op, vf32)
#define T_IVEC(M, op) M(op, vi4) M(op, vi8) M(op, vi16) M(op, vi32) M(op, vu4) M(op, vu8) M(op, vu16) M(op, vu32)
#define T_ALU(M) T_INT(M, add) T_INT(M, sub) T_INT(M, mul) T_INT(M, or) T_INT(M, and) T_INT(M, xor) \
                 T_INT(M, nor) T_INT(M, nand) T_INT(M, xnor)
#define T_CS(M, s) M(s, i8) M(s, i16) M(s, i32) M(s, i64) M(s, u8) M(s, u16) M(s, u32) M(s, u64) M(s, f4) M(s, f8) M(s, f16) M(s, f32) M(s, f64)
#define T_CAST(M) T_CS(M, i8) T_CS(M, i16) T_CS(M, i32) T_CS(M, i64) T_CS(M, u8) T_CS(M, u16) T_CS(M, u32) T_CS(M, u64) \
                  T_CS(M, i4) T_CS(M, u4) T_CS(M, f4) T_CS(M, f8) T_CS(M, f16) T_CS(M, f32) T_CS(M, f64)
#define T_VS(M, fd, fs) M(fd##4, fs##4) M(fd##8, fs##8) M(fd##16, fs##16) M(fd##32, fs##32)
#define T_VWD(M, fd, fs) M(fd##8, fs##4) M(fd##16, fs##8) M(fd##32, fs##16)
#define T_VNR(M, fd, fs) M(fd##4, fs##8) M(fd##8, fs##16) M(fd##16, fs##32)
#define T_VFAM(X, M) X(M, vi, vi) X(M, vi, vu) X(M, vi, vf) X(M, vu, vi) X(M, vu, vu) X(M, vu, vf) X(M, vf, vi) X(M, vf, vu) X(M, vf, vf)
#define T_MEMT(M) M(i8) M(i16) M(i32) M(i64) M(u8) M(u16) M(u32) M(u64) M(f8) M(f16) M(f32) M(f64)
#define T_CMOVT(M, c) M(c, i8) M(c, i16) M(c, i32) M(c, i64) M(c, u8) M(c, u16) M(c, u32) M(c, i4) M(c, u4) \
                      M(c, f4) M(c, f8) M(c, f16) M(c, f32) M(c, f64)
#define T_CMOV(M) T_CMOVT(M, eq) T_CMOVT(M, gt) T_CMOVT(M, lt) T_CMOVT(M, ge) T_CMOVT(M, le) T_CMOVT(M, ne)
/* val_common.h -- shared inputs for the APARA-C VALUE tests: our compiler (apara_c.h -> one instruction each) vs gcc
 * (compiler/include/apara_c.h = documented meaning). Every result array is an output global: the t1 oracle compares
 * all of them; a mismatch names the array = the macro. Inputs set at run time (no constant folding). */
#define N 8
ap_word A[N], B[N], BD[N], BS[N];          /* raw 64-bit operands; BD: nonzero divisors; BS: shift counts 0..7 */
ap_word F4[N], F8[N], F16[N], F32[N], F64[N], G4[N], G8[N], G16[N], G32[N], G64[N];   /* float bit patterns */
static void val_inputs(void) {
  static const unsigned long long a[N] = {0x0ULL, 0x1ULL, 0xffffffffffffffffULL, 0x7fULL, 0x80ULL, 0x0123456789abcdefULL,
                                          0xfedcba9876543210ULL, 0x8000000000000001ULL};
  static const unsigned long long b[N] = {0x5ULL, 0xfffffffffffffff3ULL, 0x3ULL, 0x7fffULL, 0xff80ULL, 0x00000000ffff0001ULL,
                                          0x13579bdf2468ace0ULL, 0x2ULL};
  static const long long bd[N] = {3, -7, 5, 1, 2, -3, 11, 13};
  static const long long bs[N] = {0, 1, 2, 3, 5, 6, 7, 4};
  static const unsigned long long f4[N] = {0x2, 0x4, 0x3, 0xa, 0x5, 0x1, 0x6, 0x7};            /* 1, 2, 1.5, -1, 3, .5, 4, 6 */
  static const unsigned long long g4[N] = {0x2, 0x1, 0x4, 0x2, 0x9, 0x3, 0x1, 0xc};
  static const unsigned long long f8[N] = {0x38, 0x40, 0x3c, 0xb8, 0x44, 0x30, 0x01, 0x77};
  static const unsigned long long g8[N] = {0x30, 0x38, 0x40, 0x44, 0xb0, 0x3c, 0x01, 0x38};
  static const unsigned long long f16[N] = {0x3c00, 0x4000, 0x3e00, 0xbc00, 0x4200, 0x3800, 0x0001, 0x7bff};
  static const unsigned long long g16[N] = {0x3800, 0x3c00, 0x4000, 0x4200, 0xb800, 0x3e00, 0x0001, 0x3c00};
  static const unsigned long long f32[N] = {0x3f800000, 0x40000000, 0x3fc00000, 0xbf800000, 0x40400000, 0x3f000000, 0x3eaaaaab, 0x7f7fffff};
  static const unsigned long long g32[N] = {0x3f000000, 0x3f800000, 0x40000000, 0x40400000, 0xbf000000, 0x3fc00000, 0x40490fdb, 0x3f800000};
  static const unsigned long long f64[N] = {0x3ff0000000000000ULL, 0x4000000000000000ULL, 0x3ff8000000000000ULL, 0xbff0000000000000ULL,
                                            0x4008000000000000ULL, 0x3fe0000000000000ULL, 0x3fd5555555555555ULL, 0x400921fb54442d18ULL};
  static const unsigned long long g64[N] = {0x3fe0000000000000ULL, 0x3ff0000000000000ULL, 0x4000000000000000ULL, 0x4008000000000000ULL,
                                            0xbfe0000000000000ULL, 0x3ff8000000000000ULL, 0x4005bf0a8b145769ULL, 0x3ff0000000000000ULL};
  for (int i = 0; i < N; i++) {
    A[i] = (ap_word)a[i]; B[i] = (ap_word)b[i]; BD[i] = bd[i]; BS[i] = bs[i];
    F4[i] = (ap_word)f4[i]; F8[i] = (ap_word)f8[i]; F16[i] = (ap_word)f16[i]; F32[i] = (ap_word)f32[i]; F64[i] = (ap_word)f64[i];
    G4[i] = (ap_word)g4[i]; G8[i] = (ap_word)g8[i]; G16[i] = (ap_word)g16[i]; G32[i] = (ap_word)g32[i]; G64[i] = (ap_word)g64[i];
  }
}
/* val_vec.c -- VALUE test: $v + - * [$replicate], $vreduce, $dot [$accumulate], $abs on every vector type (+ scalar $abs). */
ap_word VF4A[N], VF4B[N], VF8A[N], VF8B[N], VF16A[N], VF16B[N], VF32A[N], VF32B[N];
static ap_word lanes(const ap_word *src, int n, int i) {          /* word of 64/n lanes from float patterns */
  unsigned long long w = 0;
  for (int k = 0; k < 64 / n; k++) w = (w << n) | ((unsigned long long)src[(i + k) % N] & ((n == 64) ? ~0ULL : ((1ULL << n) - 1)));
  return (ap_word)w;
}
#define DECL(op, t) ap_word r_##op##_##t[N];
#define IV2(op, t) for (int i = 0; i < N; i++) r_##op##_##t[i] = ap_##op##_##t(A[i], B[i]);
#define IV1(op, t) for (int i = 0; i < N; i++) r_##op##_##t[i] = ap_##op##_##t(A[i]);
#define IV3(op, t) for (int i = 0; i < N; i++) r_##op##_##t[i] = ap_##op##_##t(B[i], A[i], B[i]);
#define IVEC(M, op) M(op, vi8) M(op, vi16) M(op, vi32) M(op, vu8) M(op, vu16) M(op, vu32)
#define IVEC4(M, op) M(op, vi4) M(op, vi8) M(op, vi16) M(op, vi32) M(op, vu4) M(op, vu8) M(op, vu16) M(op, vu32)
#define FV(M, op) M(op, vf4, VF4A, VF4B) M(op, vf8, VF8A, VF8B) M(op, vf16, VF16A, VF16B) M(op, vf32, VF32A, VF32B)
#define FDECL(op, t, X, Y) ap_word r_##op##_##t[N];
#define FV2(op, t, X, Y) for (int i = 0; i < N; i++) r_##op##_##t[i] = ap_##op##_##t(X[i], Y[i]);
#define FV1(op, t, X, Y) for (int i = 0; i < N; i++) r_##op##_##t[i] = ap_##op##_##t(X[i]);
IVEC(DECL, vadd) IVEC(DECL, vsub) IVEC(DECL, vmul) IVEC(DECL, vadd_rep) IVEC(DECL, vsub_rep) IVEC(DECL, vmul_rep)
FV(FDECL, vadd) FV(FDECL, vsub) FV(FDECL, vmul) FV(FDECL, vadd_rep) FV(FDECL, vsub_rep) FV(FDECL, vmul_rep)
IVEC4(DECL, vreduce_add) IVEC4(DECL, vreduce_max) IVEC4(DECL, vreduce_min) FV(FDECL, vreduce_add) FV(FDECL, vreduce_max) FV(FDECL, vreduce_min)
ap_word r_vreduce_mul_vi32[N], r_vreduce_mul_vu32[N], r_vreduce_mul_vf32[N];
IVEC4(DECL, dot) FV(FDECL, dot) IVEC4(DECL, dot_acc) IVEC4(DECL, abs) FV(FDECL, abs)
#define SABS(M) M(abs, u4, A, A) M(abs, u8, A, A) M(abs, u16, A, A) M(abs, u32, A, A) M(abs, f4, F4, F4) M(abs, f8, F8, F8) \
                M(abs, f16, F16, F16) M(abs, f32, F32, F32) M(abs, f64, F64, F64)
#define SAD(op, t, X, Y) ap_word r_s##op##_##t[N];
SABS(SAD)
int main(void) {
  val_inputs();
  for (int i = 0; i < N; i++) {
    VF4A[i] = lanes(F4, 4, i); VF4B[i] = lanes(G4, 4, i); VF8A[i] = lanes(F8, 8, i); VF8B[i] = lanes(G8, 8, i);
    VF16A[i] = lanes(F16, 16, i); VF16B[i] = lanes(G16, 16, i); VF32A[i] = lanes(F32, 32, i); VF32B[i] = lanes(G32, 32, i);
  }
  IVEC(IV2, vadd) IVEC(IV2, vsub) IVEC(IV2, vmul) IVEC(IV2, vadd_rep) IVEC(IV2, vsub_rep) IVEC(IV2, vmul_rep)
  FV(FV2, vadd) FV(FV2, vsub) FV(FV2, vmul) FV(FV2, vadd_rep) FV(FV2, vsub_rep) FV(FV2, vmul_rep)
  IVEC4(IV1, vreduce_add) IVEC4(IV1, vreduce_max) IVEC4(IV1, vreduce_min) FV(FV1, vreduce_add) FV(FV1, vreduce_max) FV(FV1, vreduce_min)
  for (int i = 0; i < N; i++) { r_vreduce_mul_vi32[i] = ap_vreduce_mul_vi32(A[i]); r_vreduce_mul_vu32[i] = ap_vreduce_mul_vu32(A[i]);
                                r_vreduce_mul_vf32[i] = ap_vreduce_mul_vf32(VF32A[i]); }
  IVEC4(IV2, dot) FV(FV2, dot) IVEC4(IV3, dot_acc) IVEC4(IV1, abs) FV(FV1, abs)
  for (int i = 0; i < N; i++) {     /* scalar $abs: only zero-extended narrow values are meaningful (ISA 1 #22) */
    r_sabs_u4[i] = ap_abs_u4(A[i] & 0xf); r_sabs_u8[i] = ap_abs_u8(A[i] & 0xff); r_sabs_u16[i] = ap_abs_u16(A[i] & 0xffff);
    r_sabs_u32[i] = ap_abs_u32(A[i] & 0xffffffffLL); r_sabs_f4[i] = ap_abs_f4(F4[i] | 0x8); r_sabs_f8[i] = ap_abs_f8(F8[i] | 0x80);
    r_sabs_f16[i] = ap_abs_f16(F16[i] | 0x8000); r_sabs_f32[i] = ap_abs_f32(F32[i] | 0x80000000LL); r_sabs_f64[i] = ap_abs_f64(F64[i] | (ap_word)0x8000000000000000ULL);
  }
  return 0;
}
