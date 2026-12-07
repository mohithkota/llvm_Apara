#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[40]; int nloop = 10, nlim = 21;
static const long long INIT[52] = {(long long)0x637edb4f7ca4707aULL,(long long)0x6795a9b9da4a92beULL,(long long)0xf0db7244ed2ac823ULL,(long long)0xb9712d9484c1f91ULL,(long long)0x946c433c4ca69f83ULL,(long long)0xe4d69940c48a4deaULL,-138,(long long)0x5b725e310f3301e1ULL,-102,(long long)0xbdc3155a23cc56beULL,(long long)0x64231ec97cdbbb0bULL,(long long)0x52458f6e9e38c314ULL,166,-145,(long long)0xa98e90e4a755a186ULL,(long long)0xe161d3e3129f3e2dULL,216,(long long)0x7bce77e0f07589c8ULL,(long long)0xbbdb489dcaad26ddULL,27,(long long)0xb05a12a850cf127cULL,-69,(long long)0xa2f93802d9afdce9ULL,(long long)0xad938646ab2ac7ULL,(long long)0xbc5553e0b4ae960dULL,(long long)0xb3383e2548d4964eULL,156,188,232,24,(long long)0xd32a2ed74028a7f4ULL,(long long)0x281a3ebf6b025664ULL,(long long)0xb9523e4e0677ee17ULL,-139,-176,(long long)0x138246e4b9e5e847ULL,(long long)0xc10dee0aee84c867ULL,-183,-225,260,(long long)0xc95c0cdb6f0c8d2fULL,(long long)0x62cd048e9b1effc6ULL,-248,19,(long long)0x4e0e73be9d10afcdULL,(long long)0xea1eba45f43f2cadULL,126,(long long)0xe67dcf6f6e410c74ULL,(long long)0x1bac9df34cd73229ULL,(long long)0x41ad63a408ab2187ULL,-297,12};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29], v30 = INIT[30], v31 = INIT[31], v32 = INIT[32], v33 = INIT[33], v34 = INIT[34], v35 = INIT[35];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v5 = (ap_word)((unsigned long long)(v9) * (unsigned long long)(v30) + 255ULL);
  v24 = ap_vreduce_max_vi16(v11);
  for (int i2 = 0; i2 < 16; i2++) {
    v5 = ap_vreduce_add_vu8(v2);
    v17 = ap_vsub_rep_vu8(v7, v19);
    v13 = ap_addi_u32(v4, 32767);
    v1 = ap_vreduce_min_vi16(v22);
    v7 = ap_add_i8(v35, v34);
    v28 = ap_and_i8(v31, v2);
    ;
  }
  v20 = ap_div_u64(v7, ((v27) & 7) | 1);
  v12 = ap_xnor_i32(v8, v19);
  v19 = ap_xnor_u32(v31, v0);
  v30 = ap_vreduce_min_vi16(v30);
  v27 = (ap_word)((unsigned long long)(v33) * (unsigned long long)(v20) + 32768ULL);
  v28 = (ap_word)((unsigned long long)(v22) * (unsigned long long)(v34) + 0ULL);
  for (int i14 = 0; i14 < nlim; i14++) {
    v29 = ap_mul_u4(v25, v6);
    v5 = ap_cmov_ne_u32(v9, v11, v15);
    v26 = ap_dot_vi32(v19, v4);
    v3 = ap_vreduce_add_vu8(v6);
    v7 = ap_addi_i8(v31, 5);
    v33 = ap_nor_u64(v18, v21);
    ;
  }
  for (int i20 = 0; i20 < nloop; i20++) {
    v30 = ap_cmov_ne_u32(v19, v18, v21);
    v12 = ap_nand_u8(v29, v19);
    v31 = ap_vreduce_max_vi8(v17);
    v29 = (ap_word)((unsigned long long)(v12) * (unsigned long long)(v27) + 32768ULL);
    ;
  }
  v31 = ap_vmul_rep_vu8(v0, v11);
  v4 = ap_and_u64(v26, v25);
  v19 = ap_vreduce_min_vi4(v13);
  { long long ix = 0; for (int j = 0; j < 22; j++) { v13 = ap_xor_i64(v4, ap_ldpi_u8((char *)G, &ix, 2)); v10 = ap_xor_i64(v13, j); } }
  v34 = ap_cmov_gt_i16(v12, v23, v19);
  v0 = ap_or_i16(v34, v28);
  v11 = ap_vsub_vu16(v11, v21);
  for (int i31 = 0; i31 < nloop; i31++) {
    v5 = ap_cmov_eq_u32(v11, v27, v22);
    v1 = ap_cmov_le_i16(v17, v12, v31);
    v23 = ap_cmov_le_i4(v25, v10, v8);
    v19 = ap_dot_acc_vi16(v35, v3, v14);
    v33 = ap_cmov_le_i8(v31, v7, v25);
    v18 = (ap_word)((unsigned long long)(v6) * (unsigned long long)(v7) + 255ULL);
    v30 = ap_vsub_vu16(v22, v27);
    v22 = ap_vadd_rep_vi8(v6, v9);
    v7 = ap_slice(v24, 27, 1);
    H[(v22 & 31)] = (unsigned char)(v5);
  }
  q3 = ap_ld_u128((char *)G + (v20 & 3) * 16);
  v16 = ap_addi_i32(v26, 0);
  v20 = ap_vsub_rep_vu32(v1, v4);
  v8 = ap_vreduce_max_vu16(v7);
  v17 = (ap_word)((unsigned long long)(v28) * (unsigned long long)(v18) + 127ULL);
  v31 = ap_vreduce_max_vu16(v5);
  v22 = ap_cmov_ge_i16(v23, v10, v19);
  v14 = ap_ld_u16((char *)G + ((v31 & 7) * 8 + 0));
  v12 = ap_cmov_gt_u16(v4, v35, v7);
  v3 = ap_div_i64(v34, ((v16) & 7) | 1);
  for (int i51 = 0; i51 < nlim; i51++) {
    v7 = ap_addi_u8(v26, -305419896);
    v2 = (ap_word)((unsigned long long)(v9) * (unsigned long long)(v4) + 100ULL);
    v31 = ap_and_i16(v10, v23);
    v33 = ap_vreduce_min_vu16(v2);
    v24 = ap_cmov_ne_i64(v20, v33, v33);
    v32 = (ap_word)((unsigned long long)(v27) * (unsigned long long)(v3) + 0ULL);
    v28 = ap_nor_i32(v34, v16);
    v14 = ap_cmov_le_u16(v15, v16, v22);
    v31 = ap_nor_u8(v29, v11);
  }
  v19 = ap_addi_u64(v11, 128);
  v14 = ap_sub_u16(v12, v0);
  v12 = (ap_word)((unsigned long long)(v13) * (unsigned long long)(v21) + 32767ULL);
  v9 = (ap_word)((unsigned long long)(v31) * (unsigned long long)(v24) + 0ULL);
  for (int i64 = 0; i64 < nloop; i64++) {
    v32 = (ap_word)((unsigned long long)(v20) * (unsigned long long)(v27) + 305419896ULL);
    v13 = ap_or_u32(v20, v22);
    v4 = ap_add_u64(v33, v28);
    ap_st_u8((char *)G + ((v14 & 15) * 8 + 2), v35);
    v28 = ap_and_i16(v3, v10);
    v30 = ap_abs_vi4(v31);
    v18 = (ap_word)((unsigned long long)(v30) * (unsigned long long)(v16) + 5ULL);
    v0 = (ap_word)((unsigned long long)(v21) * (unsigned long long)(v18) + 0ULL);
    v16 = ap_cmov_ge_i32(v15, v34, v27);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29; OUT[30] = v30; OUT[31] = v31; OUT[32] = v32; OUT[33] = v33; OUT[34] = v34; OUT[35] = v35;
  OUT[36] = q0[0] ^ q1[1]; OUT[37] = q2[0] ^ (q3[1] >> 3); return 0; }
