#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[34]; int nloop = 9, nlim = 20;
static const long long INIT[46] = {-232,9,174,-146,(long long)0x8788e1645f5435f4ULL,99,-54,-106,-3,(long long)0xc3d1552245e84254ULL,(long long)0x39dcfb2b743416cULL,126,(long long)0x636196e455621adbULL,(long long)0xb3e193efeef60bbaULL,256,(long long)0x7a120d67a769d12cULL,202,(long long)0xa2aeff49148dcc2bULL,(long long)0xddad3357bdaf9999ULL,(long long)0xe7cb8c170c7c1f2cULL,(long long)0x361b21e465cbf5deULL,(long long)0x9f70dca6bd9de2a6ULL,(long long)0x1cfe511e6e88b13bULL,(long long)0x6278485576c3be51ULL,-55,-251,(long long)0x48f5e4efb35cb0e3ULL,(long long)0xe50936120b17b8aaULL,(long long)0x46950d7d90bf61e7ULL,(long long)0x23a2e98f0174dfa0ULL,(long long)0xaf056e7aeb3fa2c4ULL,(long long)0xc3ed73a0d8c25bf5ULL,(long long)0xa1951f8f1522316fULL,(long long)0xcc8609ce2075b403ULL,-200,-78,(long long)0xe973db6380e14fd3ULL,(long long)0x69ae56d22a3a99cULL,(long long)0xddbb93a2cf5d7ca5ULL,(long long)0x9951690dcd1e6352ULL,286,(long long)0xa600c77f700b2b80ULL,-60,-92,49,(long long)0xf3be52d896a871efULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_and_i32(v0, v2);
  v2 = ap_xor_i32(v0, v1);
  v0 = ap_add_u16(v3, v0);
  v3 = ap_nand_i16(v2, v1);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v12 = ap_shl_u8(v13, (v24) & 7);
  v26 = ap_addi_i4(v15, 100);
  v18 = ap_nor_u64(v7, v17);
  v22 = ap_cmov_eq_i32(v17, v19, v12);
  for (int i4 = 0; i4 < 8; i4++) {
    v17 = ap_shl_u32(v6, (v22) & 7);
    v4 = ap_div_u32(v10, ((v26) & 7) | 1);
    v22 = ap_cmov_ne_i4(v3, v27, v0);
    ap_st_u16((char *)G + ((v12 & 15) * 8 + 0), v6);
    v26 = ap_vreduce_min_vu4(v22);
    v7 = ap_shr_u8(v17, (v2) & 7);
    v2 = (ap_word)((unsigned long long)(v18) * (unsigned long long)(v8) + 100ULL);
    v1 = ap_add_i4(v13, v2);
    v13 = ap_nand_i8(v16, v5);
    v13 = ap_vreduce_min_vu8(v10);
    ;
  }
  v18 = ap_ld_be64((char *)G + (((v13 & 7) * 8) + 0));
  for (int i15 = 0; i15 < nloop; i15++) {
    v9 = ap_cmov_lt_i8(v8, v27, v14);
    v24 = ap_div_i64(v20, ((v21) & 7) | 1);
    v21 = ap_div_i16(v29, ((v11) & 7) | 1);
    v18 = ap_nand_u64(v23, v27);
    v7 = ap_cmov_gt_u16(v12, v3, v27);
    v11 = ap_div_i4(v27, ((v15) & 7) | 1);
    v20 = ap_cmov_ne_i4(v11, v3, v2);
    v1 = ap_vmul_rep_vu16(v4, v23);
    ;
  }
  v24 = ap_abs_vu32(v0);
  v12 = ap_addi_u8(v6, -32768);
  { long long ix = 126; for (int j = 0; j < 22; j++) { v3 = ap_xor_i64(v15, ap_ldpi_i16((char *)G, &ix, -1)); v9 = ap_add_i32(v29, j); } }
  v13 = ap_abs_vi4(v11);
  { long long ix = 0; for (int j = 0; j < 7; j++) { v14 = ap_add_i64(v17, ap_ldpi_i32((char *)G, &ix, 3)); v23 = ap_add_i32(v3, j); } }
  v25 = ap_xnor_i8(v9, v4);
  v12 = ap_cmov_ge_i4(v5, v26, v13);
  v4 = ap_cmov_lt_u8(v27, v7, v29);
  for (int i31 = 0; i31 < nloop; i31++) {
    v14 = ap_shl_u8(v16, (v21) & 7);
    v14 = ap_vadd_vu16(v19, v0);
    v14 = ap_abs_vi16(v6);
    v27 = ap_addi_u4(v29, -32768);
    v22 = ap_cmov_ge_i4(v8, v27, v0);
    ;
  }
  v17 = (ap_word)((unsigned long long)(v13) * (unsigned long long)(v17) + 100ULL);
  v15 = (ap_word)((unsigned long long)(v18) * (unsigned long long)(v15) + 1ULL);
  for (int i38 = 0; i38 < 33; i38++) {
    v29 = ap_pack_64_32(v21, v6);
    v4 = ap_dot_vu16(v19, v28);
    v26 = ap_vadd_vu16(v25, v8);
    v26 = ap_or_u8(v14, v26);
    v14 = ap_mul_i4(v2, v6);
    v22 = v5 ^ ap_set(6, 16419);
    v25 = (ap_word)((unsigned long long)(v10) * (unsigned long long)(v24) + 255ULL);
    v29 = (ap_word)((unsigned long long)(v3) * (unsigned long long)(v11) + 100ULL);
    ;
  }
  for (int i46 = 0; i46 < nloop; i46++) {
    v11 = (ap_word)((unsigned long long)(v14) * (unsigned long long)(v0) + 1ULL);
    v26 = ap_vsub_rep_vi32(v13, v3);
    v19 = ap_cmov_ge_i4(v2, v16, v14);
    v22 = (ap_word)((unsigned long long)(v17) * (unsigned long long)(v23) + 1ULL);
    v9 = ap_cmov_gt_u8(v25, v13, v29);
    v8 = (ap_word)((unsigned long long)(v20) * (unsigned long long)(v0) + 0ULL);
    v3 = ap_abs_vu4(v1);
    v2 = ap_ld_u64((char *)G + ((v24 & 3) * 8 + 0));
    v8 = (ap_word)((unsigned long long)(v11) * (unsigned long long)(v7) + 5ULL);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
