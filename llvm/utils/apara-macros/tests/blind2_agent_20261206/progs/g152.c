#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[28]; int nloop = 18, nlim = 24;
static const long long INIT[40] = {-212,-174,-274,(long long)0x9a4e70cf7db7cec7ULL,(long long)0x3efb2b0275251062ULL,-59,1,-267,31,(long long)0xef7ea21443f9b33dULL,(long long)0xae1eb860830a6c97ULL,-266,-209,(long long)0x10f0e16cc2920d89ULL,102,(long long)0x659ff5c159f2fc32ULL,(long long)0x154d544edbdf2b75ULL,(long long)0xfbcb5ee3c97f2994ULL,(long long)0xa532574bbf6df2deULL,(long long)0x4aaf784a5eb1cc6ULL,29,(long long)0x51a3f895975ec1d0ULL,(long long)0x3adb79b8a6c90ca3ULL,74,241,(long long)0xd31f1359448ac395ULL,(long long)0xb2caa9f4ebd5464fULL,281,123,(long long)0xfdab93954fd5d063ULL,(long long)0x6b9344769a319d3eULL,(long long)0xe3579771f17e2e98ULL,(long long)0x788b7989383010deULL,123,-177,(long long)0x2dca605cc2eef385ULL,(long long)0x11f7f41e721eae08ULL,(long long)0x52821457f7fa3a81ULL,(long long)0xf779218102319ccaULL,85};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_add_u16(v3, v1);
  v3 = ap_sub_i4(v2, v0);
  v0 = ap_or_u32(v1, v2);
  v2 = ap_add_u4(v2, v1);
  v3 = ap_nand_u64(v2, v3);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_and_i64(v0, v3);
  v0 = ap_mul_i16(v0, v1);
  v1 = ap_mul_u4(v2, v2);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v21 = ap_nor_i32(v11, v14);
  v5 = ap_shl_u4(v0, (v6) & 7);
  for (int i2 = 0; i2 < 8; i2++) {
    v21 = ap_ld_u64((char *)G + ((v15 & 7) * 8 + 0));
    q2 = ap_ld_u128((char *)G + (v7 & 3) * 16);
    v21 = ap_vadd_rep_vi8(v5, v4);
    v19 = ap_vadd_rep_vu32(v21, v6);
    v9 = ap_shl_i32(v10, (v13) & 7);
    v20 = ap_mul_u32(v12, v13);
    ;
  }
  for (int i8 = 0; i8 < nlim; i8++) {
    v11 = v1 ^ ap_set(6, 58346);
    q0 = ap_ld_u128((char *)G + (v13 & 3) * 16);
    v23 = ap_vreduce_max_vi32(v7);
    v5 = ap_div_u8(v9, ((v0) & 7) | 1);
    v20 = ap_addi_u16(v11, 1);
  }
  { long long ix = 0; for (int j = 0; j < 7; j++) { v18 = ap_mul_i64(v19, ap_ldpi_i32((char *)G, &ix, 1)); v12 = ap_add_i32(v19, j); } }
  for (int i14 = 0; i14 < nloop; i14++) {
    v6 = ap_dot_vu8(v21, v3);
    v1 = v0 ^ ap_set(3, 26827);
    v8 = ap_ld_u8((char *)G + ((v23 & 3) * 8 + 0));
    v8 = ap_cmov_ne_i32(v4, v10, v6);
    v20 = ap_shl_i64(v1, (v2) & 7);
    ;
  }
  v22 = ap_dot_acc_vu16(v22, v9, v22);
  v6 = (ap_word)((unsigned long long)(v22) * (unsigned long long)(v0) + 100ULL);
  for (int i21 = 0; i21 < nlim; i21++) {
    v7 = ap_ld_be64((char *)G + (((v15 & 7) * 8) + 0));
    v11 = ap_ld_u64((char *)G + ((v9 & 7) * 8 + 0));
    v17 = ap_dot_vu32(v20, v2);
    v7 = h1(v7, v15);
    v14 = ap_div_i16(v11, ((v7) & 7) | 1);
    v4 = ap_xnor_u16(v13, v10);
    v6 = ap_mul_i32(v16, v6);
    v23 = ap_dot_vu16(v22, v16);
    ap_st_i64((char *)G + ((v8 & 3) * 8 + 0), v19);
  }
  { long long ix = 127; for (int j = 0; j < 30; j++) { v16 = ap_xor_i64(v3, ap_ldpi_u8((char *)G, &ix, -2)); v18 = ap_xor_i64(v22, j); } }
  ap_st_i64((char *)G + ((v21 & 7) * 8 + 0), v17);
  ap_st_u16((char *)G + ((v15 & 15) * 8 + 2), v23);
  v19 = ap_addi_i8(v18, 127);
  { long long ix = 126; for (int j = 0; j < 16; j++) { v9 = ap_mul_i64(v16, ap_ldpi_i16((char *)G, &ix, -2)); v2 = ap_xor_i64(v16, j); } }
  v17 = ap_ld_u64((char *)G + ((v6 & 15) * 8 + 0));
  v7 = ap_cmov_lt_i4(v1, v0, v17);
  v11 = (ap_word)((unsigned long long)(v10) * (unsigned long long)(v9) + 127ULL);
  { long long ix = 0; for (int j = 0; j < 10; j++) { v6 = ap_mul_i64(v4, ap_ldpi_u32((char *)G, &ix, 2)); v17 = ap_add_i32(v5, j); } }
  for (int i39 = 0; i39 < nlim; i39++) {
    v4 = ap_shl_i8(v22, (v18) & 7);
    v14 = ap_shr_i16(v12, (v6) & 7);
    v21 = ap_sub_i16(v3, v23);
    v5 = ap_vadd_rep_vu8(v18, v18);
    v3 = ap_cmov_gt_u16(v4, v9, v5);
    v18 = ap_and_u4(v20, v7);
    ap_st_u128((char *)G + (v4 & 3) * 16, q1);
    v15 = ap_dot_acc_vu4(v12, v9, v12);
    v12 = ap_cmov_ge_i32(v17, v5, v5);
    v4 = ap_shl_i8(v15, (v12) & 7);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
