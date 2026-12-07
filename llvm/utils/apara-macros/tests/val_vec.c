/* val_vec.c -- VALUE test: $v + - * [$replicate], $vreduce, $dot [$accumulate], $abs on every vector type (+ scalar $abs). */
#include "val_common.h"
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
