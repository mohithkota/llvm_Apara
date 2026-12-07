#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[40]; int nloop = 25, nlim = 35;
static const long long INIT[52] = {(long long)0x1840d0839208644cULL,(long long)0xf74507c840c94502ULL,(long long)0x7540aec1c3340b50ULL,(long long)0xa66db19896cda1cdULL,-32,(long long)0xee790e6723af392dULL,-142,(long long)0xd54f6672d564b86ULL,(long long)0xa2eee8520d1d75ceULL,(long long)0x9cd79204985e300aULL,(long long)0xe06a8352782db5c3ULL,(long long)0x158d78e5cfac81c3ULL,(long long)0x43eeb97905b1fedbULL,-229,74,-20,(long long)0x84fa4bfcd0dbbf9bULL,(long long)0x9e486d490d916490ULL,(long long)0xb1b76a21512d76f8ULL,(long long)0x88d6b4a2a1ea5f8bULL,80,(long long)0xec33aa2acaf89c8cULL,-211,(long long)0x2a532ba2d30c60c8ULL,(long long)0x51bb500fc45a2f35ULL,146,(long long)0xf4c6620412afabf5ULL,17,(long long)0x25cf1d9480336f38ULL,(long long)0xfae8280d894167f1ULL,-214,-12,(long long)0x4147f63b13d0bd2cULL,(long long)0x226d1bcbf05824cdULL,(long long)0xb7600b43f3484d1cULL,-25,73,(long long)0x19cabdf6aee14cd5ULL,(long long)0xcbdecdffa6de65f1ULL,(long long)0x38df3df1990507e8ULL,(long long)0x51ee8d7841971f1aULL,-212,-127,(long long)0x348f425b3c88de81ULL,146,(long long)0x4df005b9e5d02e38ULL,(long long)0x85c6e37f37146d7bULL,218,44,(long long)0x4d64f6b182390c82ULL,-153,(long long)0x762de37adcbfcf66ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_xnor_u16(v3, v2);
  v0 = ap_sub_u64(v2, v1);
  v3 = ap_sub_u16(v3, v2);
  v0 = ap_or_u64(v1, v1);
  v3 = ap_xnor_u32(v3, v1);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29], v30 = INIT[30], v31 = INIT[31], v32 = INIT[32], v33 = INIT[33], v34 = INIT[34], v35 = INIT[35];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < 12; i0++) {
    v7 = ap_and_i4(v13, v28);
    v14 = ap_vmul_vi8(v22, v16);
    v32 = ap_cmov_le_i16(v4, v9, v22);
    v27 = ap_cmov_eq_i16(v21, v24, v19);
    v4 = ap_nand_i32(v2, v8);
    v1 = ap_cmov_gt_i8(v13, v1, v12);
    ;
  }
  v27 = (ap_word)((unsigned long long)(v0) * (unsigned long long)(v22) + 0ULL);
  for (int i7 = 0; i7 < 16; i7++) {
    v32 = ap_vadd_vu16(v14, v33);
    v6 = (ap_word)((unsigned long long)(v34) * (unsigned long long)(v27) + 128ULL);
    v10 = ap_div_u64(v3, ((v10) & 7) | 1);
    v29 = ap_cmov_ne_i8(v13, v30, v35);
    v7 = ap_cmov_ge_u8(v30, v29, v31);
    v9 = ap_vreduce_add_vi16(v6);
  }
  for (int i13 = 0; i13 < nloop; i13++) {
    v32 = (ap_word)((unsigned long long)(v10) * (unsigned long long)(v9) + 305419896ULL);
    v3 = ap_dot_vu4(v28, v21);
    v27 = ap_vadd_rep_vi16(v29, v2);
    v20 = ap_and_i8(v17, v24);
    v19 = ap_cmov_eq_u16(v21, v6, v22);
    v30 = ap_vmul_rep_vu16(v4, v17);
  }
  v29 = ap_cmov_le_i32(v31, v1, v16);
  v26 = (ap_word)((unsigned long long)(v28) * (unsigned long long)(v18) + 128ULL);
  v32 = ap_cmov_eq_i8(v27, v32, v22);
  v26 = ap_cmov_lt_i8(v24, v3, v19);
  for (int i23 = 0; i23 < nlim; i23++) {
    v23 = ap_cmov_ge_i16(v35, v7, v17);
    v33 = ap_shl_u8(v2, (v20) & 7);
    v13 = ap_sub_u4(v31, v8);
    v21 = ap_vsub_vu16(v27, v4);
    v22 = ap_nand_u32(v13, v6);
    v23 = ap_and_u8(v25, v30);
    v29 = (ap_word)((unsigned long long)(v27) * (unsigned long long)(v31) + 305419896ULL);
    v18 = ap_and_u32(v6, v22);
  }
  for (int i31 = 0; i31 < nlim; i31++) {
    v31 = ap_vmul_rep_vu16(v11, v29);
    v4 = ap_cmov_ne_u4(v21, v15, v24);
    v15 = (ap_word)((unsigned long long)(v22) * (unsigned long long)(v12) + 127ULL);
    v21 = ap_cmov_le_i16(v1, v18, v15);
    v34 = ap_vadd_rep_vu8(v14, v24);
    v31 = ap_vsub_rep_vi32(v19, v2);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29; OUT[30] = v30; OUT[31] = v31; OUT[32] = v32; OUT[33] = v33; OUT[34] = v34; OUT[35] = v35;
  OUT[36] = q0[0] ^ q1[1]; OUT[37] = q2[0] ^ (q3[1] >> 3); return 0; }
