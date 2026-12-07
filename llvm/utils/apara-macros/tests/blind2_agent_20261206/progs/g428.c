#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[34]; int nloop = 37, nlim = 6;
static const long long INIT[46] = {-44,256,(long long)0xc595ff697847d60cULL,(long long)0x607d0d56eba649b1ULL,-291,(long long)0xcc2c7f479047680cULL,-33,-15,-234,(long long)0xedbff56798e1048fULL,-90,87,233,217,-205,237,(long long)0xcebfc36fafb72308ULL,(long long)0xbafc519e174be310ULL,-213,-191,240,(long long)0xb51c0255f3221ec4ULL,-127,(long long)0x34a61e949db3148dULL,(long long)0x22f3ba04c9f7aeebULL,(long long)0x3c2577a7d8398760ULL,-273,(long long)0x22ac9cb4b74800f6ULL,-106,69,-112,(long long)0xb60ef63162545cbdULL,228,(long long)0xb728d9a39365ccccULL,-85,(long long)0xc2a88591caec15d7ULL,(long long)0x2cdd560232cff841ULL,40,-118,(long long)0xde963405ee1b4e23ULL,92,24,(long long)0xda53bbdfab5718bdULL,(long long)0x184d8b45b3e1f2c4ULL,-82,(long long)0xf48adc149e65d6dbULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v3 = ap_div_u4(v22, ((v2) & 7) | 1);
  v19 = (ap_word)((unsigned long long)(v23) * (unsigned long long)(v25) + 1ULL);
  v2 = ap_vreduce_mul_vi32(v4);
  for (int i3 = 0; i3 < nlim; i3++) {
    q0 = ap_ld_u128((char *)G + (v16 & 3) * 16);
    v5 = ap_nand_u64(v11, v26);
    v26 = ap_vsub_rep_vu16(v9, v6);
    v27 = ap_vreduce_add_vi32(v8);
    v0 = (ap_word)((unsigned long long)(v29) * (unsigned long long)(v29) + 65535ULL);
    v10 = (ap_word)((unsigned long long)(v16) * (unsigned long long)(v17) + 1ULL);
    v15 = ap_vmul_vu32(v11, v12);
  }
  { long long ix = 127; for (int j = 0; j < 22; j++) { v25 = ap_sub_i64(v19, ap_ldpi_u8((char *)G, &ix, -3)); v29 = ap_add_i32(v12, j); } }
  for (int i11 = 0; i11 < 8; i11++) {
    v8 = ap_ld_u8((char *)G + ((v24 & 15) * 8 + 0));
    v15 = ap_vadd_rep_vi8(v22, v21);
    v20 = ap_cmov_eq_u32(v7, v6, v25);
    v15 = ap_addi_i16(v15, 5);
    v18 = ap_vmul_rep_vu32(v0, v12);
    v10 = ap_sub_u64(v9, v23);
    v6 = ap_vreduce_max_vu4(v26);
    v20 = ap_cmov_lt_i64(v5, v3, v24);
    v15 = ap_cmov_le_u4(v14, v7, v17);
    ;
  }
  v21 = (ap_word)((unsigned long long)(v2) * (unsigned long long)(v6) + 65535ULL);
  v9 = (ap_word)((unsigned long long)(v28) * (unsigned long long)(v12) + 5ULL);
  v29 = ap_xor_u64(v21, v10);
  v23 = (ap_word)((unsigned long long)(v1) * (unsigned long long)(v29) + 305419896ULL);
  v8 = ap_shr_i16(v7, (v28) & 7);
  for (int i25 = 0; i25 < 12; i25++) {
    v16 = ap_cmov_ne_u4(v20, v26, v22);
    v0 = ap_shl_u8(v0, (v27) & 7);
    v13 = ap_addi_i32(v12, 255);
    v23 = ap_or_i16(v5, v27);
    v21 = (ap_word)((unsigned long long)(v29) * (unsigned long long)(v21) + 1ULL);
  }
  for (int i30 = 0; i30 < nloop; i30++) {
    v0 = ap_ld_be32((char *)G + (((v29 & 7) * 8) + 0));
    v11 = (ap_word)((unsigned long long)(v28) * (unsigned long long)(v29) + 1ULL);
    v7 = ap_nor_i8(v9, v18);
    v24 = ap_cmov_eq_i64(v29, v9, v20);
    v14 = ap_vmul_vi32(v20, v11);
    v22 = ap_vreduce_max_vu8(v14);
    v23 = ap_cmov_lt_i16(v12, v22, v2);
    v25 = (ap_word)((unsigned long long)(v9) * (unsigned long long)(v12) + 5ULL);
    ;
  }
  v1 = ap_vadd_vu16(v23, v22);
  v17 = (ap_word)((unsigned long long)(v13) * (unsigned long long)(v19) + 128ULL);
  v11 = ap_vadd_vi32(v23, v10);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
