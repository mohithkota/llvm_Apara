/* val_alu.c -- VALUE test: scalar ALU on every integer type, + - * (/ sqrt) on floats, add-immediate. */
#include "val_common.h"
#define DECL(op, t) ap_word r_##op##_##t[N];
#define RUN2(op, t) for (int i = 0; i < N; i++) r_##op##_##t[i] = ap_##op##_##t(A[i], B[i]);
T_ALU(DECL) T_INT(DECL, div) T_INT(DECL, shl) T_INT(DECL, shr) T_INT(DECL, addi)
#define RUND(op, t) for (int i = 0; i < N; i++) r_##op##_##t[i] = ap_##op##_##t(A[i], BD[i]);
#define RUNS(op, t) for (int i = 0; i < N; i++) r_##op##_##t[i] = ap_##op##_##t(A[i], BS[i]);
#define RUNI(op, t) for (int i = 0; i < N; i++) r_##op##_##t[i] = ap_##op##_##t(A[i], -7);
#define FD(op, t, X, Y) ap_word r_##op##_##t[N];
#define FR(op, t, X, Y) for (int i = 0; i < N; i++) r_##op##_##t[i] = ap_##op##_##t(X[i], Y[i]);
#define FLOATS(M) M(add, f4, F4, G4) M(sub, f4, F4, G4) M(mul, f4, F4, G4) M(add, f8, F8, G8) M(sub, f8, F8, G8) M(mul, f8, F8, G8) \
  M(add, f16, F16, G16) M(sub, f16, F16, G16) M(mul, f16, F16, G16) M(add, f32, F32, G32) M(sub, f32, F32, G32) \
  M(mul, f32, F32, G32) M(div, f32, F32, G32) M(add, f64, F64, G64) M(sub, f64, F64, G64) M(mul, f64, F64, G64) M(div, f64, F64, G64)
FLOATS(FD)
ap_word r_fsqrt_f32[N], r_fsqrt_f64[N];
int main(void) {
  val_inputs();
  T_ALU(RUN2) T_INT(RUND, div) T_INT(RUNS, shl) T_INT(RUNS, shr) T_INT(RUNI, addi)
  FLOATS(FR)
  for (int i = 0; i < N; i++) { r_fsqrt_f32[i] = ap_fsqrt_f32(F32[i] & 0x7fffffff); r_fsqrt_f64[i] = ap_fsqrt_f64(F64[i] & 0x7fffffffffffffffLL); }
  return 0;
}
