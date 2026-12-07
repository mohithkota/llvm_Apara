#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[34]; int nloop = 35, nlim = 25;
static const long long INIT[46] = {(long long)0x68b9569774a19c09ULL,(long long)0xaea0402fa152904aULL,-125,(long long)0x9f694c1e79d7d959ULL,-128,-34,(long long)0x26826959d2ee5ae8ULL,188,(long long)0x4af78700a10611ecULL,(long long)0x5ff3a579ade9030dULL,(long long)0x1e12f4be95faaf16ULL,-278,(long long)0xe0adb99c4838c504ULL,75,(long long)0xa6e83cdb4c8bd47bULL,-90,133,-87,-63,(long long)0x3418584339c43911ULL,(long long)0x222446bf3bbabc98ULL,293,(long long)0xbb30295e53acf3d9ULL,175,(long long)0x2d9580f6191953bcULL,(long long)0x8783c9f16796047bULL,76,-157,-172,140,(long long)0xee86be309660b186ULL,(long long)0x1e1d9faeb5a70b5aULL,(long long)0xf081b0edb44f91ccULL,(long long)0x6c5dde078966e166ULL,(long long)0x64991f79ef2d4296ULL,(long long)0x5b6e30c02df1b303ULL,-138,216,(long long)0x7ab375a07bd05c9ULL,(long long)0x48e16e5563b77487ULL,(long long)0xb7c5f8f5a90a0796ULL,15,(long long)0xe6ceedab42e8cd6bULL,-171,255,(long long)0xe5a6945127f3df5ULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < nlim; i0++) {
    v11 = (ap_word)((unsigned long long)(v3) * (unsigned long long)(v18) + 1ULL);
    v0 = (ap_word)((unsigned long long)(v7) * (unsigned long long)(v25) + 1ULL);
    v1 = ap_abs_vi16(v16);
    v14 = ap_vreduce_max_vi8(v25);
    v3 = ap_cmov_eq_i32(v26, v9, v2);
    v27 = (ap_word)((unsigned long long)(v8) * (unsigned long long)(v7) + 127ULL);
    v20 = (ap_word)((unsigned long long)(v25) * (unsigned long long)(v22) + 32767ULL);
    v10 = (ap_word)((unsigned long long)(v15) * (unsigned long long)(v5) + 305419896ULL);
    ;
  }
  v10 = ap_cmov_lt_i64(v12, v24, v25);
  v8 = (ap_word)((unsigned long long)(v3) * (unsigned long long)(v26) + 65535ULL);
  for (int i10 = 0; i10 < 33; i10++) {
    v29 = ap_xnor_u8(v22, v22);
    v22 = ap_cmov_gt_i8(v14, v23, v4);
    v21 = ap_cmov_le_i64(v16, v6, v13);
    v4 = (ap_word)((unsigned long long)(v28) * (unsigned long long)(v19) + 32767ULL);
    v22 = ap_xor_i64(v16, v2);
    v20 = (ap_word)((unsigned long long)(v25) * (unsigned long long)(v4) + 0ULL);
    v22 = ap_vsub_rep_vi16(v11, v13);
    v1 = ap_vreduce_mul_vi32(v1);
    ;
  }
  { long long ix = 0; for (int j = 0; j < 8; j++) { v8 = ap_xor_i64(v2, ap_ldpi_i32((char *)G, &ix, 3)); v17 = ap_xor_i64(v22, j); } }
  { long long ix = 0; for (int j = 0; j < 4; j++) { v16 = ap_xor_i64(v27, ap_ldpi_i8((char *)G, &ix, 1)); v23 = ap_add_i32(v18, j); } }
  v0 = ap_cmov_eq_i4(v29, v13, v28);
  for (int i21 = 0; i21 < nlim; i21++) {
    v26 = ap_cmov_eq_i4(v17, v28, v18);
    v7 = ap_cmov_eq_i32(v0, v0, v29);
    v0 = ap_vmul_vi16(v19, v15);
    v12 = (ap_word)((unsigned long long)(v16) * (unsigned long long)(v3) + 127ULL);
    v14 = ap_abs_vi8(v18);
    v0 = (ap_word)((unsigned long long)(v6) * (unsigned long long)(v21) + 127ULL);
  }
  v19 = ap_nor_i4(v25, v15);
  v9 = ap_or_u4(v19, v23);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
