#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[28]; int nloop = 14, nlim = 18;
static const long long INIT[40] = {(long long)0xc5684aa6fef522eULL,-159,(long long)0x231c497f3ab33403ULL,(long long)0xff56ff43e1c6812cULL,(long long)0x2ee0b2707afdd538ULL,46,(long long)0x44ee3c9b23139579ULL,(long long)0xdede2312d4709403ULL,(long long)0x26add71a1d09e2e1ULL,(long long)0x3665741907407cc2ULL,22,286,207,(long long)0x397f3a48fc5e83eULL,(long long)0xf2b2fe1376ff265aULL,-225,95,111,82,(long long)0xc7c86446d68763bbULL,(long long)0xcc0cd1994e31cab0ULL,-262,-17,(long long)0x37e4e27b2c6c51a1ULL,(long long)0xa0f20b1d3646c65aULL,(long long)0xfef9a62bc496c38fULL,(long long)0xe2e0ef225c85d5ebULL,-126,(long long)0xdaac1bbc7af9e7acULL,(long long)0xb0e690b503d187f3ULL,(long long)0x59371b2613788034ULL,(long long)0x45bbbd7abea661efULL,286,(long long)0x4093d725a3bb7939ULL,(long long)0x8b79b2c33a91af9eULL,(long long)0x2f729a1a3aa2a3ddULL,(long long)0xbc14473cd875d2b6ULL,-95,(long long)0x7bb16ae2db67f5c0ULL,19};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_add_u4(v0, v1);
  v0 = ap_or_i16(v1, v1);
  v0 = ap_mul_i32(v3, v0);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_add_u4(v3, v2);
  v2 = ap_nor_u4(v1, v2);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v11 = ap_cmov_ge_u4(v22, v8, v20);
  v11 = (ap_word)((unsigned long long)(v18) * (unsigned long long)(v3) + 100ULL);
  v19 = (ap_word)((unsigned long long)(v8) * (unsigned long long)(v13) + 32767ULL);
  v17 = ap_cmov_le_u16(v4, v11, v4);
  for (int i4 = 0; i4 < nloop; i4++) {
    v3 = ap_addi_i4(v2, -100);
    ap_st_u16((char *)G + ((v3 & 7) * 8 + 6), v12);
    v16 = (ap_word)((unsigned long long)(v21) * (unsigned long long)(v12) + 128ULL);
    v16 = ap_or_u32(v10, v19);
    v15 = (ap_word)((unsigned long long)(v11) * (unsigned long long)(v5) + 100ULL);
    v23 = (ap_word)((unsigned long long)(v9) * (unsigned long long)(v18) + 255ULL);
    v18 = ap_cmov_ne_i8(v7, v8, v23);
    v6 = ap_cmov_lt_u8(v11, v20, v11);
    ;
  }
  v1 = ap_addi_u16(v10, 5);
  v12 = ap_vreduce_add_vi4(v15);
  v15 = ap_cmov_lt_i32(v22, v5, v19);
  v3 = ap_cmov_ne_i4(v18, v20, v11);
  for (int i16 = 0; i16 < nlim; i16++) {
    v20 = (ap_word)((unsigned long long)(v18) * (unsigned long long)(v1) + 5ULL);
    v16 = (ap_word)((unsigned long long)(v9) * (unsigned long long)(v9) + 255ULL);
    v4 = ap_addi_u32(v15, 5);
    v22 = (ap_word)((unsigned long long)(v20) * (unsigned long long)(v10) + 127ULL);
    v17 = ap_cmov_eq_u16(v8, v17, v8);
    v8 = ap_cmov_le_i32(v17, v10, v5);
    v2 = ap_cmov_gt_u16(v0, v6, v18);
    v14 = ap_mul_i8(v23, v20);
    v19 = (ap_word)((unsigned long long)(v19) * (unsigned long long)(v2) + 305419896ULL);
    v18 = ap_xnor_u16(v17, v9);
  }
  v14 = ap_div_i4(v1, ((v21) & 7) | 1);
  v0 = ap_vreduce_add_vi8(v23);
  for (int i28 = 0; i28 < nlim; i28++) {
    v14 = ap_cmov_le_i64(v9, v19, v7);
    v18 = ap_vadd_rep_vi32(v15, v7);
    v7 = ap_cmov_lt_i16(v11, v5, v23);
    v15 = (ap_word)((unsigned long long)(v10) * (unsigned long long)(v6) + 305419896ULL);
    v0 = (ap_word)((unsigned long long)(v12) * (unsigned long long)(v7) + 1ULL);
    v9 = ap_mul_i16(v20, v12);
    v16 = ap_xor_i32(v14, v17);
    v2 = ap_div_i64(v22, ((v23) & 7) | 1);
    ;
  }
  v9 = ap_and_i32(v17, v3);
  v2 = (ap_word)((unsigned long long)(v4) * (unsigned long long)(v0) + 32768ULL);
  v13 = ap_abs_vi4(v17);
  { long long ix = 0; for (int j = 0; j < 10; j++) { v17 = ap_xor_i64(v13, ap_ldpi_u32((char *)G, &ix, 3)); v0 = ap_add_i32(v5, j); } }
  v9 = ap_cmov_eq_i8(v3, v16, v11);
  { long long ix = 0; for (int j = 0; j < 20; j++) { v6 = ap_sub_i64(v3, ap_ldpi_u16((char *)G, &ix, 3)); v18 = ap_add_i32(v23, j); } }
  v7 = ap_cmov_eq_u32(v23, v4, v23);
  v11 = ap_abs_vu4(v22);
  v16 = ap_vsub_vi8(v12, v0);
  v7 = ap_cmov_ne_u4(v21, v6, v14);
  for (int i46 = 0; i46 < 12; i46++) {
    v6 = (ap_word)((unsigned long long)(v18) * (unsigned long long)(v10) + 127ULL);
    v4 = ap_cmov_ne_u4(v1, v22, v21);
    v0 = ap_vmul_vi8(v14, v21);
    v13 = ap_cmov_le_u32(v6, v15, v21);
    v17 = ap_cmov_lt_i16(v14, v8, v0);
    v3 = ap_vreduce_add_vi32(v13);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
