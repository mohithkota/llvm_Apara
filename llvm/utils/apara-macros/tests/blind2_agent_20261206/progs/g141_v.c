#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[34]; int nloop = 39, nlim = 11;
static volatile const long long INIT[46] = {(long long)0x6afff47659c43dULL,274,(long long)0xe652fc35faf7e321ULL,(long long)0x44bcdccd3d1cc92dULL,(long long)0xbdf6ccfe9e61bc3fULL,(long long)0x2f4265ed8b238e97ULL,(long long)0x5c17164d58313b09ULL,(long long)0xbf2fd55b9bc220a9ULL,(long long)0x8a586de1797a71aaULL,(long long)0x45035f8f7a9bfa95ULL,(long long)0xd80529f484821bf3ULL,(long long)0xc0c3b2a95df895f1ULL,(long long)0x8d5ff5509a60cd53ULL,(long long)0xa2c6c81ff1a2705fULL,(long long)0x19a73a390433e90fULL,(long long)0x5306439b06ac3197ULL,(long long)0xd7cd49e28e6c0856ULL,108,(long long)0x938d93642f93ae35ULL,(long long)0x86b56afb619481a2ULL,(long long)0xd4edecba13abe9fcULL,(long long)0x50d5f29157168f0eULL,(long long)0x44a41b7dd04c80a7ULL,-275,(long long)0x3aa3424854413d13ULL,-287,(long long)0x11aeb31cb4210f52ULL,(long long)0x8bf8e1236ec33e2bULL,(long long)0x5d1b13912e4fb9c3ULL,(long long)0x4baf6de7233c2b2dULL,91,(long long)0xe904f324c3ada60dULL,(long long)0xa22fb3a4dfeb279fULL,(long long)0x4d1d9febb781e974ULL,83,(long long)0xb0e7b0c02e74120cULL,-120,-140,(long long)0x9bddfb744ec0615bULL,(long long)0x8d7b377172f1b862ULL,-119,(long long)0xf43d9b98fc72abaaULL,114,(long long)0xf00587c6c5abbc4bULL,(long long)0x789e94bb19cd658ULL,87};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v4 = ap_or_i4(v13, v8);
  v9 = ap_ld_be32((char *)G + (((v12 & 7) * 8) + 0));
  v15 = ap_vreduce_mul_vi32(v2);
  { long long ix = 0; for (int j = 0; j < 12; j++) { v20 = ap_add_i64(v10, ap_ldpi_u8((char *)G, &ix, 3)); v8 = ap_xor_i64(v4, j); } }
  v13 = ap_vmul_rep_vi32(v8, v18);
  { long long ix = 0; for (int j = 0; j < 22; j++) { v0 = ap_xor_i64(v20, ap_ldpi_i16((char *)G, &ix, 1)); v24 = ap_add_i32(v27, j); } }
  for (int i6 = 0; i6 < nloop; i6++) {
    v26 = ap_nor_i8(v8, v28);
    v0 = ap_div_i16(v15, ((v13) & 7) | 1);
    v2 = ap_nor_i8(v12, v28);
    v0 = ap_cmov_ge_i4(v7, v3, v29);
    v14 = ap_mul_u16(v17, v29);
    v22 = ap_div_i4(v12, ((v21) & 7) | 1);
    v24 = ap_mul_u16(v13, v11);
    v18 = ap_dot_vu32(v23, v14);
    if ((v2 & 3) == 1) { v25 = ap_add_i64(v3, v15); } else { v12 = ap_xor_i64(v16, v7); }
  }
  v22 = ap_mul_u16(v22, v29);
  for (int i16 = 0; i16 < nlim; i16++) {
    ap_st_i8((char *)G + ((v13 & 3) * 8 + 3), v28);
    v27 = ap_addi_u32(v13, 255);
    v10 = ap_shl_u4(v24, (v0) & 7);
    ap_st_i32((char *)G + ((v22 & 7) * 8 + 4), v5);
    v1 = ap_vmul_rep_vu16(v1, v26);
    ;
  }
  v4 = ap_nor_i64(v7, v17);
  { long long ix = 126; for (int j = 0; j < 3; j++) { v25 = ap_xor_i64(v27, ap_ldpi_i16((char *)G, &ix, -1)); v16 = ap_add_i32(v13, j); } }
  ap_st_i32((char *)G + ((v15 & 15) * 8 + 4), v21);
  v24 = ap_cmov_lt_i8(v28, v29, v13);
  v25 = ap_cmov_ge_u16(v17, v3, v1);
  v12 = ap_cmov_le_i64(v23, v20, v4);
  for (int i27 = 0; i27 < nlim; i27++) {
    v28 = ap_nor_i32(v20, v0);
    v18 = ap_vsub_rep_vi32(v12, v22);
    ap_st_i64((char *)G + ((v5 & 7) * 8 + 0), v21);
    if ((v27 & 7) == 1) { v26 = ap_add_i64(v3, v22); } else { v13 = ap_xor_i64(v10, v15); }
    v26 = ap_addi_i4(v9, -100);
    v9 = ap_addi_i32(v0, 128);
    v11 = ap_shl_i16(v1, (v9) & 7);
    ;
  }
  v29 = ap_vmul_rep_vi16(v17, v12);
  { long long ix = 112; v3 = ap_xor_i64(v23, ap_ldpi_u32((char *)G, &ix, -2)); v1 = ap_add_i64(v25, ix); }
  v5 = ap_add_u4(v3, v6);
  for (int i37 = 0; i37 < 16; i37++) {
    v20 = ap_add_u8(v15, v6);
    v4 = ap_addi_i16(v29, 127);
    { long long ix = 48; v22 = ap_xor_i64(v17, ap_ldpi_u8((char *)G, &ix, 3)); v11 = ap_add_i64(v13, ix); }
    v19 = ap_addi_i16(v24, -1);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
