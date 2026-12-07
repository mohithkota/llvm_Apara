#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[34]; int nloop = 21, nlim = 24;
static const long long INIT[46] = {(long long)0x545203e4b1377bcULL,(long long)0x6ee85628b8ccf4a0ULL,(long long)0x8d88464b5ee2a069ULL,(long long)0x832d820ced9e822ULL,(long long)0xb0e8fa3b1bba3250ULL,(long long)0x82dce15637776707ULL,-253,-43,(long long)0xa84ac4dc47aac180ULL,158,(long long)0xeaf416cc38ff0149ULL,-260,(long long)0xbaf8fb6c6beed42dULL,(long long)0xa19c03f3fa715a11ULL,(long long)0xe8968a64addd5d42ULL,189,(long long)0xbb487b206b4726eaULL,(long long)0x41bfafc30ee44a1eULL,(long long)0x89aed0ca2b59f1c0ULL,(long long)0xb0e020ade6502f7bULL,86,(long long)0xe8fc2ccabac2e1fdULL,(long long)0x58a7acef97305c3dULL,(long long)0x3687117db00f52adULL,(long long)0x98048489eed644d5ULL,(long long)0xe9218eaeacdbf8a0ULL,(long long)0xde783659b6ef6f9eULL,(long long)0x94e6e6450e8d07e0ULL,-252,(long long)0xb9c11a0398f0eb0eULL,(long long)0x1864c6aca30df743ULL,294,(long long)0x80c9d37c23296b42ULL,(long long)0x3d746db134dfd9e2ULL,(long long)0xad9303cc3b1584a7ULL,(long long)0xd83df9264b1efbdULL,(long long)0x6f9b0c78daef4ea0ULL,221,-297,(long long)0xbfc979b4952f1eecULL,(long long)0x194d17910f5e3c0dULL,(long long)0x7780fd9127ed7be1ULL,(long long)0x47f0c1d3ecc27e28ULL,(long long)0xa5374a5c1859d2beULL,(long long)0xbe4726623393e91ULL,(long long)0xc16a8509e49403bfULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v27 = ap_addi_u4(v4, -32768);
  { long long ix = 120; for (int j = 0; j < 15; j++) { v7 = ap_add_i64(v0, ap_ldpi_i64((char *)G, &ix, -1)); v23 = ap_add_i32(v25, j); } }
  v22 = (ap_word)((unsigned long long)(v28) * (unsigned long long)(v17) + 255ULL);
  v15 = ap_and_u16(v18, v7);
  { long long ix = 0; for (int j = 0; j < 15; j++) { v11 = ap_add_i64(v28, ap_ldpi_i32((char *)G, &ix, 2)); v8 = ap_xor_i64(v24, j); } }
  v27 = ap_and_u32(v26, v27);
  v22 = ap_xor_u4(v22, v7);
  { long long ix = 0; for (int j = 0; j < 5; j++) { v13 = ap_mul_i64(v17, ap_ldpi_u32((char *)G, &ix, 2)); v14 = ap_xor_i64(v2, j); } }
  for (int i8 = 0; i8 < nlim; i8++) {
    v15 = ap_nand_i8(v6, v10);
    v0 = ap_vsub_rep_vi32(v1, v2);
    v19 = (ap_word)((unsigned long long)(v6) * (unsigned long long)(v2) + 32768ULL);
    v12 = (ap_word)((unsigned long long)(v18) * (unsigned long long)(v20) + 1ULL);
    v6 = ap_slice(v14, 28, 18);
    v20 = ap_vreduce_min_vu8(v20);
    v22 = ap_cmov_eq_u8(v8, v24, v2);
    v5 = ap_cmov_gt_u32(v4, v20, v8);
    ;
  }
  for (int i16 = 0; i16 < nloop; i16++) {
    v18 = (ap_word)((unsigned long long)(v27) * (unsigned long long)(v27) + 305419896ULL);
    v10 = ap_addi_u8(v5, 5);
    v13 = ap_cmov_ne_u16(v2, v13, v24);
    v15 = ap_vreduce_min_vu32(v12);
    q3[0] = v20; v26 = ap_xor_i64(q2[1], v20);
    v20 = ap_vadd_vu8(v1, v25);
    v18 = ap_cmov_eq_u4(v12, v11, v9);
    v18 = (ap_word)((unsigned long long)(v28) * (unsigned long long)(v11) + 32767ULL);
    v29 = ap_cmov_ne_i8(v7, v17, v20);
    v24 = ap_cmov_eq_i16(v5, v28, v9);
    ;
  }
  v1 = ap_shr_i4(v18, (v19) & 7);
  for (int i27 = 0; i27 < 8; i27++) {
    v10 = ap_abs_vu4(v22);
    v4 = ap_vreduce_max_vi16(v8);
    v10 = (ap_word)((unsigned long long)(v16) * (unsigned long long)(v1) + 1ULL);
    v19 = ap_nand_i8(v26, v19);
  }
  v29 = ap_vadd_rep_vu32(v1, v0);
  v12 = ap_xnor_u8(v14, v3);
  v4 = ap_vmul_rep_vi16(v0, v11);
  v8 = ap_vmul_rep_vu32(v9, v11);
  { long long ix = 0; for (int j = 0; j < 20; j++) { v8 = ap_xor_i64(v26, ap_ldpi_u8((char *)G, &ix, 3)); v21 = ap_xor_i64(v17, j); } }
  v27 = ap_vmul_vi32(v28, v20);
  v7 = ap_cmov_eq_u16(v2, v8, v14);
  v16 = ap_cmov_ne_u32(v23, v11, v24);
  v6 = ap_and_u8(v16, v6);
  { long long ix = 0; for (int j = 0; j < 20; j++) { v14 = ap_add_i64(v19, ap_ldpi_u16((char *)G, &ix, 3)); v6 = ap_xor_i64(v15, j); } }
  v1 = ap_vreduce_max_vi16(v28);
  for (int i42 = 0; i42 < nlim; i42++) {
    v5 = ap_nor_u64(v0, v27);
    v13 = ap_vreduce_max_vu8(v28);
    v2 = ap_xnor_i8(v22, v14);
    v16 = ap_or_u64(v17, v28);
    v28 = ap_cmov_eq_u16(v3, v28, v11);
    v6 = ap_vreduce_min_vi4(v13);
    v4 = ap_cmov_ne_i16(v21, v23, v8);
    v29 = ap_cmov_ne_i4(v23, v23, v21);
  }
  { long long ix = 126; for (int j = 0; j < 20; j++) { v7 = ap_mul_i64(v5, ap_ldpi_u16((char *)G, &ix, -3)); v17 = ap_xor_i64(v11, j); } }
  for (int i51 = 0; i51 < 33; i51++) {
    v24 = ap_abs_vi8(v17);
    v22 = (ap_word)((unsigned long long)(v7) * (unsigned long long)(v1) + 32767ULL);
    v5 = (ap_word)((unsigned long long)(v7) * (unsigned long long)(v13) + 305419896ULL);
    v18 = ap_vmul_vi8(v19, v7);
  }
  v21 = ap_cmov_gt_u8(v19, v24, v2);
  v9 = ap_cmov_le_u16(v11, v20, v14);
  { long long ix = 0; for (int j = 0; j < 18; j++) { v14 = ap_sub_i64(v15, ap_ldpi_u16((char *)G, &ix, 3)); v2 = ap_xor_i64(v26, j); } }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
