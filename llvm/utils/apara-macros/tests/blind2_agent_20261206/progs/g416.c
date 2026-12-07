#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[34]; int nloop = 27, nlim = 32;
static const long long INIT[46] = {(long long)0xb7d498c4b742da5eULL,(long long)0x9f3c700aa493e279ULL,-261,(long long)0xa0be87795500a6a5ULL,-251,202,(long long)0xffe0305d3943a2ecULL,(long long)0x21101a8e9165142ULL,3,(long long)0xc07a709693073b09ULL,(long long)0x9cf9a9655ad4caccULL,(long long)0xe3fc39f97cc76540ULL,(long long)0x7d7b753db1bd2968ULL,-76,(long long)0x2d79fffde2675a61ULL,-101,(long long)0xa4e08e3fea98e789ULL,(long long)0xda3aa2fd9cafee0fULL,-122,285,(long long)0x5cf46f0301ca62b1ULL,-274,(long long)0x62dab73c84013f0ULL,(long long)0x5055d9e6ff92d8a6ULL,(long long)0x855db6f28da928c0ULL,-117,101,(long long)0x860aec4223083e31ULL,(long long)0x1bd09164bf49b31ULL,(long long)0xee55989a5a3b51e1ULL,(long long)0xbdccebbb96a4de86ULL,195,207,-22,-260,173,57,19,(long long)0x42c798a2e34c08d5ULL,(long long)0x3dfef598ee70f66ULL,215,(long long)0x4b17e94e9753a12cULL,(long long)0xbf8054359e25d5fULL,47,(long long)0x68c1f4b4ac51fd33ULL,(long long)0x5b1d63ad0665c723ULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v22 = ap_cmov_lt_u32(v11, v23, v6);
  v21 = ap_xor_u16(v25, v3);
  v5 = ap_cmov_ne_i16(v7, v20, v26);
  { long long ix = 127; for (int j = 0; j < 7; j++) { v19 = ap_mul_i64(v8, ap_ldpi_u8((char *)G, &ix, -1)); v10 = ap_add_i32(v26, j); } }
  v6 = ap_mul_i32(v22, v12);
  v17 = (ap_word)((unsigned long long)(v20) * (unsigned long long)(v1) + 0ULL);
  v25 = ap_cmov_le_i32(v5, v5, v2);
  v14 = ap_shr_i8(v26, (v24) & 7);
  v3 = ap_shr_u16(v0, (v2) & 7);
  { long long ix = 0; for (int j = 0; j < 12; j++) { v8 = ap_sub_i64(v29, ap_ldpi_i32((char *)G, &ix, 2)); v24 = ap_xor_i64(v18, j); } }
  { long long ix = 120; for (int j = 0; j < 14; j++) { v22 = ap_xor_i64(v25, ap_ldpi_i64((char *)G, &ix, -1)); v15 = ap_add_i32(v12, j); } }
  v24 = ap_ld_be32((char *)G + (((v19 & 7) * 8) + 0));
  v20 = (ap_word)((unsigned long long)(v21) * (unsigned long long)(v18) + 5ULL);
  v13 = ap_addi_u4(v8, 128);
  for (int i14 = 0; i14 < nloop; i14++) {
    v14 = ap_vreduce_min_vu16(v5);
    v12 = ap_cmov_le_u8(v15, v16, v2);
    v13 = ap_cmov_lt_i8(v25, v22, v4);
    v22 = (ap_word)((unsigned long long)(v17) * (unsigned long long)(v21) + 305419896ULL);
    v10 = ap_abs_vu4(v5);
    v17 = ap_nand_i4(v26, v19);
  }
  for (int i20 = 0; i20 < nlim; i20++) {
    v1 = (ap_word)((unsigned long long)(v6) * (unsigned long long)(v18) + 65535ULL);
    v13 = ap_vmul_vu32(v26, v1);
    v2 = (ap_word)((unsigned long long)(v25) * (unsigned long long)(v14) + 128ULL);
    v28 = ap_dot_vu4(v11, v29);
    v11 = ap_vadd_rep_vi32(v29, v10);
    v0 = (ap_word)((unsigned long long)(v27) * (unsigned long long)(v1) + 65535ULL);
    v7 = ap_cmov_gt_u32(v6, v9, v14);
    v10 = ap_and_u64(v20, v0);
    v5 = ap_vreduce_min_vu16(v19);
  }
  for (int i29 = 0; i29 < nloop; i29++) {
    v13 = ap_cmov_ge_i4(v17, v6, v27);
    v7 = ap_abs_vi4(v22);
    v25 = ap_nor_i8(v9, v29);
    v3 = (ap_word)((unsigned long long)(v12) * (unsigned long long)(v15) + 1ULL);
    v0 = ap_vreduce_mul_vu32(v6);
    ;
  }
  for (int i34 = 0; i34 < nloop; i34++) {
    v4 = (ap_word)((unsigned long long)(v21) * (unsigned long long)(v3) + 32768ULL);
    v6 = ap_cmov_lt_i8(v4, v28, v8);
    v22 = ap_and_i4(v28, v17);
    v15 = ap_vmul_rep_vi16(v15, v4);
    v7 = (ap_word)((unsigned long long)(v4) * (unsigned long long)(v28) + 1ULL);
    v13 = (ap_word)((unsigned long long)(v29) * (unsigned long long)(v3) + 100ULL);
  }
  v16 = ap_slice(v7, 36, 9);
  v13 = ap_cmov_gt_u16(v11, v8, v12);
  for (int i42 = 0; i42 < nloop; i42++) {
    v21 = ap_sub_u32(v21, v5);
    v22 = ap_vadd_rep_vu16(v20, v25);
    v1 = ap_addi_i64(v4, -1);
    v4 = ap_vreduce_min_vu16(v19);
  }
  v18 = ap_or_i16(v16, v14);
  v22 = (ap_word)((unsigned long long)(v23) * (unsigned long long)(v1) + 1ULL);
  for (int i48 = 0; i48 < 16; i48++) {
    v0 = (ap_word)((unsigned long long)(v10) * (unsigned long long)(v15) + 65535ULL);
    v10 = (ap_word)((unsigned long long)(v14) * (unsigned long long)(v25) + 5ULL);
    v10 = ap_mul_u8(v15, v11);
    v13 = ap_cmov_eq_i16(v4, v12, v3);
    v13 = ap_vreduce_add_vi16(v28);
    v19 = ap_dot_vu16(v4, v14);
    v26 = ap_cmov_ge_u4(v10, v2, v9);
    v28 = ap_xnor_i8(v19, v2);
    v18 = ap_addi_i32(v3, 5);
    v1 = ap_cmov_lt_i64(v27, v28, v0);
  }
  v14 = (ap_word)((unsigned long long)(v4) * (unsigned long long)(v23) + 128ULL);
  v23 = ap_addi_i64(v19, -32768);
  v0 = ap_vmul_rep_vu32(v9, v29);
  for (int i61 = 0; i61 < 8; i61++) {
    v22 = (ap_word)((unsigned long long)(v16) * (unsigned long long)(v1) + 32767ULL);
    v1 = ap_vmul_vi32(v25, v24);
    v3 = ap_cmov_gt_i32(v10, v28, v7);
    v7 = (ap_word)((unsigned long long)(v22) * (unsigned long long)(v0) + 0ULL);
    if ((v25 & 7) != 0) { v25 = ap_add_i64(v4, v14); } else { v10 = ap_xor_i64(v20, v16); }
    v26 = ap_vmul_vi32(v3, v20);
    v4 = ap_ld_be32((char *)G + (((v24 & 7) * 8) + 0));
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
