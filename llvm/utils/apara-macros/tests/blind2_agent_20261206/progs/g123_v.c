#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[10]; int nloop = 14, nlim = 26;
static volatile const long long INIT[22] = {(long long)0xe6b4f832d6a82a95ULL,88,(long long)0x573e8d77550ae889ULL,-137,(long long)0x5573ae2d8f9b34c9ULL,-133,(long long)0xc609dcba6fafc520ULL,(long long)0x60aa0d3098fc4743ULL,(long long)0xbb66ecb350c1eb44ULL,(long long)0xb3c354de7c834d3ULL,(long long)0x2051e671246595dfULL,-279,(long long)0x92cadf506e3e43c2ULL,(long long)0xd67c87207823908dULL,(long long)0x57ed22d04e1ad87eULL,(long long)0x34f4f0407ba35975ULL,239,(long long)0x50b51605f5e77d4dULL,(long long)0xc4ef7978e497cd2fULL,144,197,(long long)0x5fe0a6586b641b3bULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_mul_i8(v3, v2);
  v3 = ap_xor_u32(v3, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v0 = ap_sub_u4(v2, v1);
  v3 = ap_dot_acc_vi4(v5, v5, v1);
  v1 = h0(v3, v3);
  { long long ix = 0; for (int j = 0; j < 11; j++) { v5 = ap_sub_i64(v3, ap_ldpi_i16((char *)G, &ix, 1)); v5 = ap_xor_i64(v0, j); } }
  { long long ix = 124; for (int j = 0; j < 5; j++) { v0 = ap_mul_i64(v0, ap_ldpi_i32((char *)G, &ix, -3)); v4 = ap_xor_i64(v0, j); } }
  v0 = ap_addi_u16(v4, -100);
  v0 = ap_mul_u8(v5, v5);
  for (int i7 = 0; i7 < 8; i7++) {
    v3 = (ap_word)((unsigned long long)(v4) * (unsigned long long)(v2) + 1ULL);
    v2 = ap_ld_be64((char *)G + (((v2 & 7) * 8) + 0));
    v0 = ap_xor_u32(v5, v1);
    v3 = ap_ld_u32((char *)G + ((v0 & 15) * 8 + 0));
  }
  ap_st_u64((char *)G + ((v2 & 7) * 8 + 0), v1);
  ap_st_i32((char *)G + ((v2 & 15) * 8 + 0), v4);
  v2 = ap_addi_u64(v0, 100);
  v2 = ap_addi_u4(v3, 0);
  v1 = ap_and_u32(v0, v1);
  { long long ix = 126; for (int j = 0; j < 5; j++) { v4 = ap_xor_i64(v4, ap_ldpi_u16((char *)G, &ix, -2)); v1 = ap_xor_i64(v3, j); } }
  if ((v2 & 15) != 1) { v1 = ap_add_i64(v4, v1); } else { v4 = ap_xor_i64(v5, v0); }
  v4 = ap_ld_u64((char *)G + ((v2 & 15) * 8 + 0));
  { long long ix = 0; for (int j = 0; j < 7; j++) { v3 = ap_sub_i64(v2, ap_ldpi_i64((char *)G, &ix, 2)); v1 = ap_xor_i64(v2, j); } }
  v0 = ap_mul_u8(v3, v3);
  v0 = ap_ld_i32((char *)G + ((v2 & 3) * 8 + 4));
  v3 = ap_dot_vu8(v0, v4);
  v5 = ap_xor_i32(v3, v2);
  v5 = ap_cmov_gt_u4(v3, v4, v4);
  v1 = ap_div_i4(v0, ((v0) & 7) | 1);
  v3 = ap_abs_vi16(v4);
  for (int i27 = 0; i27 < 12; i27++) {
    v2 = ap_xnor_u64(v5, v4);
    v0 = ap_ld_be64((char *)G + (((v5 & 7) * 8) + 0));
    v2 = ap_vadd_vu32(v2, v1);
    v2 = ap_nor_i64(v3, v0);
    v1 = ap_cmov_ne_u16(v1, v0, v2);
    v3 = ap_dot_vi32(v1, v2);
    v4 = ap_dot_vi8(v4, v2);
    v0 = ap_ld_i16((char *)G + ((v3 & 7) * 8 + 0));
    v2 = ap_cmov_le_u8(v1, v3, v1);
    v0 = ap_and_i32(v1, v1);
    ;
  }
  v0 = ap_xor_u32(v0, v1);
  ap_st_u32((char *)G + ((v5 & 7) * 8 + 0), v2);
  for (int i39 = 0; i39 < nloop; i39++) {
    v3 = ap_xor_i16(v1, v3);
    v3 = ap_addi_u8(v4, 5);
    v2 = ap_vadd_vu8(v1, v3);
    v1 = ap_vcast_vi8_from_vu8(v0);
    v2 = ap_vreduce_add_vu8(v2);
    v0 = ap_vadd_vu8(v4, v0);
    v0 = ap_cmov_ne_u4(v5, v1, v3);
    v1 = ap_mul_u16(v0, v1);
  }
  { long long ix = 0; for (int j = 0; j < 17; j++) { v1 = ap_mul_i64(v0, ap_ldpi_i16((char *)G, &ix, 1)); v0 = ap_add_i32(v0, j); } }
  v3 = ap_add_u4(v1, v1);
  for (int i49 = 0; i49 < nloop; i49++) {
    v2 = ap_xor_u8(v1, v0);
    v1 = ap_sub_i8(v2, v1);
    v5 = ap_add_u64(v4, v2);
    v4 = ap_ld_be64((char *)G + (((v2 & 7) * 8) + 0));
    v4 = ap_slice(v2, 53, 2);
    v4 = ap_shl_u4(v0, (v5) & 7);
    v5 = ap_div_u8(v1, ((v4) & 7) | 1);
    v5 = ap_shl_u64(v4, (v1) & 7);
    v1 = ap_vadd_vu32(v1, v5);
    ;
  }
  v4 = ap_div_u32(v1, ((v3) & 7) | 1);
  for (int i59 = 0; i59 < nloop; i59++) {
    v0 = ap_mul_u64(v2, v0);
    ap_st_i16((char *)G + ((v2 & 3) * 8 + 4), v2);
    v4 = ap_nor_i8(v2, v4);
    v5 = ap_ld_i16((char *)G + ((v2 & 7) * 8 + 0));
    ap_st_u8((char *)G + ((v3 & 3) * 8 + 0), v0);
    v1 = ap_ld_i16((char *)G + ((v3 & 7) * 8 + 2));
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5;
  OUT[6] = q0[0] ^ q1[1]; OUT[7] = q2[0] ^ (q3[1] >> 3); return 0; }
