#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[34]; int nloop = 26, nlim = 2;
static volatile const long long INIT[46] = {108,37,-63,(long long)0x27354bea8c6880c5ULL,(long long)0x46718b25c99c606fULL,(long long)0xf0e499a9c81e74c8ULL,(long long)0x986b8a88bae148c7ULL,-163,-35,(long long)0xbfbdadb642c31880ULL,-205,132,(long long)0x2ccd6e19947a4a91ULL,-53,(long long)0x40acbba80d7dfbbaULL,34,20,(long long)0xca3484249eafea91ULL,-197,-151,(long long)0x28a64319c14bfb58ULL,(long long)0xa233720a2f215cf8ULL,49,(long long)0x5dd5f2469a6918b8ULL,149,(long long)0x2653c5195a47b62cULL,233,(long long)0xacb4ae9ee0d68035ULL,-79,(long long)0x36119a5827cb8198ULL,(long long)0x38725ec0eaceefbaULL,(long long)0xab49c7e715d8d8ccULL,-138,-299,71,(long long)0x25a1918f030d36e2ULL,-110,(long long)0xadb579bf600ab2e7ULL,(long long)0xcd5f78206252ed5bULL,17,(long long)0x34e7da8080b04b8aULL,(long long)0x5fa39c119df085eeULL,(long long)0xb02e099db5d86806ULL,(long long)0x724c9b58bca6bacaULL,184,9};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_nor_i32(v0, v3);
  v3 = ap_nand_i64(v0, v0);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_xor_u32(v2, v2);
  v3 = ap_nand_i16(v2, v2);
  v0 = ap_xnor_i4(v2, v3);
  v3 = ap_xor_i4(v0, v3);
  v0 = ap_add_u16(v3, v3);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v27 = ap_xnor_i64(v1, v18);
  { long long ix = 127; for (int j = 0; j < 21; j++) { v17 = ap_mul_i64(v9, ap_ldpi_i8((char *)G, &ix, -2)); v24 = ap_add_i32(v2, j); } }
  v9 = ap_div_u8(v17, ((v5) & 7) | 1);
  v11 = ap_slice(v22, 45, 26);
  { long long ix = 124; for (int j = 0; j < 3; j++) { v9 = ap_xor_i64(v19, ap_ldpi_i32((char *)G, &ix, -3)); v22 = ap_add_i32(v17, j); } }
  v0 = ap_vadd_vu16(v0, v29);
  v16 = ap_vcast_vi16_from_vu16(v12);
  for (int i7 = 0; i7 < nlim; i7++) {
    v26 = ap_or_i64(v14, v23);
    v8 = ap_vadd_vi32(v17, v20);
    if ((v27 & 1) == 1) { v20 = ap_add_i64(v27, v17); } else { v14 = ap_xor_i64(v25, v25); }
    v15 = ap_dot_acc_vi32(v2, v18, v18);
    v16 = ap_ld_i8((char *)G + ((v9 & 7) * 8 + 3));
  }
  { long long ix = 0; for (int j = 0; j < 4; j++) { v13 = ap_mul_i64(v7, ap_ldpi_u8((char *)G, &ix, 1)); v11 = ap_xor_i64(v7, j); } }
  ap_st_u8((char *)G + ((v22 & 3) * 8 + 6), v1);
  v3 = ap_ld_i16((char *)G + ((v10 & 3) * 8 + 4));
  { long long ix = 120; for (int j = 0; j < 5; j++) { v1 = ap_sub_i64(v0, ap_ldpi_i64((char *)G, &ix, -3)); v13 = ap_xor_i64(v25, j); } }
  { long long ix = 127; for (int j = 0; j < 4; j++) { v23 = ap_mul_i64(v22, ap_ldpi_i8((char *)G, &ix, -2)); v5 = ap_xor_i64(v22, j); } }
  v7 = ap_vcast_vi32_from_vu32(v9);
  for (int i18 = 0; i18 < nloop; i18++) {
    v4 = ap_vcast_vu32_from_vi32(v23);
    v20 = v3 ^ ap_set(7, 48299);
    v7 = ap_slice(v17, 25, 25);
    v26 = ap_dot_acc_vi8(v9, v10, v16);
    v26 = ap_vcast_vu16_from_vi16(v15);
    ap_st_u128((char *)G + (v21 & 3) * 16, q2);
    v1 = ap_ld_i64((char *)G + ((v7 & 7) * 8 + 0));
    q1 = ap_ld_u128((char *)G + (v24 & 3) * 16);
    v11 = ap_vadd_vi8(v20, v5);
    v8 = ap_cmov_ge_i8(v12, v9, v11);
  }
  for (int i28 = 0; i28 < nloop; i28++) {
    v19 = ap_vsub_rep_vi32(v3, v16);
    if ((v15 & 3) == 0) { v16 = ap_add_i64(v5, v16); } else { v26 = ap_xor_i64(v18, v11); }
    ap_st_u16((char *)G + ((v1 & 15) * 8 + 6), v20);
    v21 = ap_vcast_vi8_from_vu8(v18);
    v5 = ap_sub_i32(v19, v1);
    v14 = ap_or_u4(v27, v18);
  }
  v13 = ap_xnor_i32(v17, v6);
  v0 = ap_cmov_ge_u4(v11, v12, v16);
  v18 = ap_or_i8(v21, v18);
  for (int i37 = 0; i37 < 16; i37++) {
    v2 = ap_vcast_vu16_from_vi16(v26);
    ap_st_i8((char *)G + ((v22 & 3) * 8 + 0), v9);
    ap_st_i64((char *)G + ((v12 & 15) * 8 + 0), v2);
    v9 = ap_shr_i64(v27, (v7) & 7);
    v4 = ap_shr_u8(v4, (v22) & 7);
    ap_st_u128((char *)G + (v14 & 3) * 16, q1);
  }
  v28 = h0(v4, v12);
  v4 = ap_addi_u4(v0, 65535);
  v7 = ap_xor_u64(v22, v9);
  v26 = ap_ld_be32((char *)G + (((v22 & 7) * 8) + 0));
  v9 = ap_vmul_vu16(v14, v1);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
