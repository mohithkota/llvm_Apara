#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[28]; int nloop = 22, nlim = 8;
static const long long INIT[40] = {(long long)0x5508b186dcae8fc2ULL,(long long)0x286f6e5490a97a07ULL,(long long)0x128bd1a169be4ba7ULL,(long long)0xaca073cf75f1f32aULL,237,-146,-67,(long long)0x346df6483cb271cfULL,(long long)0x7320a3ae4df6a97fULL,(long long)0xf55037f252cbe653ULL,-26,(long long)0xd0a0c11285918628ULL,-265,-170,(long long)0x72a174a772b9952fULL,(long long)0xf84df473e6faac85ULL,(long long)0x71dbff5a7069e095ULL,-113,-6,163,-149,157,(long long)0xc494021fff974c1dULL,104,71,-274,-2,(long long)0xda6f9f2f10d8e837ULL,250,163,-262,(long long)0xdc365fe8b0663309ULL,278,(long long)0x5e354e7b5de5f6c1ULL,(long long)0xff5aef016d169d58ULL,-174,(long long)0x42be6e9887a2fc39ULL,(long long)0x48658f3acd42c633ULL,-117,(long long)0xc2b9d787329b7c81ULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v15 = ap_vsub_vu16(v11, v0);
  v9 = ap_nand_u16(v6, v20);
  q1 = ap_ld_u128((char *)G + (v9 & 3) * 16);
  v12 = ap_shr_u64(v0, (v23) & 7);
  ap_st_u8((char *)G + ((v4 & 3) * 8 + 7), v0);
  v9 = ap_dot_vi4(v3, v23);
  v23 = ap_shr_i16(v17, (v11) & 7);
  v1 = ap_shl_u32(v21, (v11) & 7);
  for (int i8 = 0; i8 < nloop; i8++) {
    v11 = ap_vcast_vu16_from_vi16(v15);
    v5 = ap_cmov_ne_u8(v20, v11, v16);
    v2 = ap_nand_i32(v11, v16);
    v3 = ap_dot_vu8(v1, v12);
    v11 = ap_xnor_u32(v19, v12);
    v3 = ap_xnor_i8(v7, v19);
    ;
  }
  v0 = ap_xor_i64(v9, v12);
  for (int i15 = 0; i15 < nloop; i15++) {
    v21 = ap_ld_be32(H + ((v23 & 7) * 4));
    v18 = ap_shl_i4(v17, (v17) & 7);
    v17 = ap_addi_i4(v9, 32767);
    v6 = ap_shr_u16(v20, (v11) & 7);
    v16 = ap_div_i4(v14, ((v16) & 7) | 1);
    v14 = ap_pack_64_32(v11, v4);
    v3 = ap_vadd_vu16(v9, v18);
    v21 = ap_ld_u8(H + ((v18 & 7) * 4 / 1) * 1);
  }
  v18 = ap_vsub_rep_vi16(v19, v7);
  for (int i24 = 0; i24 < 8; i24++) {
    v12 = ap_pack_64_32(v2, v10);
    v15 = ap_sub_i8(v13, v18);
    v14 = ap_dot_acc_vu4(v7, v16, v18);
    v9 = ap_shl_u32(v17, (v7) & 7);
  }
  v22 = ap_vreduce_max_vu16(v10);
  { long long ix = 0; for (int j = 0; j < 15; j++) { v4 = ap_sub_i64(v17, ap_ldpi_u8((char *)G, &ix, 1)); v6 = ap_xor_i64(v3, j); } }
  v17 = ap_vsub_rep_vi8(v23, v16);
  v3 = (ap_word)((unsigned long long)(v8) * (unsigned long long)(v22) + 65535ULL);
  v12 = v11 ^ ap_set(6, 63100);
  for (int i33 = 0; i33 < nlim; i33++) {
    v0 = ap_div_u32(v22, ((v6) & 7) | 1);
    v19 = ap_ld_i32((char *)G + ((v8 & 15) * 8 + 0));
    v22 = ap_cmov_ge_u16(v23, v6, v16);
    v6 = ap_sub_u16(v13, v12);
    v13 = ap_vcast_vi32_from_vu32(v4);
    v15 = ap_pack_64_32(v22, v10);
    v19 = ap_and_i16(v7, v0);
    v20 = ap_pack_64_32(v15, v16);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
