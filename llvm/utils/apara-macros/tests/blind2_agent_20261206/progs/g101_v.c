#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[34]; int nloop = 31, nlim = 29;
static volatile const long long INIT[46] = {(long long)0x36eafa2880e6b5d0ULL,-5,(long long)0x365e52e7c87383f4ULL,(long long)0x1202d125701f9706ULL,(long long)0x16bfc355293ba8b9ULL,(long long)0x5dd3ecf5898e53e0ULL,(long long)0x537696b2c9498373ULL,(long long)0x67659e61ca8bc116ULL,(long long)0x6e1e9334101a254aULL,(long long)0x1c5d552b363519c6ULL,36,-27,(long long)0x3aa7719261186299ULL,(long long)0xbe95856a6790e118ULL,-294,-79,(long long)0xcbacc91458739e18ULL,(long long)0x5c0f9006b4605d86ULL,(long long)0xd1c2ea40907d3433ULL,(long long)0x6e89aa0108da627eULL,(long long)0xc37bc21310d44619ULL,(long long)0xfdab1b40af537d66ULL,71,282,(long long)0xd806e23d7f9a8800ULL,18,-115,-294,-233,(long long)0x88c0a391588414e6ULL,152,-179,171,-157,-95,260,(long long)0xf7fd7331e3bb0157ULL,(long long)0x26657740f5060b68ULL,45,(long long)0x8c6ce8090f408912ULL,(long long)0x59b2268cffa19cc0ULL,(long long)0x4756f35c3148ad5bULL,35,(long long)0x276f73a2eff03cf7ULL,(long long)0x6ccb8f6934560e22ULL,(long long)0xccddcc64fb24df2cULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  { long long ix = 0; for (int j = 0; j < 3; j++) { v27 = ap_mul_i64(v20, ap_ldpi_i16((char *)G, &ix, 1)); v18 = ap_add_i32(v25, j); } }
  v17 = ap_ld_u64((char *)G + ((v21 & 3) * 8 + 0));
  v9 = ap_shl_i16(v11, (v21) & 7);
  v23 = ap_vadd_vu32(v7, v16);
  { long long ix = 127; for (int j = 0; j < 13; j++) { v0 = ap_mul_i64(v27, ap_ldpi_i8((char *)G, &ix, -1)); v21 = ap_add_i32(v21, j); } }
  v17 = ap_ld_i64((char *)G + ((v4 & 7) * 8 + 0));
  v23 = ap_div_i64(v8, ((v7) & 7) | 1);
  v7 = ap_or_i4(v1, v18);
  v14 = ap_vcast_vu16_from_vi16(v21);
  for (int i9 = 0; i9 < nloop; i9++) {
    ap_st_i8((char *)G + ((v0 & 7) * 8 + 7), v21);
    v4 = ap_div_u64(v15, ((v23) & 7) | 1);
    v19 = ap_ld_i8((char *)G + ((v22 & 7) * 8 + 0));
    v25 = ap_slice(v14, 11, 9);
    v15 = ap_shl_i16(v22, (v13) & 7);
    v11 = ap_add_i32(v6, v20);
    v20 = ap_ld_i16((char *)G + ((v23 & 3) * 8 + 0));
    v4 = ap_and_u16(v1, v6);
    ap_st_i64((char *)G + ((v3 & 15) * 8 + 0), v10);
    v16 = ap_ld_be32((char *)G + (((v18 & 7) * 8) + 0));
  }
  v19 = ap_add_u16(v18, v22);
  v12 = ap_cmov_lt_i8(v24, v4, v22);
  { long long ix = 126; for (int j = 0; j < 6; j++) { v7 = ap_xor_i64(v23, ap_ldpi_u16((char *)G, &ix, -1)); v26 = ap_xor_i64(v20, j); } }
  v7 = ap_xor_i4(v9, v12);
  v5 = ap_abs_vi32(v15);
  q2 = ap_ld_u128((char *)G + (v24 & 3) * 16);
  for (int i25 = 0; i25 < nloop; i25++) {
    v24 = ap_shr_i4(v28, (v12) & 7);
    v19 = ap_xor_u16(v29, v8);
    v5 = ap_ld_i8((char *)G + ((v21 & 7) * 8 + 1));
    v11 = v15 ^ ap_set(0, 50370);
    v0 = ap_add_i32(v12, v4);
    ;
  }
  v22 = ap_mul_u8(v21, v25);
  v6 = ap_vmul_rep_vi32(v21, v19);
  for (int i32 = 0; i32 < 12; i32++) {
    v16 = ap_abs_vi32(v1);
    v24 = ap_sub_i4(v22, v15);
    v19 = ap_div_u4(v9, ((v4) & 7) | 1);
    v24 = ap_vsub_vu8(v4, v24);
    v24 = ap_abs_vi8(v15);
    v28 = ap_xnor_i4(v21, v14);
    v26 = ap_div_u4(v12, ((v5) & 7) | 1);
    v17 = (ap_word)((unsigned long long)(v25) * (unsigned long long)(v7) + 305419896ULL);
    v22 = (ap_word)((unsigned long long)(v17) * (unsigned long long)(v16) + 305419896ULL);
  }
  v29 = (ap_word)((unsigned long long)(v22) * (unsigned long long)(v1) + 100ULL);
  v8 = ap_cmov_gt_i4(v26, v22, v5);
  v18 = ap_cmov_le_i64(v18, v28, v21);
  v1 = ap_dot_vi8(v17, v6);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
