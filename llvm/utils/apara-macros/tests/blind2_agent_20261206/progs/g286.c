#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[28]; int nloop = 29, nlim = 4;
static const long long INIT[40] = {(long long)0x686b7cc56918ac80ULL,(long long)0x886340de25325b46ULL,-169,(long long)0xf9f8824e63044e04ULL,-141,97,(long long)0xdca50740b1bc199bULL,-235,(long long)0x92f7f67a7fc6362fULL,-163,(long long)0x9ad34cb7c1cc6a60ULL,(long long)0xf69e5f669386ab3eULL,-254,209,(long long)0x4d16715a75e73c7dULL,17,(long long)0x7ee8a0ced28dc9ffULL,142,33,-281,(long long)0x4cf7b166e050d221ULL,(long long)0x239960119fe34ddULL,221,201,(long long)0xb3ee05ee70124ddbULL,(long long)0x8eea829e4cae2f09ULL,(long long)0x8f8dad0d061a7465ULL,(long long)0x6975094e16ad77e7ULL,-227,-219,156,(long long)0x40c3b0d1363d1f33ULL,(long long)0x6f742c6bc4bbdee0ULL,-203,-37,-211,(long long)0x449d83a82c332871ULL,(long long)0xc89d2871f729e9fdULL,91,-73};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v15 = ap_vsub_vi8(v15, v8);
  for (int i1 = 0; i1 < nloop; i1++) {
    v20 = ap_cmov_gt_u8(v8, v22, v12);
    v7 = ap_cmov_gt_i16(v19, v2, v0);
    v16 = ap_dot_vu16(v6, v12);
    v10 = ap_cmov_le_i32(v7, v1, v7);
    v16 = ap_nand_i16(v0, v17);
    v13 = ap_nor_i64(v8, v3);
    v7 = ap_ld_i16((char *)G + ((v12 & 7) * 8 + 2));
    v11 = (ap_word)((unsigned long long)(v23) * (unsigned long long)(v18) + 0ULL);
    v2 = ap_vreduce_min_vu16(v23);
  }
  v22 = ap_slice(v5, 36, 23);
  for (int i11 = 0; i11 < nlim; i11++) {
    v16 = ap_vcast_vu8_from_vi8(v21);
    v11 = ap_ld_i64((char *)G + ((v5 & 3) * 8 + 0));
    q2[1] = v1; v3 = ap_xor_i64(q0[0], v12);
    v23 = ap_vadd_rep_vu32(v19, v3);
    { long long ix = 112; v12 = ap_xor_i64(v16, ap_ldpi_i32((char *)G, &ix, -1)); v11 = ap_add_i64(v15, ix); }
    v6 = ap_ld_u32((char *)G + ((v21 & 15) * 8 + 0));
  }
  v12 = ap_xnor_u4(v18, v11);
  v22 = v11 ^ ap_set(3, 53915);
  { long long ix = 124; for (int j = 0; j < 15; j++) { v3 = ap_xor_i64(v11, ap_ldpi_i32((char *)G, &ix, -2)); v0 = ap_add_i32(v8, j); } }
  v1 = ap_ld_i8((char *)G + ((v8 & 7) * 8 + 0));
  v14 = ap_or_i64(v1, v0);
  for (int i22 = 0; i22 < nlim; i22++) {
    { long long ix = 96; v3 = ap_xor_i64(v0, ap_ldpi_i8((char *)G, &ix, -2)); v13 = ap_add_i64(v10, ix); }
    v20 = ap_nor_i8(v1, v11);
    v21 = ap_abs_vi4(v23);
    v1 = ap_vreduce_mul_vu32(v13);
    v15 = ap_dot_vu16(v11, v5);
    v15 = ap_nand_u32(v4, v2);
    v18 = ap_pack_64_32(v18, v3);
    ;
  }
  ap_st_u32((char *)G + ((v8 & 7) * 8 + 4), v23);
  { long long ix = 124; for (int j = 0; j < 10; j++) { v2 = ap_add_i64(v1, ap_ldpi_i32((char *)G, &ix, -2)); v3 = ap_xor_i64(v1, j); } }
  for (int i31 = 0; i31 < nloop; i31++) {
    v2 = ap_div_u32(v13, ((v13) & 7) | 1);
    v22 = (ap_word)((unsigned long long)(v8) * (unsigned long long)(v7) + 32767ULL);
    ap_st_u16(H + ((v6 & 7) * 4 / 2) * 2, v12);
    v13 = ap_and_u32(v18, v8);
    v20 = ap_pack_64_32(v1, v16);
    v5 = ap_addi_u8(v13, 1);
    v21 = ap_mul_i8(v5, v8);
    v2 = ap_cmov_eq_u8(v4, v3, v10);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
