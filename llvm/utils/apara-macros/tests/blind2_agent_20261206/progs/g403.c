#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[28]; int nloop = 30, nlim = 2;
static const long long INIT[40] = {-26,188,(long long)0xe0f0ced2874fb0f9ULL,(long long)0xbe956c95608e85c1ULL,75,(long long)0xd3a1390fb1c3909dULL,-36,-152,(long long)0x30b4fac828a3dbd2ULL,297,147,(long long)0x78221a15d010a79eULL,137,-297,(long long)0xcb2cd92928158354ULL,57,(long long)0x8afd15ae59c22ad6ULL,(long long)0x96426033dfd23479ULL,-179,(long long)0xdb3ca468a55b5854ULL,-292,271,135,(long long)0x75e70842c35354e0ULL,(long long)0x25468c9dbf29ad5fULL,(long long)0x666155ea2af6a566ULL,(long long)0x3efa4f85b1eba1f0ULL,-7,229,198,(long long)0x9ca1441375308111ULL,76,(long long)0x5318c0d6338ef270ULL,(long long)0x2302522cef8f22fcULL,(long long)0x1243a4615cacf463ULL,(long long)0x5b3ecfaa34c20160ULL,(long long)0x5f8eb70d2dbcf264ULL,(long long)0x9eae70bd26b47c44ULL,-198,49};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_or_u64(v3, v2);
  v2 = ap_and_u64(v1, v1);
  v0 = ap_xnor_i4(v3, v1);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_or_i64(v3, v0);
  v2 = ap_xor_i64(v3, v1);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  { long long ix = 126; for (int j = 0; j < 12; j++) { v17 = ap_mul_i64(v12, ap_ldpi_u16((char *)G, &ix, -3)); v1 = ap_add_i32(v12, j); } }
  v21 = (ap_word)((unsigned long long)(v0) * (unsigned long long)(v19) + 65535ULL);
  v9 = ap_nand_i8(v7, v12);
  { long long ix = 0; for (int j = 0; j < 5; j++) { v18 = ap_mul_i64(v19, ap_ldpi_i64((char *)G, &ix, 3)); v19 = ap_add_i32(v2, j); } }
  for (int i4 = 0; i4 < nlim; i4++) {
    v19 = ap_addi_i16(v5, 65535);
    v14 = (ap_word)((unsigned long long)(v16) * (unsigned long long)(v14) + 100ULL);
    v4 = ap_nand_u16(v11, v1);
    v12 = ap_dot_acc_vu4(v4, v18, v20);
    v21 = ap_cmov_eq_u32(v19, v2, v14);
    v5 = ap_cmov_ne_u8(v19, v5, v8);
    v19 = (ap_word)((unsigned long long)(v17) * (unsigned long long)(v20) + 305419896ULL);
    v13 = (ap_word)((unsigned long long)(v17) * (unsigned long long)(v21) + 1ULL);
    ;
  }
  { long long ix = 0; for (int j = 0; j < 27; j++) { v23 = ap_sub_i64(v2, ap_ldpi_u32((char *)G, &ix, 1)); v20 = ap_xor_i64(v0, j); } }
  for (int i13 = 0; i13 < 8; i13++) {
    v20 = ap_nand_u4(v22, v16);
    v11 = ap_vreduce_min_vu4(v7);
    v0 = (ap_word)((unsigned long long)(v8) * (unsigned long long)(v16) + 305419896ULL);
    v23 = ap_ld_u32((char *)G + ((v20 & 3) * 8 + 0));
    ;
  }
  v15 = ap_cmov_ge_u16(v15, v20, v21);
  { long long ix = 0; for (int j = 0; j < 30; j++) { v17 = ap_sub_i64(v16, ap_ldpi_i32((char *)G, &ix, 1)); v12 = ap_add_i32(v10, j); } }
  v6 = (ap_word)((unsigned long long)(v14) * (unsigned long long)(v10) + 5ULL);
  v1 = ap_cmov_le_i32(v20, v14, v6);
  v19 = ap_vsub_rep_vu32(v3, v13);
  v18 = (ap_word)((unsigned long long)(v17) * (unsigned long long)(v0) + 5ULL);
  v15 = ap_cmov_lt_i4(v1, v21, v0);
  v14 = ap_vreduce_mul_vu32(v10);
  v17 = ap_sub_i64(v17, v18);
  for (int i26 = 0; i26 < 16; i26++) {
    v12 = ap_vreduce_min_vu8(v17);
    v20 = ap_cmov_ne_i64(v21, v0, v5);
    v16 = (ap_word)((unsigned long long)(v21) * (unsigned long long)(v11) + 65535ULL);
    v20 = (ap_word)((unsigned long long)(v8) * (unsigned long long)(v5) + 32768ULL);
    v6 = (ap_word)((unsigned long long)(v3) * (unsigned long long)(v13) + 1ULL);
    v13 = ap_vsub_vi16(v18, v21);
    v21 = ap_cmov_ne_u4(v21, v7, v20);
    v22 = ap_cmov_le_u8(v19, v21, v23);
    v15 = ap_vsub_rep_vu8(v21, v8);
    v21 = ap_div_u32(v0, ((v1) & 7) | 1);
  }
  for (int i36 = 0; i36 < 12; i36++) {
    v4 = ap_add_u32(v13, v14);
    v14 = ap_nor_i16(v17, v21);
    v16 = ap_abs_vi32(v6);
    v6 = ap_vsub_rep_vu16(v7, v18);
    v10 = ap_mul_i8(v21, v10);
    v23 = ap_cmov_eq_u16(v20, v19, v23);
    ;
  }
  v14 = ap_vreduce_max_vi8(v12);
  v16 = ap_cmov_ne_i32(v14, v21, v5);
  for (int i44 = 0; i44 < 12; i44++) {
    v20 = (ap_word)((unsigned long long)(v9) * (unsigned long long)(v19) + 1ULL);
    v17 = ap_vsub_vu16(v6, v9);
    v11 = ap_cmov_eq_i8(v15, v15, v5);
    v10 = ap_vreduce_max_vu4(v16);
    v11 = ap_shl_i8(v4, (v6) & 7);
    v1 = (ap_word)((unsigned long long)(v6) * (unsigned long long)(v17) + 127ULL);
    ap_st_u16((char *)G + ((v2 & 7) * 8 + 2), v21);
    v18 = ap_vadd_vu16(v20, v21);
  }
  { long long ix = 0; for (int j = 0; j < 18; j++) { v6 = ap_sub_i64(v12, ap_ldpi_u32((char *)G, &ix, 1)); v17 = ap_add_i32(v8, j); } }
  { long long ix = 0; for (int j = 0; j < 15; j++) { v0 = ap_xor_i64(v23, ap_ldpi_i32((char *)G, &ix, 2)); v12 = ap_xor_i64(v3, j); } }
  v2 = ap_cmov_lt_i32(v10, v8, v20);
  { long long ix = 124; for (int j = 0; j < 10; j++) { v10 = ap_sub_i64(v9, ap_ldpi_u32((char *)G, &ix, -3)); v14 = ap_xor_i64(v17, j); } }
  v5 = (ap_word)((unsigned long long)(v23) * (unsigned long long)(v21) + 255ULL);
  v11 = ap_abs_vu4(v23);
  v20 = (ap_word)((unsigned long long)(v14) * (unsigned long long)(v7) + 32768ULL);
  { long long ix = 0; for (int j = 0; j < 15; j++) { v8 = ap_add_i64(v18, ap_ldpi_u32((char *)G, &ix, 2)); v9 = ap_add_i32(v10, j); } }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
