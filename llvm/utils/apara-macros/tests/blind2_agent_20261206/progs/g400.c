#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[34]; int nloop = 25, nlim = 5;
static const long long INIT[46] = {(long long)0xc71b43c0c78f3ef0ULL,(long long)0xc6acbc61ef8c8755ULL,260,(long long)0x48ec17bed80b5f5bULL,(long long)0xe71d0ec1a95ffaa0ULL,(long long)0xca5c210524568879ULL,-255,-294,(long long)0x3a9421df9e193b39ULL,(long long)0x38081a58d08bd06aULL,(long long)0x5371636b1799291bULL,-233,(long long)0x13486fbcde757e36ULL,281,-273,(long long)0x3a5376d718626afdULL,262,(long long)0x9ebb0a07134541baULL,(long long)0x67475fa053c7253eULL,(long long)0xdc981e1507a782e9ULL,(long long)0x6c1059741ce4cf3eULL,92,-17,193,-129,(long long)0xb38f016656bc89b7ULL,-1,(long long)0x48a7ee6a26d51890ULL,-223,(long long)0x300c558dcb4c65c2ULL,(long long)0x9a9b00db650c6899ULL,187,(long long)0xb7d5740664ea6bb3ULL,(long long)0xf75d0897ab838d56ULL,27,(long long)0x8bdd101fc69f2953ULL,286,(long long)0x26f3e2af88ec5cc8ULL,15,(long long)0xb9668ff3dcf01879ULL,-274,(long long)0xf4e5df02c2bb4b71ULL,(long long)0x132733f1c36536d3ULL,(long long)0x4a4d74c50f57c731ULL,(long long)0xb59dac2581715e4ULL,(long long)0x7b0dad99c12dedc0ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_and_u32(v3, v1);
  v2 = ap_add_u64(v0, v3);
  v3 = ap_xor_i32(v2, v2);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_mul_i16(v1, v1);
  v3 = ap_mul_i8(v0, v0);
  v1 = ap_add_i16(v1, v1);
  v3 = ap_xor_i64(v1, v2);
  v2 = ap_sub_i64(v1, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v21 = (ap_word)((unsigned long long)(v8) * (unsigned long long)(v15) + 5ULL);
  v2 = ap_nor_i8(v0, v21);
  { long long ix = 0; for (int j = 0; j < 26; j++) { v24 = ap_mul_i64(v6, ap_ldpi_i16((char *)G, &ix, 2)); v16 = ap_xor_i64(v26, j); } }
  for (int i3 = 0; i3 < nlim; i3++) {
    v23 = (ap_word)((unsigned long long)(v13) * (unsigned long long)(v17) + 255ULL);
    v7 = ap_vsub_rep_vu16(v0, v29);
    v2 = (ap_word)((unsigned long long)(v15) * (unsigned long long)(v24) + 32767ULL);
    v6 = ap_cmov_ne_u32(v23, v4, v10);
    v23 = ap_dot_acc_vu4(v17, v6, v28);
    v25 = ap_nor_i32(v26, v3);
    v23 = ap_xnor_i16(v2, v27);
  }
  v18 = ap_nand_u16(v17, v11);
  v16 = (ap_word)((unsigned long long)(v17) * (unsigned long long)(v8) + 32768ULL);
  v0 = ap_vreduce_min_vi4(v17);
  for (int i13 = 0; i13 < nloop; i13++) {
    v3 = ap_vcast_vu16_from_vi16(v23);
    v27 = (ap_word)((unsigned long long)(v23) * (unsigned long long)(v27) + 100ULL);
    v8 = ap_vsub_rep_vi32(v4, v14);
    v12 = ap_div_i16(v1, ((v16) & 7) | 1);
    v2 = ap_vmul_vi8(v0, v24);
  }
  for (int i18 = 0; i18 < nlim; i18++) {
    v27 = ap_dot_vu8(v9, v11);
    v9 = ap_vadd_vi32(v1, v27);
    v18 = ap_vadd_vi32(v28, v10);
    v15 = ap_vmul_vi32(v6, v27);
    v27 = ap_or_u32(v28, v27);
  }
  v26 = ap_vsub_rep_vi16(v21, v7);
  for (int i24 = 0; i24 < 8; i24++) {
    v12 = ap_div_u32(v4, ((v28) & 7) | 1);
    v29 = ap_xor_u4(v20, v15);
    v19 = ap_cmov_le_i16(v20, v1, v19);
    v9 = ap_cmov_gt_i64(v13, v20, v11);
    v27 = ap_cmov_ge_i32(v12, v28, v5);
    if ((v11 & 7) != 1) { v26 = ap_add_i64(v25, v19); } else { v5 = ap_xor_i64(v26, v28); }
    v20 = ap_or_i8(v21, v13);
    v14 = ap_vreduce_max_vi16(v25);
    v26 = ap_cmov_gt_i32(v19, v21, v6);
    v13 = ap_cmov_le_i4(v4, v12, v8);
  }
  v8 = ap_vcast_vi16_from_vu16(v5);
  v4 = (ap_word)((unsigned long long)(v4) * (unsigned long long)(v0) + 5ULL);
  { long long ix = 127; for (int j = 0; j < 23; j++) { v18 = ap_mul_i64(v28, ap_ldpi_u8((char *)G, &ix, -2)); v22 = ap_xor_i64(v16, j); } }
  { long long ix = 124; for (int j = 0; j < 9; j++) { v5 = ap_mul_i64(v14, ap_ldpi_u32((char *)G, &ix, -2)); v27 = ap_xor_i64(v13, j); } }
  v13 = ap_sub_u64(v15, v21);
  for (int i39 = 0; i39 < 33; i39++) {
    v11 = ap_cmov_lt_u8(v13, v1, v5);
    v21 = ap_vreduce_add_vi4(v26);
    v12 = (ap_word)((unsigned long long)(v10) * (unsigned long long)(v12) + 1ULL);
    v28 = h1(v7, v7);
    v3 = ap_abs_vi16(v18);
    v7 = ap_cmov_lt_i64(v11, v19, v20);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
