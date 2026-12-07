#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[20]; int nloop = 20, nlim = 16;
static const long long INIT[32] = {-176,(long long)0xbf9a041a44cfcdb3ULL,(long long)0xe3a3835dc4f8bf9eULL,(long long)0xea4fcee495742d97ULL,-84,(long long)0xcd6eeb73d37f8dcdULL,-218,(long long)0xdbcabcdfeaa46926ULL,(long long)0x12214bb3f76b4d1dULL,27,(long long)0xf448da00df05131eULL,(long long)0xdc1f93137ae095a7ULL,(long long)0xce379484f7352d1bULL,-3,99,-238,119,-298,49,-161,22,(long long)0x7b9851dd5c886fd5ULL,-9,(long long)0xbed084e6c4e30114ULL,3,22,-173,(long long)0x7c0edaf077bda554ULL,212,208,(long long)0x65e98c5bbc88ce36ULL,-152};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v15 = ap_xor_i16(v1, v0);
  v15 = ap_dot_acc_vi32(v5, v14, v1);
  v11 = ap_ld_be64((char *)G + (((v12 & 7) * 8) + 0));
  v11 = ap_dot_acc_vu16(v9, v0, v8);
  v7 = ap_dot_acc_vu32(v14, v7, v6);
  v11 = ap_vmul_rep_vi16(v9, v14);
  v11 = ap_div_i64(v9, ((v15) & 7) | 1);
  v15 = ap_ld_i32((char *)G + ((v2 & 15) * 8 + 0));
  for (int i8 = 0; i8 < nloop; i8++) {
    v5 = ap_or_u4(v12, v14);
    v11 = ap_or_u64(v1, v5);
    v12 = ap_div_i16(v7, ((v11) & 7) | 1);
    v15 = ap_vreduce_add_vu8(v15);
    v9 = ap_mul_i32(v6, v0);
  }
  v10 = ap_xor_i32(v2, v7);
  ap_st_u16((char *)G + ((v15 & 7) * 8 + 6), v3);
  for (int i15 = 0; i15 < nloop; i15++) {
    ap_st_u16((char *)G + ((v7 & 3) * 8 + 6), v0);
    v1 = ap_cmov_ge_i4(v3, v12, v5);
    v12 = ap_nor_u32(v14, v3);
    v3 = ap_shl_i8(v10, (v6) & 7);
    v10 = ap_shr_i16(v15, (v7) & 7);
  }
  v4 = ap_ld_be32((char *)G + (((v9 & 7) * 8) + 0));
  v6 = ap_and_u8(v1, v11);
  v8 = ap_xnor_i4(v4, v1);
  v6 = ap_add_u64(v8, v4);
  for (int i24 = 0; i24 < nloop; i24++) {
    v15 = ap_cmov_gt_u8(v11, v9, v12);
    q3 = ap_ld_u128((char *)G + (v4 & 3) * 16);
    v5 = ap_ld_i16((char *)G + ((v1 & 7) * 8 + 6));
    v11 = ap_cmov_lt_i64(v0, v14, v0);
    if ((v14 & 15) != 1) { v1 = ap_add_i64(v5, v4); } else { v15 = ap_xor_i64(v9, v11); }
    v3 = (ap_word)((unsigned long long)(v2) * (unsigned long long)(v12) + 128ULL);
    ;
  }
  for (int i30 = 0; i30 < nlim; i30++) {
    v13 = ap_add_i16(v3, v4);
    v8 = ap_vsub_vu16(v2, v8);
    v10 = ap_cmov_ne_i8(v10, v5, v14);
    v6 = ap_addi_u4(v2, 1);
    v10 = ap_cmov_gt_i16(v11, v13, v12);
    v10 = ap_slice(v13, 24, 3);
    ;
  }
  v14 = ap_vadd_vu8(v15, v12);
  v11 = ap_ld_be32((char *)G + (((v12 & 7) * 8) + 0));
  ap_st_u16((char *)G + ((v8 & 3) * 8 + 2), v5);
  v2 = ap_ld_i64((char *)G + ((v1 & 7) * 8 + 0));
  for (int i40 = 0; i40 < 8; i40++) {
    { long long ix = 40; v9 = ap_xor_i64(v15, ap_ldpi_u8((char *)G, &ix, 3)); v1 = ap_add_i64(v11, ix); }
    ap_st_i8((char *)G + ((v12 & 7) * 8 + 5), v11);
    v7 = ap_addi_u16(v13, -32768);
    v4 = ap_addi_i4(v4, 5);
    v14 = ap_or_u4(v6, v13);
    v5 = ap_slice(v13, 13, 2);
    v8 = ap_shr_u4(v14, (v7) & 7);
    v11 = ap_nand_i4(v12, v12);
  }
  for (int i48 = 0; i48 < 16; i48++) {
    v13 = ap_shr_u64(v7, (v13) & 7);
    ap_st_u128((char *)G + (v9 & 3) * 16, q2);
    v3 = ap_ld_u64((char *)G + ((v2 & 7) * 8 + 0));
    v4 = (ap_word)((unsigned long long)(v9) * (unsigned long long)(v8) + 1ULL);
    v3 = ap_pack_64_32(v6, v3);
    v13 = ap_and_i4(v15, v7);
    ;
  }
  v7 = ap_ld_be64((char *)G + (((v4 & 7) * 8) + 0));
  v14 = ap_mul_u8(v1, v4);
  for (int i56 = 0; i56 < nlim; i56++) {
    v11 = ap_addi_u64(v5, -305419896);
    v11 = ap_nor_u32(v10, v13);
    v12 = (ap_word)((unsigned long long)(v3) * (unsigned long long)(v1) + 65535ULL);
    v1 = ap_or_i16(v1, v12);
    v13 = ap_vcast_vi8_from_vu8(v9);
    v11 = ap_div_u4(v8, ((v3) & 7) | 1);
    v5 = ap_and_u4(v14, v0);
    v2 = ap_cmov_ge_i32(v8, v6, v8);
    ap_st_i8((char *)G + ((v8 & 15) * 8 + 5), v12);
    v1 = ap_dot_vu32(v11, v2);
    ;
  }
  { long long ix = 0; for (int j = 0; j < 20; j++) { v13 = ap_xor_i64(v15, ap_ldpi_i16((char *)G, &ix, 3)); v5 = ap_xor_i64(v5, j); } }
  v14 = ap_vadd_vi8(v14, v0);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15;
  OUT[16] = q0[0] ^ q1[1]; OUT[17] = q2[0] ^ (q3[1] >> 3); return 0; }
