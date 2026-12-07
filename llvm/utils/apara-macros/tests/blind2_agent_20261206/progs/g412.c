#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[34]; int nloop = 12, nlim = 6;
static const long long INIT[46] = {-183,(long long)0x320559fc909ab41dULL,(long long)0x12607a7300466682ULL,(long long)0x5a2bc5b22d377382ULL,223,(long long)0x4a85445f405d941fULL,(long long)0x665155b6859fc8e7ULL,(long long)0x559b3b53eefa001cULL,(long long)0x38711c188b7c4c18ULL,(long long)0xb4c3602a1f09957fULL,102,(long long)0xf5c00cb347675560ULL,(long long)0xe6e1839131174723ULL,(long long)0x68ab601204cd2660ULL,-254,255,(long long)0x1edfb8b4d6a03291ULL,(long long)0xb118341306fff856ULL,-55,(long long)0x8bc78cef89c41624ULL,(long long)0x835587814293f93eULL,187,-88,(long long)0x1325b0b376308b85ULL,(long long)0x88193f4803155803ULL,-146,(long long)0xa618c877f6d4086cULL,43,(long long)0x61dbee797e4811ffULL,(long long)0xcbfa3bea23f8dc94ULL,297,(long long)0xe4004000207afd4cULL,199,(long long)0x1b7889deb7975d6dULL,(long long)0x424f7400b897ad2fULL,(long long)0xa212665f796aed08ULL,(long long)0x1d36fc8259103729ULL,(long long)0x56223dc27339a5d3ULL,(long long)0x5a8f5a506bd267cdULL,-282,(long long)0x19ce251fb3745641ULL,(long long)0x3d3eb81639e2e5c0ULL,(long long)0x923f093688a8118bULL,-165,(long long)0x3d9d25907f18d529ULL,-33};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_and_i4(v1, v3);
  v3 = ap_xor_i8(v0, v0);
  v0 = ap_or_i4(v2, v0);
  v0 = ap_nor_i8(v2, v3);
  v3 = ap_or_i8(v0, v2);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_mul_u64(v0, v1);
  v1 = ap_and_i8(v1, v0);
  v0 = ap_mul_i32(v2, v1);
  v3 = ap_mul_u64(v1, v3);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v27 = ap_vadd_vi32(v10, v12);
  v25 = ap_abs_vu32(v0);
  v14 = ap_abs_vu8(v25);
  v20 = ap_vmul_rep_vi32(v11, v21);
  v20 = (ap_word)((unsigned long long)(v18) * (unsigned long long)(v23) + 100ULL);
  v14 = ap_vsub_vi8(v13, v9);
  v20 = (ap_word)((unsigned long long)(v8) * (unsigned long long)(v20) + 32768ULL);
  ap_st_i8((char *)G + ((v17 & 3) * 8 + 3), v5);
  v6 = ap_sub_u16(v4, v15);
  v21 = ap_cmov_le_u16(v2, v5, v3);
  v23 = ap_vsub_rep_vu32(v8, v7);
  { long long ix = 127; for (int j = 0; j < 4; j++) { v24 = ap_mul_i64(v14, ap_ldpi_u8((char *)G, &ix, -1)); v18 = ap_xor_i64(v11, j); } }
  v19 = ap_div_i8(v14, ((v29) & 7) | 1);
  v3 = (ap_word)((unsigned long long)(v16) * (unsigned long long)(v5) + 0ULL);
  v3 = ap_cmov_le_i64(v3, v8, v0);
  for (int i15 = 0; i15 < 33; i15++) {
    v7 = (ap_word)((unsigned long long)(v14) * (unsigned long long)(v21) + 1ULL);
    v22 = ap_cmov_lt_u4(v22, v10, v6);
    v20 = ap_addi_u32(v2, -32768);
    v14 = (ap_word)((unsigned long long)(v22) * (unsigned long long)(v23) + 100ULL);
    v25 = ap_shl_u16(v12, (v3) & 7);
    v23 = ap_vreduce_max_vi8(v20);
    v9 = ap_cmov_le_i16(v22, v16, v6);
    v8 = ap_ld_u32((char *)G + ((v18 & 7) * 8 + 0));
    v10 = ap_vreduce_add_vi16(v11);
    v27 = ap_add_u16(v21, v25);
    ;
  }
  v25 = ap_cmov_lt_i4(v22, v1, v27);
  v6 = ap_cmov_ge_i4(v26, v14, v13);
  v13 = ap_or_i16(v15, v23);
  v12 = ap_vreduce_max_vi32(v29);
  v5 = ap_and_u4(v10, v9);
  for (int i30 = 0; i30 < nlim; i30++) {
    v21 = (ap_word)((unsigned long long)(v10) * (unsigned long long)(v24) + 255ULL);
    v13 = (ap_word)((unsigned long long)(v6) * (unsigned long long)(v17) + 1ULL);
    v22 = ap_vsub_rep_vi8(v15, v4);
    v27 = ap_xnor_u4(v22, v19);
    v2 = ap_cmov_gt_u8(v13, v26, v25);
    v7 = (ap_word)((unsigned long long)(v0) * (unsigned long long)(v29) + 5ULL);
    v17 = ap_mul_i16(v1, v2);
    v9 = (ap_word)((unsigned long long)(v12) * (unsigned long long)(v28) + 255ULL);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
