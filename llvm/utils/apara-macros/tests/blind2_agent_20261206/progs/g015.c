#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[14]; int nloop = 5, nlim = 0;
static const long long INIT[26] = {(long long)0x3d2bd371fc80be13ULL,(long long)0xce0c3f08e12656f1ULL,76,(long long)0x77616364568c4396ULL,-13,(long long)0x3a862aac5826a997ULL,-89,20,(long long)0xba03fc6fecc23398ULL,(long long)0x93c012aa3b3c1aa1ULL,(long long)0x7d57d3926b7cf30cULL,(long long)0xcc8dd3f2908fa0bbULL,(long long)0x50ae014491d255c0ULL,161,(long long)0xcf439961dd132f51ULL,202,-281,(long long)0x2c14f06488b020b7ULL,-283,(long long)0x26d522e87eb75787ULL,-198,104,(long long)0xb9bdfa0e77fa34b4ULL,268,(long long)0x8086c746ec31bec7ULL,(long long)0xf2b8d77e8b2f76e8ULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v2 = ap_addi_i64(v5, 127);
  v4 = ap_shr_i8(v7, (v2) & 7);
  if (v7 != 1) {
    v0 = ap_ld_i16((char *)G + ((v1 & 3) * 8 + 6));
  } else {
    v7 = ap_nand_u64(v7, v0);
    v9 = ap_dot_acc_vu32(v7, v3, v9);
  }
  v1 = ap_vcast_vu32_from_vi32(v9);
  for (int i6 = 0; i6 < 3; i6++) {
    v4 = ap_vsub_rep_vi8(v9, v7);
    v6 = ap_shl_u8(v0, (v5) & 7);
    v2 = ap_cmov_eq_u32(v4, v3, v7);
    { long long ix = 24; v9 = ap_xor_i64(v5, ap_ldpi_i32((char *)G, &ix, 3)); v7 = ap_add_i64(v5, ix); }
    v5 = ap_xor_i32(v0, v2);
  }
  ap_st_u128((char *)G + (v9 & 3) * 16, q3);
  ap_st_i32((char *)G + ((v5 & 3) * 8 + 4), v5);
  v1 = ap_cmov_le_u16(v6, v9, v0);
  if (v2 != -3) {
    v9 = ap_xnor_u32(v5, v5);
    v8 = ap_vmul_rep_vu16(v1, v8);
    v2 = ap_vcast_vi32_from_vu32(v5);
  } else {
    ap_st_u32((char *)G + ((v0 & 7) * 8 + 4), v2);
    v5 = (ap_word)((unsigned long long)(v2) * (unsigned long long)(v0) + 128ULL);
  }
  v3 = ap_pack_64_32(v1, v1);
  v8 = ap_sub_u16(v2, v3);
  v6 = ap_cmov_lt_i4(v3, v6, v2);
  v7 = ap_cmov_gt_u32(v7, v7, v7);
  v7 = ap_vmul_vu8(v3, v0);
  v0 = ap_vsub_vu32(v9, v0);
  v7 = ap_vreduce_min_vi4(v9);
  v8 = ap_vadd_rep_vu8(v1, v2);
  v9 = ap_shr_u4(v7, (v8) & 7);
  if (v3 < 3) {
    v6 = ap_vmul_rep_vi8(v5, v5);
    v7 = ap_ld_be64((char *)G + (((v2 & 7) * 8) + 0));
    q2 = ap_ld_u128((char *)G + (v6 & 3) * 16);
  } else {
    v4 = ap_div_i32(v2, ((v9) & 7) | 1);
  }
  v8 = ap_div_u16(v3, ((v2) & 7) | 1);
  v3 = ap_dot_acc_vi8(v6, v6, v3);
  v7 = ap_ld_u64((char *)G + ((v6 & 15) * 8 + 0));
  v5 = ap_shr_u4(v6, (v5) & 7);
  v3 = ap_mul_u16(v3, v9);
  v4 = ap_xnor_i64(v3, v3);
  { long long ix = 56; v5 = ap_xor_i64(v2, ap_ldpi_i16((char *)G, &ix, 2)); v8 = ap_add_i64(v3, ix); }
  v9 = ap_dot_acc_vu8(v0, v4, v0);
  v8 = ap_shr_u4(v4, (v9) & 7);
  v5 = ap_ld_be64((char *)G + (((v6 & 7) * 8) + 0));
  q3 = ap_ld_u128((char *)G + (v0 & 3) * 16);
  v2 = ap_abs_vi32(v6);
  v6 = ap_sub_i4(v9, v8);
  v5 = ap_shl_u32(v1, (v2) & 7);
  for (int i46 = 0; i46 < nlim; i46++) {
    { ap_u256 w = ap_ld_u256((char *)G + (v0 & 1) * 32); w[3] = v8; ap_st_u256((char *)G + (v0 & 1) * 32, w); v2 = ap_pack_64_16(w); }
    v3 = ap_nand_u16(v2, v2);
    v3 = ap_dot_acc_vu16(v6, v5, v7);
    v6 = ap_xnor_i16(v9, v4);
    q2[0] = v4; v2 = ap_xor_i64(q0[0], v4);
    v9 = ap_vreduce_min_vu16(v8);
    ;
  }
  v0 = v7 ^ ap_set(5, 22204);
  v4 = ap_sub_i8(v5, v2);
  ap_st_u8((char *)G + ((v6 & 3) * 8 + 7), v3);
  v6 = ap_add_u4(v1, v7);
  v0 = ap_xor_u32(v7, v0);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9;
  OUT[10] = q0[0] ^ q1[1]; OUT[11] = q2[0] ^ (q3[1] >> 3); return 0; }
