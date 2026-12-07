#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[34]; int nloop = 36, nlim = 13;
static const long long INIT[46] = {(long long)0xec096db838d86997ULL,-4,-201,79,-195,(long long)0x53eab4ef1f2fff16ULL,-233,(long long)0x7613accc869010a9ULL,-193,(long long)0x15519fc78582b713ULL,(long long)0x2b6f558ede5c547fULL,(long long)0x650217556ec86025ULL,-121,(long long)0x5556be38c499a95cULL,(long long)0x7fb66d56e5f3277dULL,(long long)0xba32132fdf448cacULL,(long long)0xfdbc84caa1d38b19ULL,(long long)0x84340c332d66b653ULL,(long long)0xe1dcc04ebeff1578ULL,(long long)0xd19ba744a05c3caULL,(long long)0x9e13e511df89f2fULL,(long long)0x1435b21283b0bf4dULL,(long long)0x632c66b0a668c5afULL,-139,(long long)0x22db34251402f598ULL,20,(long long)0x397d6dac7cf5eb1fULL,263,145,-141,(long long)0xf64ecf2ae8926b2eULL,285,(long long)0x1c5ab52f4de4c17cULL,(long long)0xe3e86e8c467fd156ULL,(long long)0x95e4c87758c0c3f4ULL,(long long)0xa3c9babf7850671fULL,(long long)0xc5293214626f2165ULL,(long long)0x8eea5982493024f6ULL,100,(long long)0xcaf587ad2dc0fbdaULL,(long long)0x4ca55158ccc8803eULL,(long long)0xf089fe12a0a7287ULL,(long long)0xd8a53583e3f1ba2cULL,-114,-95,-31};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v7 = ap_cmov_lt_u8(v24, v29, v7);
  v19 = ap_addi_u64(v13, 65535);
  v14 = ap_cmov_eq_i32(v5, v25, v27);
  for (int i3 = 0; i3 < 33; i3++) {
    v6 = ap_div_i32(v15, ((v18) & 7) | 1);
    v27 = ap_vreduce_max_vu4(v7);
    v17 = ap_vadd_rep_vi32(v4, v16);
    v27 = (ap_word)((unsigned long long)(v19) * (unsigned long long)(v27) + 0ULL);
    v3 = ap_cmov_gt_u32(v0, v28, v24);
    v25 = ap_cmov_ne_i32(v12, v14, v22);
    ;
  }
  q0 = ap_ld_u128((char *)G + (v1 & 3) * 16);
  v10 = ap_vreduce_add_vu32(v5);
  v8 = ap_div_u8(v16, ((v25) & 7) | 1);
  { long long ix = 0; for (int j = 0; j < 17; j++) { v6 = ap_xor_i64(v25, ap_ldpi_i8((char *)G, &ix, 3)); v29 = ap_add_i32(v22, j); } }
  v2 = ap_cmov_eq_u32(v14, v12, v29);
  v3 = (ap_word)((unsigned long long)(v20) * (unsigned long long)(v21) + 5ULL);
  v6 = ap_vsub_vu32(v23, v13);
  { long long ix = 124; for (int j = 0; j < 8; j++) { v20 = ap_xor_i64(v23, ap_ldpi_i32((char *)G, &ix, -2)); v4 = ap_xor_i64(v5, j); } }
  v7 = ap_vmul_rep_vu16(v27, v19);
  v15 = ap_cmov_eq_i16(v5, v20, v6);
  for (int i19 = 0; i19 < nloop; i19++) {
    v22 = v11 ^ ap_set(5, 16002);
    v20 = ap_shl_i8(v22, (v7) & 7);
    v2 = ap_cmov_gt_i8(v14, v15, v4);
    v10 = (ap_word)((unsigned long long)(v29) * (unsigned long long)(v4) + 1ULL);
    v6 = (ap_word)((unsigned long long)(v14) * (unsigned long long)(v18) + 100ULL);
    v0 = (ap_word)((unsigned long long)(v27) * (unsigned long long)(v4) + 32767ULL);
    v20 = ap_xor_u8(v27, v0);
    v13 = ap_vmul_rep_vu16(v10, v28);
    v11 = v5 ^ ap_set(7, 31828);
    v25 = ap_dot_vi16(v29, v7);
  }
  v6 = ap_div_u4(v12, ((v15) & 7) | 1);
  { long long ix = 0; for (int j = 0; j < 5; j++) { v14 = ap_mul_i64(v4, ap_ldpi_u8((char *)G, &ix, 2)); v3 = ap_add_i32(v10, j); } }
  v26 = ap_cmov_gt_i16(v19, v9, v29);
  v20 = ap_nand_u32(v28, v26);
  v18 = ap_cmov_le_i8(v21, v24, v20);
  { long long ix = 0; for (int j = 0; j < 16; j++) { v12 = ap_add_i64(v12, ap_ldpi_i8((char *)G, &ix, 3)); v12 = ap_xor_i64(v21, j); } }
  v18 = ap_vmul_vu32(v12, v24);
  for (int i36 = 0; i36 < nloop; i36++) {
    { int c = 0; while (c < 6 && ap_and_i8(v7, v14) != 0) { v16 = ap_shr_i8(v27, 1); v13 = ap_add_i64(v3, c); c++; } }
    v29 = ap_div_i32(v18, ((v14) & 7) | 1);
    ap_st_u8(H + ((v20 & 7) * 4 / 1) * 1, v11);
    v11 = ap_vreduce_min_vi16(v13);
    v4 = ap_cmov_lt_u4(v4, v14, v13);
    ;
  }
  v5 = ap_vadd_vi16(v16, v1);
  v12 = ap_vreduce_mul_vi32(v24);
  v25 = ap_vreduce_add_vi16(v12);
  for (int i44 = 0; i44 < 8; i44++) {
    v14 = ap_abs_vi16(v2);
    v23 = ap_cmov_gt_u16(v9, v21, v7);
    v23 = ap_cmov_ne_u8(v26, v29, v17);
    v5 = (ap_word)((unsigned long long)(v9) * (unsigned long long)(v3) + 1ULL);
    v17 = ap_or_u4(v26, v27);
    v7 = ap_shr_i16(v17, (v18) & 7);
    v18 = ap_vsub_vi16(v28, v22);
    v23 = ap_vsub_vu8(v0, v7);
    v1 = ap_cmov_gt_i4(v25, v22, v10);
  }
  v21 = (ap_word)((unsigned long long)(v17) * (unsigned long long)(v8) + 127ULL);
  v10 = ap_vmul_rep_vu16(v19, v15);
  v4 = ap_vadd_vi32(v20, v19);
  v29 = ap_cmov_ge_u32(v2, v8, v19);
  v3 = ap_sub_u64(v2, v14);
  v25 = ap_ld_be64((char *)G + (((v12 & 7) * 8) + 0));
  v26 = ap_vreduce_min_vu32(v28);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
