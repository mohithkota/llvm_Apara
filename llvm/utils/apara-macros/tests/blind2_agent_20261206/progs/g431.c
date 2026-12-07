#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[34]; int nloop = 11, nlim = 0;
static const long long INIT[46] = {-139,(long long)0x332df0ccd3e12e03ULL,(long long)0x5ae21a713f87c1d9ULL,(long long)0x656917884b473259ULL,(long long)0xa339c2a013b3e77aULL,-147,(long long)0x837204c52ae60890ULL,177,(long long)0x9d8bb4308cf20d5fULL,(long long)0xf7a3a64c22f855b2ULL,(long long)0x8311d38e85a8dd89ULL,(long long)0xf28bc71e49ae05f0ULL,-257,(long long)0xbadac5deec40dbbbULL,(long long)0xab1198a1f9ed6558ULL,(long long)0x78ec9e9c868d32f6ULL,(long long)0xfc839b6da09ec2feULL,(long long)0x7d2c9120b2388f08ULL,184,(long long)0x971053a91e6acbe8ULL,(long long)0xe22c00bbfb8085dULL,(long long)0x4dd40ca1d71dff34ULL,(long long)0xfcf53ece294194faULL,(long long)0xf50d9368c46f0d6bULL,(long long)0x42a4c86911aff936ULL,261,-272,(long long)0xaf5b1063806484b6ULL,-88,82,(long long)0x7563e37e138f3d68ULL,47,(long long)0x3b56866f03f14976ULL,-197,(long long)0xaa0091267f285a87ULL,(long long)0x5567c7a578823f40ULL,(long long)0x4b547d85b5b29670ULL,-94,(long long)0x8ef807b115ecee74ULL,(long long)0xe4df033781ce59afULL,-234,(long long)0x8798f63d3c490914ULL,(long long)0x171bb8d1247fb96ULL,-74,162,(long long)0xde592dfc3ac9f758ULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v1 = (ap_word)((unsigned long long)(v3) * (unsigned long long)(v5) + 255ULL);
  { long long ix = 0; for (int j = 0; j < 18; j++) { v21 = ap_mul_i64(v28, ap_ldpi_i8((char *)G, &ix, 1)); v23 = ap_xor_i64(v4, j); } }
  ap_st_i8((char *)G + ((v14 & 15) * 8 + 6), v12);
  v22 = ap_div_u32(v13, ((v7) & 7) | 1);
  v27 = (ap_word)((unsigned long long)(v8) * (unsigned long long)(v1) + 32768ULL);
  v9 = ap_vadd_vi8(v0, v5);
  v26 = ap_vsub_vu16(v19, v6);
  v8 = ap_and_u64(v24, v15);
  { long long ix = 124; for (int j = 0; j < 10; j++) { v9 = ap_add_i64(v14, ap_ldpi_i32((char *)G, &ix, -3)); v15 = ap_add_i32(v0, j); } }
  for (int i9 = 0; i9 < nloop; i9++) {
    v19 = ap_cmov_eq_i4(v0, v24, v27);
    v3 = ap_ld_be64((char *)G + (((v28 & 7) * 8) + 0));
    v5 = ap_abs_vi32(v12);
    v17 = ap_sub_i16(v28, v11);
  }
  v23 = ap_xnor_u16(v23, v9);
  v24 = (ap_word)((unsigned long long)(v17) * (unsigned long long)(v19) + 100ULL);
  for (int i15 = 0; i15 < nloop; i15++) {
    { long long ix = 88; v27 = ap_xor_i64(v5, ap_ldpi_u32((char *)G, &ix, -2)); v0 = ap_add_i64(v20, ix); }
    v23 = ap_sub_u32(v23, v27);
    v23 = (ap_word)((unsigned long long)(v13) * (unsigned long long)(v24) + 305419896ULL);
    v2 = ap_abs_vi4(v14);
    v1 = ap_cmov_lt_u16(v18, v27, v4);
    v0 = ap_cmov_ne_i16(v14, v25, v11);
  }
  v11 = ap_xor_u16(v18, v27);
  v15 = ap_sub_i8(v7, v22);
  v9 = ap_cmov_lt_u32(v0, v28, v26);
  { long long ix = 126; for (int j = 0; j < 19; j++) { v15 = ap_xor_i64(v15, ap_ldpi_i16((char *)G, &ix, -3)); v27 = ap_add_i32(v9, j); } }
  { long long ix = 0; for (int j = 0; j < 6; j++) { v28 = ap_mul_i64(v5, ap_ldpi_u32((char *)G, &ix, 3)); v27 = ap_xor_i64(v10, j); } }
  v26 = ap_cmov_ge_u32(v4, v27, v8);
  v23 = ap_addi_i4(v11, 5);
  v8 = ap_cmov_ne_u8(v7, v18, v3);
  v16 = ap_cmov_lt_u16(v26, v14, v25);
  v2 = ap_vadd_rep_vi8(v29, v19);
  for (int i31 = 0; i31 < nloop; i31++) {
    v25 = (ap_word)((unsigned long long)(v7) * (unsigned long long)(v13) + 32767ULL);
    v26 = ap_add_u8(v15, v6);
    if ((v8 & 7) == 0) { v2 = ap_add_i64(v1, v21); } else { v16 = ap_xor_i64(v16, v8); }
    v20 = ap_or_i8(v8, v8);
    v10 = ap_cmov_gt_u8(v20, v25, v6);
    v3 = ap_sub_i64(v20, v20);
  }
  v22 = ap_vreduce_add_vi16(v10);
  v19 = ap_vreduce_max_vi32(v16);
  { long long ix = 0; for (int j = 0; j < 11; j++) { v16 = ap_xor_i64(v12, ap_ldpi_i32((char *)G, &ix, 2)); v1 = ap_xor_i64(v16, j); } }
  for (int i40 = 0; i40 < nlim; i40++) {
    v0 = ap_mul_u16(v4, v10);
    v27 = ap_sub_i64(v6, v25);
    v20 = (ap_word)((unsigned long long)(v24) * (unsigned long long)(v16) + 1ULL);
    v20 = ap_sub_u4(v21, v5);
    v4 = ap_addi_i4(v29, 305419896);
    v1 = ap_vreduce_add_vi16(v14);
    v10 = (ap_word)((unsigned long long)(v23) * (unsigned long long)(v15) + 100ULL);
  }
  v26 = (ap_word)((unsigned long long)(v26) * (unsigned long long)(v8) + 127ULL);
  { long long ix = 126; for (int j = 0; j < 10; j++) { v26 = ap_add_i64(v21, ap_ldpi_i16((char *)G, &ix, -3)); v19 = ap_add_i32(v18, j); } }
  for (int i49 = 0; i49 < 8; i49++) {
    v25 = ap_cmov_ne_i64(v14, v19, v11);
    v13 = ap_xnor_u64(v9, v3);
    v22 = ap_shl_u4(v19, (v23) & 7);
    v23 = ap_vmul_rep_vi8(v5, v5);
    ;
  }
  v23 = ap_abs_vi4(v19);
  v22 = ap_add_i32(v18, v10);
  v11 = (ap_word)((unsigned long long)(v29) * (unsigned long long)(v2) + 100ULL);
  v4 = (ap_word)((unsigned long long)(v26) * (unsigned long long)(v1) + 127ULL);
  v16 = ap_vsub_rep_vu32(v9, v7);
  { long long ix = 120; for (int j = 0; j < 8; j++) { v22 = ap_add_i64(v8, ap_ldpi_i64((char *)G, &ix, -1)); v29 = ap_add_i32(v14, j); } }
  v21 = ap_and_u8(v11, v23);
  { long long ix = 124; for (int j = 0; j < 27; j++) { v18 = ap_mul_i64(v15, ap_ldpi_i32((char *)G, &ix, -1)); v9 = ap_add_i32(v11, j); } }
  v14 = ap_div_i64(v12, ((v28) & 7) | 1);
  v23 = ap_ld_i32((char *)G + ((v29 & 7) * 8 + 0));
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
