#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[40]; int nloop = 17, nlim = 3;
static const long long INIT[52] = {123,(long long)0x285c52a3e34e545bULL,(long long)0xbf5a33be2f3beb5bULL,(long long)0x32f7d1a18834c4c9ULL,(long long)0x66fd03911b011174ULL,(long long)0x46125e306cc817d5ULL,(long long)0x725882b6da320c3fULL,89,172,(long long)0xd4e6812d947f2d1bULL,(long long)0x5ac3be2b639149f8ULL,134,164,(long long)0x5608918de2677f7dULL,-69,217,(long long)0x25488cf14c873bfaULL,(long long)0x4a681658bdb1cd94ULL,(long long)0xbfe84cffdf741013ULL,(long long)0x4c5e97dce74abb94ULL,-149,(long long)0x8f3becc15f5ad7d9ULL,(long long)0xbeef13e6734a8e90ULL,209,(long long)0x25ba28d61fee677aULL,(long long)0xa1299349b8c3a256ULL,165,(long long)0xf95891ba3e6bd9afULL,(long long)0x77ca7eb3942aa519ULL,170,(long long)0x440c341a63ccdf3aULL,217,(long long)0x96bc529006f60af0ULL,(long long)0x743526a786decb88ULL,(long long)0x414e42cc6cba1c2cULL,(long long)0xd58581cb503f6171ULL,176,(long long)0xed58cac9ba2c674bULL,(long long)0x7a50ac349ab39168ULL,(long long)0xb6c193d61825fd9bULL,(long long)0x801f89502b63ca8ULL,(long long)0x654d8ecb646b62b3ULL,(long long)0x4eaef613193e25aaULL,(long long)0x695bee92da0253bdULL,-206,(long long)0xcce34d173962f6ebULL,(long long)0x7d493360041a68ecULL,(long long)0x2a17957b3294821aULL,(long long)0x25598535610ee78dULL,(long long)0x43d95927af7df10aULL,200,(long long)0xc6a4bc3f9ec3dbc9ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_sub_i8(v0, v0);
  v3 = ap_or_i32(v2, v3);
  v3 = ap_mul_u4(v1, v1);
  v1 = ap_or_u32(v2, v0);
  v0 = ap_add_u64(v3, v1);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29], v30 = INIT[30], v31 = INIT[31], v32 = INIT[32], v33 = INIT[33], v34 = INIT[34], v35 = INIT[35];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < 33; i0++) {
    v34 = ap_vadd_rep_vi32(v34, v29);
    v25 = ap_nor_i32(v20, v32);
    v10 = ap_div_i32(v28, ((v10) & 7) | 1);
    v10 = ap_shl_u32(v33, (v13) & 7);
    v21 = (ap_word)((unsigned long long)(v11) * (unsigned long long)(v10) + 32767ULL);
    v20 = ap_cmov_ge_i16(v11, v11, v4);
    v23 = ap_cmov_ne_i32(v29, v15, v18);
    v10 = (ap_word)((unsigned long long)(v15) * (unsigned long long)(v19) + 305419896ULL);
    v28 = ap_vreduce_max_vi4(v22);
    v13 = (ap_word)((unsigned long long)(v7) * (unsigned long long)(v1) + 0ULL);
    ;
  }
  v12 = ap_nand_i16(v33, v32);
  for (int i11 = 0; i11 < nloop; i11++) {
    v15 = ap_vmul_vi16(v11, v20);
    v12 = ap_mul_u64(v5, v10);
    v14 = (ap_word)((unsigned long long)(v23) * (unsigned long long)(v20) + 5ULL);
    v32 = ap_shr_i16(v25, (v6) & 7);
    v26 = ap_vmul_vi32(v10, v31);
    v31 = (ap_word)((unsigned long long)(v10) * (unsigned long long)(v22) + 128ULL);
    v14 = (ap_word)((unsigned long long)(v14) * (unsigned long long)(v25) + 255ULL);
    v6 = ap_or_i64(v5, v33);
    v20 = ap_addi_u32(v33, 32767);
    v9 = (ap_word)((unsigned long long)(v21) * (unsigned long long)(v1) + 305419896ULL);
    ;
  }
  v19 = ap_nand_u64(v21, v35);
  v18 = ap_ld_i8((char *)G + ((v21 & 7) * 8 + 4));
  v34 = ap_vmul_vi16(v31, v24);
  v31 = ap_nand_u4(v8, v26);
  v13 = ap_nor_u4(v28, v10);
  for (int i26 = 0; i26 < nloop; i26++) {
    v35 = ap_add_i32(v15, v21);
    v28 = ap_cmov_le_u32(v8, v29, v18);
    v10 = ap_vsub_rep_vu16(v15, v23);
    v7 = (ap_word)((unsigned long long)(v31) * (unsigned long long)(v15) + 1ULL);
    v2 = ap_cmov_ne_i16(v16, v35, v10);
    v5 = ap_cmov_ne_i4(v6, v13, v1);
    v10 = (ap_word)((unsigned long long)(v24) * (unsigned long long)(v3) + 1ULL);
    v28 = ap_shl_u4(v18, (v17) & 7);
    v34 = ap_xnor_u64(v21, v15);
  }
  v12 = (ap_word)((unsigned long long)(v18) * (unsigned long long)(v12) + 305419896ULL);
  for (int i36 = 0; i36 < nlim; i36++) {
    v5 = ap_add_u8(v19, v0);
    v13 = ap_vadd_rep_vu8(v33, v11);
    v2 = ap_or_i16(v26, v33);
    ap_st_i32((char *)G + ((v28 & 15) * 8 + 0), v20);
    v17 = ap_vmul_vi32(v15, v3);
    v35 = ap_vsub_rep_vi32(v3, v33);
    ;
  }
  { long long ix = 0; for (int j = 0; j < 20; j++) { v7 = ap_xor_i64(v21, ap_ldpi_u32((char *)G, &ix, 1)); v21 = ap_xor_i64(v26, j); } }
  v25 = (ap_word)((unsigned long long)(v8) * (unsigned long long)(v7) + 255ULL);
  { long long ix = 0; for (int j = 0; j < 15; j++) { v23 = ap_sub_i64(v35, ap_ldpi_i64((char *)G, &ix, 1)); v11 = ap_xor_i64(v11, j); } }
  v32 = ap_sub_i16(v22, v7);
  { long long ix = 124; for (int j = 0; j < 10; j++) { v20 = ap_add_i64(v9, ap_ldpi_u32((char *)G, &ix, -3)); v12 = ap_add_i32(v6, j); } }
  { long long ix = 124; for (int j = 0; j < 3; j++) { v17 = ap_xor_i64(v27, ap_ldpi_i32((char *)G, &ix, -2)); v9 = ap_xor_i64(v13, j); } }
  for (int i48 = 0; i48 < 33; i48++) {
    v4 = ap_vreduce_min_vu8(v14);
    v9 = ap_vreduce_min_vi16(v7);
    v18 = ap_xnor_u8(v25, v28);
    v2 = ap_vreduce_add_vu8(v23);
    v11 = ap_div_u64(v20, ((v11) & 7) | 1);
    v14 = (ap_word)((unsigned long long)(v23) * (unsigned long long)(v5) + 305419896ULL);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29; OUT[30] = v30; OUT[31] = v31; OUT[32] = v32; OUT[33] = v33; OUT[34] = v34; OUT[35] = v35;
  OUT[36] = q0[0] ^ q1[1]; OUT[37] = q2[0] ^ (q3[1] >> 3); return 0; }
