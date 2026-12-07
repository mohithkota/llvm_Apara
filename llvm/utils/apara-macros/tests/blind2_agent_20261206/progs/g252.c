#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[34]; int nloop = 27, nlim = 34;
static const long long INIT[46] = {(long long)0x56ae2df031be1a70ULL,(long long)0x437cda717df756d9ULL,(long long)0xbb852b8fc70be40eULL,(long long)0x98be50edc54ddeb8ULL,(long long)0xc17064667e036f06ULL,-217,-260,(long long)0xcf00bebab5735f3dULL,(long long)0x973074a1a068af54ULL,(long long)0xa9eb6c2c5fc92044ULL,(long long)0x14dfdd13f1f8a9deULL,219,(long long)0x18ce284e4e87772cULL,(long long)0xb0d2974362ec7b5ULL,(long long)0xa7b7db5823cdba99ULL,15,(long long)0xda8391343ea66a93ULL,242,(long long)0x89b47ee4acc58304ULL,(long long)0x226aee061e921b00ULL,(long long)0x580d60de67355a83ULL,228,-3,(long long)0x7d163d8284ea7e8ULL,(long long)0x15abe3e5783b4c37ULL,(long long)0xae53732df72b8fcfULL,-220,-98,(long long)0x6a147c2690b29269ULL,(long long)0xdbf51157b6410ebULL,(long long)0xf3b416156fc8fb64ULL,(long long)0x4f519144e8755bbULL,(long long)0xcd7205d941ab5767ULL,(long long)0x8e8ae7cbf6e5889fULL,(long long)0xd722df1238f03acaULL,272,(long long)0xa36e478bd73885dbULL,(long long)0xef850bec63c2e2a9ULL,(long long)0xdfedef14d51ff5b8ULL,-136,(long long)0xd8717851803e2388ULL,-118,-264,(long long)0xc74ff96354321773ULL,-206,(long long)0x3aa6ed61289a0ec1ULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < nloop; i0++) {
    v7 = ap_mul_u32(v12, v28);
    if ((v1 & 7) == 0) { v14 = ap_add_i64(v13, v17); } else { v4 = ap_xor_i64(v19, v13); }
    v12 = ap_vcast_vi32_from_vu32(v7);
    v16 = ap_vmul_rep_vi32(v16, v0);
  }
  v28 = ap_vsub_vi32(v28, v9);
  v11 = ap_pack_64_32(v20, v29);
  { long long ix = 0; for (int j = 0; j < 18; j++) { v7 = ap_xor_i64(v22, ap_ldpi_u16((char *)G, &ix, 1)); v20 = ap_xor_i64(v24, j); } }
  v6 = ap_sub_i64(v21, v15);
  { long long ix = 127; for (int j = 0; j < 4; j++) { v3 = ap_mul_i64(v3, ap_ldpi_u8((char *)G, &ix, -1)); v22 = ap_add_i32(v9, j); } }
  { long long ix = 127; for (int j = 0; j < 22; j++) { v8 = ap_sub_i64(v0, ap_ldpi_u8((char *)G, &ix, -1)); v9 = ap_xor_i64(v22, j); } }
  v7 = ap_ld_u8((char *)G + ((v17 & 7) * 8 + 5));
  v1 = ap_sub_i32(v9, v14);
  v22 = ap_vreduce_max_vi4(v10);
  v10 = ap_div_i32(v1, ((v5) & 7) | 1);
  v23 = ap_nand_u8(v15, v19);
  for (int i15 = 0; i15 < nlim; i15++) {
    v22 = v11 ^ ap_set(2, 55316);
    v29 = ap_cmov_ne_i32(v8, v29, v18);
    v16 = ap_ld_i16((char *)G + ((v11 & 3) * 8 + 0));
    v0 = ap_xnor_i16(v12, v23);
    ;
  }
  q0 = ap_ld_u128((char *)G + (v19 & 3) * 16);
  v16 = ap_vmul_vu32(v24, v25);
  { long long ix = 64; v17 = ap_xor_i64(v1, ap_ldpi_i8((char *)G, &ix, -3)); v2 = ap_add_i64(v26, ix); }
  v4 = ap_vcast_vi16_from_vu16(v5);
  v27 = ap_vmul_vi32(v14, v4);
  for (int i24 = 0; i24 < nloop; i24++) {
    v29 = ap_dot_acc_vu8(v2, v22, v25);
    v28 = ap_dot_vu4(v21, v13);
    q1 = ap_ld_u128((char *)G + (v12 & 3) * 16);
    v5 = ap_ld_i8((char *)G + ((v13 & 15) * 8 + 0));
    v9 = ap_ld_be32((char *)G + (((v12 & 7) * 8) + 0));
    v26 = ap_vreduce_min_vi16(v8);
  }
  for (int i30 = 0; i30 < nlim; i30++) {
    v6 = ap_cmov_ge_i32(v6, v1, v0);
    v28 = ap_addi_i32(v24, 0);
    v21 = ap_addi_i32(v15, 127);
    v7 = ap_pack_64_32(v11, v27);
    ;
  }
  { long long ix = 127; for (int j = 0; j < 8; j++) { v22 = ap_mul_i64(v19, ap_ldpi_u8((char *)G, &ix, -1)); v29 = ap_add_i32(v18, j); } }
  v12 = ap_addi_u16(v26, 128);
  { long long ix = 124; for (int j = 0; j < 7; j++) { v4 = ap_xor_i64(v5, ap_ldpi_u32((char *)G, &ix, -2)); v19 = ap_add_i32(v4, j); } }
  for (int i37 = 0; i37 < nlim; i37++) {
    v28 = ap_vmul_rep_vu8(v23, v4);
    v19 = ap_slice(v29, 56, 13);
    v17 = ap_shl_i64(v21, (v11) & 7);
    v8 = ap_or_i8(v14, v14);
    v15 = ap_add_u8(v12, v10);
    v16 = ap_nand_u64(v29, v22);
    ;
  }
  v15 = ap_dot_acc_vu4(v2, v13, v4);
  v20 = ap_shl_u64(v25, (v26) & 7);
  v18 = ap_ld_i32((char *)G + ((v10 & 3) * 8 + 0));
  v3 = ap_vsub_rep_vi32(v16, v20);
  v15 = ap_nor_i16(v6, v7);
  for (int i48 = 0; i48 < nloop; i48++) {
    v21 = ap_xnor_u8(v19, v18);
    v1 = ap_cmov_lt_u32(v19, v29, v12);
    { ap_u256 w = ap_ld_u256((char *)G + (v6 & 1) * 32); w[3] = v11; ap_st_u256((char *)G + (v28 & 1) * 32, w); v18 = ap_pack_64_16(w); }
    v23 = ap_nand_i4(v22, v2);
    v9 = ap_nor_i4(v4, v15);
    v16 = ap_addi_u64(v28, -100);
    if ((v28 & 1) != 1) { v19 = ap_add_i64(v22, v8); } else { v20 = ap_xor_i64(v17, v4); }
    v12 = ap_nor_u32(v17, v19);
    ap_st_u64((char *)G + ((v20 & 15) * 8 + 0), v5);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
