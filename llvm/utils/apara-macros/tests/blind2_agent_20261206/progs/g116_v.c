#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[34]; int nloop = 28, nlim = 0;
static volatile const long long INIT[46] = {-177,192,-49,(long long)0x95633b5de1d521dcULL,(long long)0x92a87fe5eef93ebcULL,(long long)0x50af16d4105b03aeULL,228,(long long)0xf70cb2e70e9bbe9cULL,(long long)0x1aeeb87684a2462eULL,149,(long long)0x5d2ff21a8a20484aULL,(long long)0x1443de648e16453fULL,(long long)0x352f128a9f417ea8ULL,(long long)0x43ff7c4d8b2c1d34ULL,83,-259,(long long)0x1391683a19c980aULL,(long long)0xafa040b0c29b8e08ULL,46,-196,(long long)0x506a0fb36944ee25ULL,(long long)0x7b4b8cef5bdce7feULL,(long long)0xcb406c43f5aae7f7ULL,8,92,(long long)0xe2a14d5d09afda1dULL,(long long)0x514286ee293b7813ULL,-44,(long long)0x9b5d615f509d04aULL,(long long)0x813e6d78422352d0ULL,(long long)0x99b8ed819dc961f4ULL,-139,(long long)0xd9dce8de8cc6024aULL,128,154,225,(long long)0x9dc6956063184736ULL,(long long)0xbc2fb277e0d474adULL,(long long)0x4d2768d7a1846b57ULL,(long long)0x1d0fb19d5ad60662ULL,(long long)0x4454df4f70f0b746ULL,300,(long long)0x2cdbc59737bb94b3ULL,82,(long long)0xcc8a01551562d914ULL,287};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_add_i16(v2, v0);
  v3 = ap_or_i16(v2, v3);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_xnor_i16(v0, v3);
  v0 = ap_nand_u8(v0, v2);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v15 = ap_cmov_lt_i8(v19, v22, v16);
  v5 = ap_abs_vu16(v20);
  for (int i2 = 0; i2 < nloop; i2++) {
    v11 = ap_dot_vi4(v17, v24);
    v19 = ap_div_i8(v8, ((v14) & 7) | 1);
    v26 = ap_div_u16(v29, ((v24) & 7) | 1);
    v0 = ap_slice(v2, 36, 14);
    v25 = (ap_word)((unsigned long long)(v12) * (unsigned long long)(v0) + 1ULL);
  }
  v27 = ap_vcast_vi8_from_vu8(v16);
  { long long ix = 0; for (int j = 0; j < 4; j++) { v5 = ap_xor_i64(v6, ap_ldpi_u16((char *)G, &ix, 2)); v27 = ap_xor_i64(v22, j); } }
  for (int i9 = 0; i9 < 8; i9++) {
    v27 = ap_pack_64_32(v23, v24);
    v20 = ap_vcast_vu16_from_vi16(v22);
    v25 = ap_slice(v2, 9, 4);
    v9 = ap_or_u64(v8, v28);
    v1 = ap_xnor_u32(v15, v10);
    v25 = ap_addi_i32(v15, 1);
    v6 = ap_div_i64(v1, ((v5) & 7) | 1);
    v13 = ap_add_u64(v8, v14);
    v20 = ap_cmov_ge_i64(v16, v21, v21);
    v27 = ap_cmov_eq_i8(v20, v17, v21);
  }
  v24 = ap_sub_i4(v3, v26);
  v29 = ap_mul_i64(v20, v7);
  { long long ix = 0; for (int j = 0; j < 4; j++) { v11 = ap_sub_i64(v8, ap_ldpi_i8((char *)G, &ix, 1)); v5 = ap_xor_i64(v26, j); } }
  v8 = ap_vsub_vi32(v15, v25);
  v28 = ap_div_i16(v1, ((v12) & 7) | 1);
  for (int i24 = 0; i24 < nlim; i24++) {
    v17 = ap_dot_vu8(v6, v18);
    v22 = ap_or_u8(v2, v8);
    v12 = ap_vreduce_min_vi16(v20);
    v2 = ap_cmov_ne_i4(v10, v4, v6);
  }
  v3 = ap_vadd_vu32(v22, v26);
  { long long ix = 126; for (int j = 0; j < 20; j++) { v13 = ap_add_i64(v24, ap_ldpi_i16((char *)G, &ix, -3)); v23 = ap_xor_i64(v2, j); } }
  v20 = ap_dot_acc_vi16(v21, v24, v27);
  v25 = ap_slice(v17, 12, 0);
  { long long ix = 124; for (int j = 0; j < 5; j++) { v13 = ap_mul_i64(v16, ap_ldpi_i32((char *)G, &ix, -1)); v26 = ap_xor_i64(v25, j); } }
  v25 = ap_vsub_rep_vu32(v19, v14);
  for (int i34 = 0; i34 < 33; i34++) {
    v25 = ap_cmov_ge_i32(v0, v6, v3);
    q2 = ap_ld_u128((char *)G + (v28 & 3) * 16);
    v8 = ap_div_i32(v20, ((v15) & 7) | 1);
    v28 = ap_slice(v24, 4, 2);
  }
  v26 = ap_addi_u16(v13, 128);
  v28 = ap_dot_acc_vi8(v11, v21, v28);
  v24 = ap_sub_u4(v17, v12);
  { long long ix = 0; for (int j = 0; j < 4; j++) { v12 = ap_mul_i64(v6, ap_ldpi_u8((char *)G, &ix, 1)); v24 = ap_xor_i64(v13, j); } }
  for (int i42 = 0; i42 < nlim; i42++) {
    v20 = ap_slice(v29, 57, 40);
    v15 = ap_addi_u16(v2, -1);
    v5 = ap_or_u64(v0, v3);
    v3 = ap_nand_u16(v24, v12);
    q3 = ap_ld_u128((char *)G + (v16 & 3) * 16);
    if ((v23 & 1) == 0) { v21 = ap_add_i64(v29, v27); } else { v5 = ap_xor_i64(v16, v29); }
    v16 = ap_xor_u16(v28, v4);
    v28 = ap_vreduce_min_vi4(v22);
    ;
  }
  v22 = ap_dot_vi32(v13, v27);
  v29 = ap_abs_vu4(v28);
  { long long ix = 0; for (int j = 0; j < 15; j++) { v24 = ap_add_i64(v2, ap_ldpi_i32((char *)G, &ix, 2)); v28 = ap_xor_i64(v20, j); } }
  q3[1] = v15; v2 = ap_xor_i64(q2[1], v29);
  v27 = ap_ld_be64((char *)G + (((v22 & 7) * 8) + 0));
  for (int i55 = 0; i55 < nloop; i55++) {
    v28 = ap_ld_u8((char *)G + ((v0 & 15) * 8 + 2));
    ap_st_u8((char *)G + ((v26 & 15) * 8 + 0), v20);
    v26 = ap_shl_u8(v16, (v13) & 7);
    v14 = ap_vadd_rep_vi8(v29, v5);
    v23 = ap_or_i16(v18, v27);
    v4 = ap_dot_vu4(v17, v0);
    ;
  }
  v8 = ap_cmov_ne_u8(v19, v11, v15);
  v12 = ap_div_i32(v2, ((v26) & 7) | 1);
  for (int i63 = 0; i63 < nloop; i63++) {
    v8 = ap_slice(v7, 43, 20);
    v19 = ap_cmov_lt_u8(v16, v21, v5);
    v23 = ap_add_i8(v24, v8);
    ap_st_i8((char *)G + ((v9 & 3) * 8 + 6), v0);
    v10 = ap_shl_i32(v3, (v25) & 7);
    v24 = ap_vsub_vu32(v23, v10);
    v24 = ap_cmov_ne_u16(v1, v6, v29);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
