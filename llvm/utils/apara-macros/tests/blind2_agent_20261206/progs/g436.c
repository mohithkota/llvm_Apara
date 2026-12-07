#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[34]; int nloop = 34, nlim = 14;
static const long long INIT[46] = {(long long)0x3ddb78315eba7d07ULL,(long long)0x5b476d36191f25a0ULL,-189,157,-247,(long long)0xfd5699cb01e60321ULL,153,(long long)0x95bfa60b823ff09cULL,(long long)0x481d2490aa132423ULL,134,(long long)0xb8bfe4b55c8b88f4ULL,-215,(long long)0x6ff08601170718ccULL,-123,-207,20,(long long)0x3db2581845295554ULL,(long long)0x40c7cb18f0608752ULL,-78,196,263,(long long)0xd0940e247e885174ULL,(long long)0x7d6268f416430983ULL,(long long)0x2a3c8f812533a860ULL,-21,(long long)0x407fe56bb7da2dafULL,-57,(long long)0x7aab1ba55218170bULL,(long long)0x918e731fa014f9eULL,83,-212,-265,(long long)0xc28e4c59feb98f03ULL,(long long)0xcc83fa2c0066083ULL,-70,208,-46,(long long)0xafa8d77b8854f3c9ULL,-47,(long long)0x7c467a93dd1df2cdULL,(long long)0x465308b4bf6fb641ULL,(long long)0xb506445486254079ULL,-169,(long long)0x126faae3030f935ULL,-140,(long long)0x4f83405aecae5037ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_and_u64(v1, v2);
  v1 = ap_mul_u4(v2, v1);
  v1 = ap_xnor_i4(v2, v2);
  v1 = ap_nor_i8(v1, v3);
  v0 = ap_nor_u64(v0, v3);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v29 = ap_vreduce_mul_vi32(v11);
  v11 = ap_cmov_ge_u32(v15, v10, v7);
  { long long ix = 0; for (int j = 0; j < 16; j++) { v3 = ap_xor_i64(v29, ap_ldpi_i32((char *)G, &ix, 1)); v14 = ap_xor_i64(v29, j); } }
  for (int i3 = 0; i3 < nlim; i3++) {
    v6 = ap_vadd_rep_vu32(v19, v11);
    v16 = ap_cmov_gt_i32(v22, v11, v24);
    v28 = ap_and_i64(v6, v14);
    v8 = (ap_word)((unsigned long long)(v5) * (unsigned long long)(v7) + 0ULL);
    v25 = ap_mul_u16(v7, v6);
  }
  v27 = ap_vreduce_max_vi4(v26);
  v15 = (ap_word)((unsigned long long)(v13) * (unsigned long long)(v19) + 127ULL);
  v29 = ap_vreduce_add_vi4(v28);
  v29 = ap_vsub_rep_vi16(v26, v20);
  v8 = ap_addi_u16(v4, 0);
  for (int i13 = 0; i13 < 16; i13++) {
    v21 = ap_cmov_lt_u16(v12, v19, v6);
    v27 = (ap_word)((unsigned long long)(v10) * (unsigned long long)(v21) + 65535ULL);
    v27 = ap_vmul_rep_vi16(v18, v10);
    v21 = ap_addi_u32(v22, 5);
    v5 = ap_vsub_vu8(v20, v8);
    v14 = ap_addi_i32(v0, 32767);
    v18 = ap_add_i8(v13, v7);
    v16 = (ap_word)((unsigned long long)(v29) * (unsigned long long)(v28) + 305419896ULL);
    v14 = (ap_word)((unsigned long long)(v18) * (unsigned long long)(v5) + 128ULL);
    v1 = ap_cmov_ne_i8(v24, v8, v0);
  }
  { long long ix = 0; for (int j = 0; j < 15; j++) { v21 = ap_sub_i64(v27, ap_ldpi_i32((char *)G, &ix, 2)); v29 = ap_add_i32(v15, j); } }
  v17 = ap_vreduce_min_vu4(v20);
  v28 = ap_cmov_ge_u16(v9, v21, v6);
  for (int i26 = 0; i26 < 16; i26++) {
    v2 = ap_shl_i8(v19, (v1) & 7);
    v17 = ap_vmul_vi8(v25, v23);
    v20 = (ap_word)((unsigned long long)(v25) * (unsigned long long)(v6) + 100ULL);
    q0[0] = v29; v25 = ap_xor_i64(q0[1], v14);
  }
  v7 = (ap_word)((unsigned long long)(v21) * (unsigned long long)(v12) + 1ULL);
  v22 = ap_cmov_eq_i64(v9, v10, v19);
  v10 = (ap_word)((unsigned long long)(v6) * (unsigned long long)(v3) + 305419896ULL);
  for (int i33 = 0; i33 < 33; i33++) {
    v7 = ap_cmov_gt_i8(v22, v6, v26);
    v1 = ap_shr_i8(v3, (v29) & 7);
    v4 = ap_xor_u64(v14, v17);
    v25 = ap_cmov_eq_i16(v22, v2, v14);
    v9 = ap_vsub_rep_vi32(v11, v1);
    v11 = ap_vadd_rep_vi16(v7, v20);
    v19 = ap_vmul_vu16(v4, v18);
    v8 = ap_shr_i16(v17, (v6) & 7);
    v21 = (ap_word)((unsigned long long)(v3) * (unsigned long long)(v7) + 32767ULL);
    v27 = ap_div_i64(v21, ((v2) & 7) | 1);
    ;
  }
  v23 = ap_cmov_lt_u16(v2, v6, v11);
  v7 = ap_cmov_gt_u8(v17, v5, v5);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
