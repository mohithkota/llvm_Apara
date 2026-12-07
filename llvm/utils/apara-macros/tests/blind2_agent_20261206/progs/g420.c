#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[28]; int nloop = 32, nlim = 17;
static const long long INIT[40] = {(long long)0xa9e7371bc39170f3ULL,-184,(long long)0x7c2e8e27535470aaULL,-282,-170,(long long)0x6e732e81fb299284ULL,(long long)0xeb34f578e41c934aULL,(long long)0x257e50d5d3f9b2c7ULL,-33,(long long)0xaad8bc7a7b43b1ebULL,(long long)0x261498e7efc0655ULL,(long long)0xcbd421d99c39763bULL,-216,(long long)0x25b0d9ead7cb2b1ULL,218,(long long)0x4cb04e4d25d4f038ULL,(long long)0xcdc50cfe023c47cdULL,(long long)0x6bb1421f1eb7bc1fULL,-283,-101,232,(long long)0x77b495b9a972d085ULL,266,(long long)0x206bdbecc1e61f3cULL,264,(long long)0xff4dfa062f6d6f75ULL,173,(long long)0xdd4957a900fa8b86ULL,197,(long long)0xec00175e86fb12f2ULL,-5,(long long)0x25f39e96d8b589b4ULL,152,(long long)0x9c98056337e2875ULL,(long long)0x372fa4d0d1356eb8ULL,44,(long long)0xd7f2b58d265efe6aULL,-262,64,(long long)0x87169f52c946db8cULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_nand_i4(v1, v1);
  v0 = ap_xnor_i32(v1, v2);
  v2 = ap_and_u8(v3, v1);
  v1 = ap_sub_u4(v2, v2);
  v3 = ap_xnor_u8(v1, v0);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_sub_u16(v3, v2);
  v3 = ap_or_i64(v2, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v17 = ap_vsub_rep_vi32(v11, v5);
  v4 = (ap_word)((unsigned long long)(v13) * (unsigned long long)(v18) + 1ULL);
  v4 = ap_vsub_vi16(v22, v3);
  v0 = ap_div_u32(v7, ((v10) & 7) | 1);
  v1 = ap_vreduce_min_vi16(v12);
  v4 = (ap_word)((unsigned long long)(v13) * (unsigned long long)(v21) + 32768ULL);
  v15 = (ap_word)((unsigned long long)(v23) * (unsigned long long)(v19) + 305419896ULL);
  v0 = ap_and_u8(v16, v8);
  v8 = ap_cmov_ne_i16(v6, v9, v11);
  for (int i9 = 0; i9 < 8; i9++) {
    v19 = ap_cmov_ge_i64(v6, v23, v9);
    v7 = ap_nand_i8(v14, v10);
    v19 = (ap_word)((unsigned long long)(v14) * (unsigned long long)(v18) + 128ULL);
    v21 = (ap_word)((unsigned long long)(v20) * (unsigned long long)(v13) + 255ULL);
    v20 = ap_dot_vu8(v22, v13);
    v3 = ap_add_i32(v9, v10);
    v11 = v2 ^ ap_set(0, 44308);
    v1 = ap_vreduce_add_vi4(v2);
    v23 = ap_nor_i16(v1, v10);
    ;
  }
  for (int i18 = 0; i18 < nloop; i18++) {
    v23 = (ap_word)((unsigned long long)(v11) * (unsigned long long)(v2) + 5ULL);
    v3 = ap_cmov_eq_i8(v7, v11, v22);
    v5 = ap_ld_u16((char *)G + ((v15 & 7) * 8 + 0));
    v21 = ap_cmov_ne_u16(v16, v18, v2);
    ;
  }
  v8 = ap_vadd_vu32(v22, v18);
  for (int i23 = 0; i23 < nloop; i23++) {
    v10 = ap_cmov_eq_i32(v8, v13, v17);
    v20 = ap_vmul_rep_vu16(v21, v7);
    v5 = (ap_word)((unsigned long long)(v10) * (unsigned long long)(v0) + 128ULL);
    v10 = ap_vreduce_add_vu8(v16);
    v0 = ap_add_u32(v2, v12);
    v4 = ap_cmov_le_i8(v14, v5, v11);
    v6 = ap_cmov_le_u8(v23, v11, v13);
    ;
  }
  v16 = ap_mul_u4(v11, v10);
  v21 = ap_cmov_ne_u4(v2, v23, v21);
  v23 = ap_cmov_ge_u4(v13, v3, v13);
  { long long ix = 0; for (int j = 0; j < 3; j++) { v13 = ap_sub_i64(v15, ap_ldpi_i64((char *)G, &ix, 2)); v13 = ap_xor_i64(v19, j); } }
  for (int i34 = 0; i34 < nloop; i34++) {
    v9 = (ap_word)((unsigned long long)(v22) * (unsigned long long)(v3) + 128ULL);
    v23 = (ap_word)((unsigned long long)(v14) * (unsigned long long)(v13) + 100ULL);
    v15 = ap_cmov_ge_i32(v7, v15, v2);
    v23 = (ap_word)((unsigned long long)(v20) * (unsigned long long)(v18) + 32767ULL);
    v13 = (ap_word)((unsigned long long)(v17) * (unsigned long long)(v7) + 32767ULL);
    v19 = ap_and_i4(v15, v12);
    ;
  }
  for (int i40 = 0; i40 < nloop; i40++) {
    v10 = ap_slice(v11, 37, 3);
    v2 = ap_nor_i4(v3, v7);
    v3 = ap_shr_i16(v5, (v10) & 7);
    v23 = ap_and_u32(v22, v6);
    v5 = (ap_word)((unsigned long long)(v9) * (unsigned long long)(v0) + 255ULL);
    v23 = (ap_word)((unsigned long long)(v9) * (unsigned long long)(v23) + 1ULL);
    ;
  }
  for (int i46 = 0; i46 < 8; i46++) {
    v14 = (ap_word)((unsigned long long)(v23) * (unsigned long long)(v22) + 32767ULL);
    v20 = ap_cmov_ne_u4(v20, v3, v14);
    v6 = ap_cmov_eq_i32(v3, v4, v14);
    v22 = (ap_word)((unsigned long long)(v10) * (unsigned long long)(v13) + 32768ULL);
    v9 = ap_cmov_ge_u8(v16, v13, v8);
    v1 = ap_add_i16(v21, v9);
    v18 = v0 ^ ap_set(6, 30883);
    v6 = (ap_word)((unsigned long long)(v22) * (unsigned long long)(v15) + 127ULL);
    ;
  }
  v20 = ap_vreduce_max_vi4(v22);
  v5 = ap_mul_i64(v5, v11);
  v7 = (ap_word)((unsigned long long)(v8) * (unsigned long long)(v5) + 305419896ULL);
  for (int i57 = 0; i57 < nloop; i57++) {
    v0 = ap_dot_acc_vi32(v2, v18, v1);
    v7 = ap_vreduce_min_vi16(v22);
    v9 = ap_cmov_ne_u32(v23, v23, v7);
    v6 = ap_vreduce_add_vu4(v14);
    v13 = (ap_word)((unsigned long long)(v6) * (unsigned long long)(v2) + 1ULL);
    v21 = ap_cmov_ge_i8(v17, v8, v21);
    v23 = ap_slice(v15, 60, 30);
    v15 = ap_cmov_ne_u8(v9, v4, v5);
    v11 = ap_cmov_lt_i16(v16, v23, v4);
  }
  for (int i66 = 0; i66 < nlim; i66++) {
    v4 = (ap_word)((unsigned long long)(v5) * (unsigned long long)(v1) + 100ULL);
    v9 = ap_vreduce_min_vu8(v18);
    v20 = ap_or_i64(v13, v14);
    v18 = ap_addi_i16(v20, 305419896);
    v16 = (ap_word)((unsigned long long)(v6) * (unsigned long long)(v15) + 305419896ULL);
    v7 = ap_cmov_ge_u16(v3, v3, v17);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
