#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[34]; int nloop = 19, nlim = 14;
static const long long INIT[46] = {191,(long long)0xb3749facecb8d19bULL,192,(long long)0x75e4f61f0c94f3c7ULL,189,-224,(long long)0xca449388b6256fadULL,(long long)0xd4ae57d903068711ULL,-34,(long long)0xe82ba2c1fc757eaaULL,111,(long long)0x592e3afabf91f773ULL,175,(long long)0x275769d16a9178afULL,(long long)0x7d95760ad0489fc0ULL,(long long)0x44975709618e1843ULL,117,(long long)0x88bde37f4415932dULL,-75,(long long)0xd6d17d24f4c49296ULL,(long long)0xca9251b0dd4cdff4ULL,(long long)0x827fdff0dc80af0cULL,(long long)0x3dcc0e825bfe9604ULL,(long long)0xf855020ef24a7f47ULL,(long long)0x8d3610b5654fc170ULL,(long long)0x9a2c7f010b76e8eeULL,195,(long long)0xac28e1c805648c59ULL,(long long)0xc110244db665fb4fULL,(long long)0x106e8c268beef344ULL,(long long)0xdd7c6a7d39dfd0fULL,(long long)0x43f04aa6d36a3ccfULL,(long long)0x5ea28ed06a2e9b53ULL,(long long)0x3e79243fcfbc10b2ULL,-172,(long long)0xf1e2bca50041912dULL,(long long)0x71501bd661981e7cULL,(long long)0x674dcc3de23088f5ULL,(long long)0x993435fcbf4ee1e7ULL,(long long)0x2245c1d25ffa0f5fULL,-145,(long long)0x756880212ce6ea1ULL,(long long)0xb06eca8ffc8d787fULL,-216,(long long)0xd07770af0c00a2b5ULL,(long long)0x96c33b66d7893930ULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v26 = ap_vmul_rep_vu16(v4, v1);
  v27 = ap_slice(v15, 32, 25);
  v25 = ap_mul_i32(v6, v29);
  v2 = ap_ld_be64((char *)G + (((v24 & 7) * 8) + 0));
  v9 = ap_ld_u32((char *)G + ((v27 & 15) * 8 + 0));
  { long long ix = 0; v26 = ap_xor_i64(v14, ap_ldpi_u8((char *)G, &ix, 2)); v13 = ap_add_i64(v29, ix); }
  v4 = ap_vreduce_add_vu32(v14);
  v26 = ap_vmul_rep_vi32(v12, v12);
  v3 = ap_vcast_vi32_from_vu32(v19);
  { long long ix = 126; for (int j = 0; j < 15; j++) { v20 = ap_mul_i64(v16, ap_ldpi_u16((char *)G, &ix, -2)); v27 = ap_add_i32(v8, j); } }
  v27 = ap_vreduce_min_vi8(v3);
  for (int i11 = 0; i11 < nlim; i11++) {
    v15 = ap_dot_acc_vi8(v15, v21, v5);
    v11 = ap_addi_i64(v14, 305419896);
    v14 = ap_and_i32(v2, v2);
    v17 = ap_dot_acc_vi4(v10, v5, v25);
    v24 = ap_mul_i32(v22, v5);
    v10 = ap_vsub_vu32(v0, v23);
    v12 = ap_cmov_ge_u32(v9, v17, v20);
    ;
  }
  v13 = ap_add_u4(v7, v6);
  v2 = ap_ld_be64((char *)G + (((v2 & 7) * 8) + 0));
  v2 = ap_vsub_rep_vi8(v9, v26);
  { long long ix = 124; for (int j = 0; j < 9; j++) { v13 = ap_add_i64(v22, ap_ldpi_i32((char *)G, &ix, -3)); v29 = ap_add_i32(v17, j); } }
  { long long ix = 0; for (int j = 0; j < 15; j++) { v26 = ap_add_i64(v25, ap_ldpi_u32((char *)G, &ix, 1)); v12 = ap_add_i32(v20, j); } }
  v12 = v1 ^ ap_set(7, 3805);
  v19 = ap_slice(v1, 5, 2);
  ap_st_u8((char *)G + ((v0 & 15) * 8 + 7), v12);
  v29 = ap_sub_u32(v8, v0);
  v27 = v18 ^ ap_set(4, 34470);
  v26 = ap_vmul_vi8(v14, v11);
  for (int i29 = 0; i29 < nlim; i29++) {
    v24 = ap_xor_i16(v25, v25);
    ap_st_u32((char *)G + ((v24 & 15) * 8 + 0), v2);
    v25 = ap_div_u32(v29, ((v19) & 7) | 1);
    v23 = ap_cmov_gt_i64(v28, v1, v8);
  }
  for (int i33 = 0; i33 < nlim; i33++) {
    v21 = ap_pack_64_32(v22, v10);
    v21 = ap_sub_u8(v29, v20);
    ap_st_i8((char *)G + ((v2 & 3) * 8 + 3), v28);
    v19 = ap_dot_acc_vi32(v29, v8, v7);
    v2 = ap_div_u16(v16, ((v26) & 7) | 1);
    ;
  }
  v18 = ap_vmul_rep_vu32(v17, v27);
  v17 = ap_slice(v0, 45, 33);
  v18 = ap_sub_u8(v19, v14);
  v21 = ap_vmul_rep_vi8(v24, v24);
  for (int i42 = 0; i42 < 8; i42++) {
    v10 = (ap_word)((unsigned long long)(v8) * (unsigned long long)(v6) + 100ULL);
    v1 = ap_cmov_lt_u32(v11, v24, v11);
    v4 = ap_cmov_ne_i64(v26, v5, v12);
    v5 = ap_addi_i64(v5, 100);
    v27 = ap_dot_vu32(v3, v3);
    v18 = ap_xnor_i64(v27, v21);
    v14 = ap_or_i16(v8, v25);
    v2 = ap_xnor_i4(v26, v22);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
