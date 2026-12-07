/* val_bits.c -- VALUE test: $set, $slice, $pack (64/32, 64/16, 128/32), $cmov for every condition x test type. */
#include "val_common.h"
ap_word r_set[8], r_slice[8], r_pack_64_32[N], r_pack_64_16[N], r_pack_128_32[2 * N];
#define DECL(c, t) ap_word r_cmov_##c##_##t[N];
#define TST_i8 A
#define TST_i16 A
#define TST_i32 A
#define TST_i64 A
#define TST_u8 A
#define TST_u16 A
#define TST_u32 A
#define TST_i4 A
#define TST_u4 A
#define TST_f4 F4
#define TST_f8 F8
#define TST_f16 F16
#define TST_f32 F32
#define TST_f64 F64
#define RUN(c, t) for (int i = 0; i < N; i++) r_cmov_##c##_##t[i] = ap_cmov_##c##_##t(TST_##t[i], B[i], BD[i]);
T_CMOV(DECL)
int main(void) {
  val_inputs();
  r_set[0] = ap_set(0, 0x1234); r_set[1] = ap_set(1, 0xffff); r_set[2] = ap_set(2, 7); r_set[3] = ap_set(3, 0x8001);
  r_set[4] = ap_set(4, 0xabcd); r_set[5] = ap_set(5, 1); r_set[6] = ap_set(6, 0x7fff); r_set[7] = ap_set(0, 0);
  r_slice[0] = ap_slice(A[5], 63, 0); r_slice[1] = ap_slice(A[5], 7, 0); r_slice[2] = ap_slice(A[6], 63, 56); r_slice[3] = ap_slice(A[6], 47, 8);
  r_slice[4] = ap_slice(A[7], 0, 0); r_slice[5] = ap_slice(A[7], 63, 63); r_slice[6] = ap_slice(B[6], 31, 16); r_slice[7] = ap_slice(B[5], 40, 1);
  for (int i = 0; i < N; i++) {
    r_pack_64_32[i] = ap_pack_64_32(A[i], B[i]);
    ap_u256 q = {A[i], B[i], A[(i + 1) % N], B[(i + 2) % N]};
    r_pack_64_16[i] = ap_pack_64_16(q);
    ap_u128 p = ap_pack_128_32(q); r_pack_128_32[2 * i] = p[0]; r_pack_128_32[2 * i + 1] = p[1];
  }
  T_CMOV(RUN)
  return 0;
}
