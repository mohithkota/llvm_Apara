#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[20]; int nloop = 36, nlim = 6;
static volatile const long long INIT[32] = {(long long)0xa17383f16d96bff4ULL,-118,(long long)0x474926c5cfa70dd5ULL,(long long)0x4f3ab939545b9d0ULL,(long long)0xe0c8441b41803699ULL,(long long)0xfa4b3c9bb7f7fd6ULL,47,(long long)0x34095bf76295232ULL,232,(long long)0xf1cb790a7e330eb0ULL,(long long)0xbd0ca751b9adea5ULL,(long long)0x7baf27c1f8cdd04aULL,(long long)0xf1521b19891b2489ULL,262,(long long)0x1a21e52100abee4ULL,(long long)0xfb504e031c521bfbULL,(long long)0xd6c89ec7289c3078ULL,(long long)0x585a3eca78028639ULL,(long long)0x346ee9735ea356e2ULL,(long long)0xbd41b54e3ab383d6ULL,-58,(long long)0x63ea9d5c266b3fe3ULL,(long long)0xe8d757a3b19661ULL,(long long)0xdf60dd927342dfcdULL,(long long)0x44c2e9b30906d526ULL,280,-182,(long long)0x2b1df6788561326cULL,(long long)0xf173af56622b9f7dULL,(long long)0x8d9bebd2da16f3d5ULL,(long long)0x6ff9c98bea9d50e6ULL,-206};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v1 = ap_or_i16(v7, v2);
  v13 = ap_pack_64_32(v5, v4);
  for (int i2 = 0; i2 < nloop; i2++) {
    v8 = ap_and_u16(v14, v0);
    v14 = ap_vreduce_max_vu8(v1);
    v6 = ap_addi_u64(v3, 100);
    ap_st_i8((char *)G + ((v0 & 7) * 8 + 0), v1);
    v11 = ap_ld_u8((char *)G + ((v9 & 3) * 8 + 0));
    ;
  }
  { long long ix = 0; for (int j = 0; j < 10; j++) { v1 = ap_mul_i64(v15, ap_ldpi_i32((char *)G, &ix, 3)); v1 = ap_add_i32(v15, j); } }
  v2 = ap_vreduce_add_vi8(v13);
  v11 = ap_abs_vi8(v1);
  v5 = ap_add_u8(v8, v13);
  for (int i11 = 0; i11 < nloop; i11++) {
    v11 = ap_vreduce_min_vu32(v12);
    v3 = ap_nor_i16(v5, v7);
    v14 = ap_vadd_vu8(v8, v2);
    v0 = ap_xnor_i4(v6, v7);
  }
  v13 = ap_vcast_vu8_from_vi8(v11);
  { long long ix = 0; for (int j = 0; j < 24; j++) { v8 = ap_mul_i64(v9, ap_ldpi_u16((char *)G, &ix, 1)); v9 = ap_xor_i64(v2, j); } }
  v6 = ap_xor_u4(v0, v3);
  for (int i18 = 0; i18 < 8; i18++) {
    v2 = ap_vcast_vu16_from_vi16(v7);
    v3 = ap_nor_i64(v12, v15);
    v9 = ap_cmov_gt_i32(v11, v8, v12);
    v12 = ap_mul_i16(v14, v9);
    ;
  }
  v13 = ap_div_i64(v6, ((v6) & 7) | 1);
  v15 = ap_xnor_i64(v8, v10);
  { long long ix = 0; for (int j = 0; j < 6; j++) { v10 = ap_add_i64(v15, ap_ldpi_i64((char *)G, &ix, 2)); v15 = ap_add_i32(v3, j); } }
  v1 = ap_cmov_ne_u4(v14, v5, v7);
  v13 = ap_div_u32(v6, ((v10) & 7) | 1);
  v14 = ap_dot_vi4(v14, v15);
  for (int i28 = 0; i28 < nloop; i28++) {
    v1 = ap_dot_vu16(v12, v2);
    v12 = ap_shr_u32(v5, (v7) & 7);
    v15 = ap_vadd_vu16(v6, v9);
    v3 = ap_shl_i16(v3, (v12) & 7);
    v8 = ap_vsub_vi8(v2, v12);
    ;
  }
  v1 = ap_ld_u32((char *)G + ((v1 & 15) * 8 + 0));
  v3 = ap_ld_be64((char *)G + (((v4 & 7) * 8) + 0));
  v9 = ap_vadd_vu16(v14, v2);
  v14 = ap_vreduce_add_vu32(v0);
  v15 = ap_ld_u64((char *)G + ((v12 & 3) * 8 + 0));
  ap_st_i32((char *)G + ((v6 & 7) * 8 + 4), v3);
  v4 = ap_addi_i32(v2, 128);
  v1 = ap_ld_i16((char *)G + ((v2 & 15) * 8 + 4));
  for (int i41 = 0; i41 < nlim; i41++) {
    v9 = v11 ^ ap_set(7, 15149);
    q2 = ap_ld_u128((char *)G + (v8 & 3) * 16);
    v1 = ap_ld_i16((char *)G + ((v2 & 7) * 8 + 0));
    v15 = ap_or_u4(v2, v14);
    v1 = ap_nor_i64(v5, v15);
    v5 = ap_or_i32(v0, v11);
  }
  for (int i47 = 0; i47 < nloop; i47++) {
    v0 = ap_slice(v3, 30, 0);
    v5 = ap_xor_i16(v2, v5);
    v15 = ap_and_i16(v0, v6);
    q2 = ap_ld_u128((char *)G + (v8 & 3) * 16);
    v15 = ap_cmov_ne_i64(v1, v3, v13);
    ;
  }
  v3 = ap_and_i32(v14, v11);
  v9 = ap_pack_64_32(v10, v12);
  v15 = ap_cmov_ne_u4(v9, v4, v1);
  for (int i55 = 0; i55 < nloop; i55++) {
    v1 = ap_dot_acc_vi4(v2, v5, v14);
    v5 = ap_xnor_u8(v11, v1);
    v0 = ap_sub_u64(v15, v5);
    v0 = ap_vcast_vi16_from_vu16(v11);
    v14 = ap_pack_64_32(v15, v6);
    v10 = ap_dot_acc_vu4(v1, v12, v8);
    v14 = ap_pack_64_32(v8, v12);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15;
  OUT[16] = q0[0] ^ q1[1]; OUT[17] = q2[0] ^ (q3[1] >> 3); return 0; }
