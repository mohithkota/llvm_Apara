#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[40]; int nloop = 39, nlim = 9;
static const long long INIT[52] = {(long long)0xa25a470a6b4d2b8fULL,(long long)0xf62093aedfc0bc0cULL,-97,(long long)0x60b4f56a86346447ULL,(long long)0x25d511834379c4f1ULL,(long long)0x2e8149ee216a58f3ULL,(long long)0x782021b3eba309f7ULL,(long long)0x944c28bec04e20f9ULL,(long long)0x5a023eba043ab1bdULL,(long long)0x5a5156b625c670edULL,-260,(long long)0x28495a9b696a60e1ULL,(long long)0x88db3dbe5a75ea0cULL,(long long)0xd9231406e5edd6caULL,(long long)0x52ac79bae655915aULL,(long long)0x2ec6e71662e3ef7cULL,-62,276,(long long)0x6f7f4be2f7a77c3fULL,102,(long long)0x57f66e86585b8092ULL,-189,-154,(long long)0x86beb5cdff649d5aULL,(long long)0xafe72aef628221e8ULL,(long long)0x41e43f97357819b3ULL,(long long)0xcee24b8295ba6766ULL,-281,(long long)0x445f757cfa381453ULL,(long long)0x6101919f47fc2feaULL,(long long)0xa3d1f1af3231d190ULL,(long long)0x3f584da7d7c33d20ULL,(long long)0x58da5ad245c3a844ULL,119,128,(long long)0x5685774c237a5511ULL,(long long)0x516365390add383cULL,(long long)0xa1276cc5c33b904ULL,227,166,-296,(long long)0x5e05afe5e8ddbea6ULL,(long long)0x79c748bda57c42a3ULL,(long long)0x1cd9750b724399bdULL,(long long)0x7b25dfd559575d62ULL,(long long)0xf3a6ff62d1bc9c13ULL,-164,-243,(long long)0x4b4584acbdde8f66ULL,(long long)0xb278fee87bbbf123ULL,(long long)0xb95b2dc6afce5656ULL,(long long)0xd2b21d2347c2406aULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_nand_i4(v2, v2);
  v0 = ap_xor_u4(v3, v3);
  v3 = ap_or_u64(v2, v0);
  v2 = ap_nor_i8(v3, v1);
  v3 = ap_and_u4(v1, v0);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_xnor_u64(v0, v0);
  v0 = ap_sub_i16(v0, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29], v30 = INIT[30], v31 = INIT[31], v32 = INIT[32], v33 = INIT[33], v34 = INIT[34], v35 = INIT[35];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  { long long ix = 0; for (int j = 0; j < 10; j++) { v0 = ap_xor_i64(v27, ap_ldpi_i32((char *)G, &ix, 3)); v27 = ap_add_i32(v18, j); } }
  { long long ix = 0; for (int j = 0; j < 9; j++) { v30 = ap_mul_i64(v8, ap_ldpi_u32((char *)G, &ix, 2)); v8 = ap_add_i32(v10, j); } }
  v8 = ap_cmov_le_u32(v18, v7, v31);
  for (int i3 = 0; i3 < nlim; i3++) {
    v34 = ap_nand_u4(v30, v21);
    v11 = (ap_word)((unsigned long long)(v19) * (unsigned long long)(v1) + 305419896ULL);
    v24 = (ap_word)((unsigned long long)(v27) * (unsigned long long)(v8) + 127ULL);
    v17 = ap_vsub_vi32(v6, v14);
    v26 = (ap_word)((unsigned long long)(v10) * (unsigned long long)(v8) + 128ULL);
    v18 = ap_cmov_gt_u32(v24, v28, v11);
    v3 = ap_vreduce_add_vi4(v17);
  }
  v18 = ap_vadd_rep_vu8(v12, v15);
  v20 = (ap_word)((unsigned long long)(v3) * (unsigned long long)(v12) + 32768ULL);
  v32 = ap_cmov_gt_i4(v22, v25, v1);
  v12 = ap_vreduce_min_vi32(v27);
  v31 = ap_mul_u4(v3, v1);
  v25 = ap_xor_i16(v23, v35);
  v6 = ap_abs_vi4(v16);
  v0 = ap_cmov_lt_i4(v7, v28, v0);
  v12 = (ap_word)((unsigned long long)(v17) * (unsigned long long)(v35) + 128ULL);
  v3 = ap_add_u32(v24, v23);
  v19 = ap_div_u8(v11, ((v19) & 7) | 1);
  v12 = (ap_word)((unsigned long long)(v21) * (unsigned long long)(v7) + 128ULL);
  v11 = ap_nor_u16(v33, v5);
  v13 = ap_nor_i32(v21, v31);
  v5 = (ap_word)((unsigned long long)(v1) * (unsigned long long)(v27) + 32767ULL);
  v6 = ap_vreduce_min_vi8(v12);
  v35 = (ap_word)((unsigned long long)(v7) * (unsigned long long)(v32) + 32768ULL);
  v18 = ap_vsub_rep_vi32(v8, v0);
  { long long ix = 0; for (int j = 0; j < 6; j++) { v29 = ap_mul_i64(v34, ap_ldpi_i16((char *)G, &ix, 3)); v23 = ap_add_i32(v27, j); } }
  if ((v0 & 3) != 1) { v35 = ap_add_i64(v24, v10); } else { v34 = ap_xor_i64(v10, v13); }
  for (int i30 = 0; i30 < 33; i30++) {
    v20 = ap_mul_i16(v20, v0);
    v34 = ap_cmov_ne_u4(v29, v30, v18);
    v18 = ap_div_u32(v17, ((v33) & 7) | 1);
    v28 = (ap_word)((unsigned long long)(v32) * (unsigned long long)(v4) + 100ULL);
    v14 = (ap_word)((unsigned long long)(v28) * (unsigned long long)(v6) + 305419896ULL);
    v17 = ap_xor_u4(v35, v30);
    v22 = ap_vadd_rep_vi32(v29, v33);
    v4 = ap_nor_i32(v5, v6);
    v33 = (ap_word)((unsigned long long)(v21) * (unsigned long long)(v17) + 255ULL);
    v15 = ap_vadd_vi32(v16, v8);
    ;
  }
  v28 = ap_vmul_vi32(v17, v35);
  for (int i41 = 0; i41 < 16; i41++) {
    v34 = (ap_word)((unsigned long long)(v7) * (unsigned long long)(v2) + 32768ULL);
    v8 = ap_cmov_ne_u16(v0, v22, v1);
    v9 = ap_cmov_gt_i16(v19, v7, v7);
    v1 = ap_shr_u4(v9, (v20) & 7);
    v7 = ap_mul_i32(v14, v30);
    v10 = (ap_word)((unsigned long long)(v8) * (unsigned long long)(v4) + 5ULL);
    v16 = (ap_word)((unsigned long long)(v1) * (unsigned long long)(v8) + 5ULL);
    v3 = ap_add_u16(v19, v7);
    v3 = ap_cmov_ne_i16(v25, v12, v23);
    ;
  }
  v26 = ap_div_i64(v25, ((v18) & 7) | 1);
  v35 = ap_cmov_eq_i32(v33, v7, v9);
  for (int i52 = 0; i52 < 12; i52++) {
    v15 = (ap_word)((unsigned long long)(v12) * (unsigned long long)(v11) + 32767ULL);
    v22 = ap_shr_u64(v30, (v34) & 7);
    v23 = ap_vsub_rep_vi16(v5, v0);
    v25 = ap_cmov_lt_u4(v22, v19, v14);
    v32 = ap_cmov_gt_i4(v22, v29, v17);
    v7 = ap_abs_vi32(v11);
    v7 = ap_addi_i64(v17, 305419896);
    v29 = (ap_word)((unsigned long long)(v7) * (unsigned long long)(v21) + 305419896ULL);
    v29 = ap_cmov_lt_u16(v6, v35, v0);
    ;
  }
  v19 = ap_vreduce_add_vu16(v10);
  v14 = ap_div_i32(v10, ((v9) & 7) | 1);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29; OUT[30] = v30; OUT[31] = v31; OUT[32] = v32; OUT[33] = v33; OUT[34] = v34; OUT[35] = v35;
  OUT[36] = q0[0] ^ q1[1]; OUT[37] = q2[0] ^ (q3[1] >> 3); return 0; }
