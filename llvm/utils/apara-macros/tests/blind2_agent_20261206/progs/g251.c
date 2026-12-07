#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[28]; int nloop = 33, nlim = 36;
static const long long INIT[40] = {(long long)0x690589ef3f3a46c0ULL,-205,(long long)0x74ac11f8e95e1a2cULL,(long long)0xed310369faaa7306ULL,(long long)0x293e67cdbcd65df6ULL,-185,(long long)0x8f9a57ac2774bef8ULL,(long long)0xe5ab614f7d921d82ULL,-91,(long long)0x6a53fbdc3056aabcULL,-225,-97,-122,174,(long long)0xc30f9b73a5f9238cULL,245,(long long)0x9b862d80836b5599ULL,(long long)0xf8b5be42e9b4a2d2ULL,70,145,(long long)0x11c7f159815471b0ULL,(long long)0xcfd23546befc1ac1ULL,(long long)0x1c07e16c855f7de7ULL,(long long)0xb4162060374fda17ULL,(long long)0x5c3f8823dd359211ULL,(long long)0x17ecb40d36c7c40ULL,(long long)0xe25d44c35afd18e5ULL,(long long)0xfd1e9a6c1e9bde23ULL,298,(long long)0x1d214a2e09e8967eULL,(long long)0xa19d032b50f81d62ULL,178,202,-147,185,(long long)0x1da1d665227074afULL,179,(long long)0x51176565cda668a6ULL,(long long)0xa9eb9b96efaa6988ULL,(long long)0x857833832a10f754ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_nand_u64(v1, v2);
  v3 = ap_or_u16(v2, v2);
  v2 = ap_xor_u64(v1, v1);
  v0 = ap_mul_i8(v2, v1);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_xnor_u4(v0, v0);
  v0 = ap_add_u16(v1, v0);
  v2 = ap_or_i16(v3, v1);
  v1 = ap_xor_i32(v0, v2);
  v3 = ap_nor_u64(v1, v2);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < nlim; i0++) {
    v14 = ap_and_u4(v14, v3);
    v10 = ap_vreduce_add_vi8(v13);
    v13 = ap_shr_i8(v9, (v19) & 7);
    v21 = ap_and_i64(v14, v21);
    ;
  }
  v13 = ap_vcast_vu8_from_vi8(v19);
  for (int i5 = 0; i5 < 8; i5++) {
    v15 = ap_dot_vu8(v10, v13);
    v6 = ap_cmov_eq_i64(v15, v1, v5);
    v19 = ap_dot_vi32(v6, v4);
    v19 = ap_xnor_u64(v8, v15);
    v22 = ap_xnor_i8(v7, v21);
    v19 = (ap_word)((unsigned long long)(v16) * (unsigned long long)(v11) + 1ULL);
    ;
  }
  v18 = ap_xnor_i64(v6, v16);
  v20 = ap_and_i4(v22, v20);
  v5 = ap_vsub_vu8(v0, v12);
  v6 = v20 ^ ap_set(6, 54710);
  { long long ix = 0; for (int j = 0; j < 6; j++) { v6 = ap_xor_i64(v15, ap_ldpi_i8((char *)G, &ix, 3)); v5 = ap_xor_i64(v7, j); } }
  for (int i16 = 0; i16 < nlim; i16++) {
    ap_st_i8((char *)G + ((v17 & 15) * 8 + 1), v21);
    v17 = ap_addi_u64(v5, 127);
    v21 = ap_sub_u64(v17, v22);
    ap_st_i32((char *)G + ((v7 & 3) * 8 + 0), v4);
    v6 = (ap_word)((unsigned long long)(v21) * (unsigned long long)(v20) + 1ULL);
  }
  for (int i21 = 0; i21 < nloop; i21++) {
    v5 = ap_ld_be32((char *)G + (((v7 & 7) * 8) + 0));
    ap_st_i64((char *)G + ((v0 & 7) * 8 + 0), v18);
    v22 = ap_vadd_vu32(v1, v20);
    if ((v22 & 3) == 0) { v2 = ap_add_i64(v23, v1); } else { v23 = ap_xor_i64(v20, v23); }
    v1 = ap_mul_i4(v7, v1);
    { int c = 0; while (c < 6 && ap_and_i8(v13, v7) != 0) { v17 = ap_shr_i8(v2, 1); v21 = ap_add_i64(v2, c); c++; } }
    v16 = ap_ld_be64((char *)G + (((v8 & 7) * 8) + 0));
  }
  v12 = ap_vsub_rep_vu16(v15, v22);
  v17 = ap_vadd_vi8(v11, v2);
  v16 = ap_xor_i16(v1, v14);
  if ((v1 & 7) != 1) { v13 = ap_add_i64(v19, v19); } else { v14 = ap_xor_i64(v18, v16); }
  for (int i32 = 0; i32 < nloop; i32++) {
    ap_st_u16((char *)G + ((v0 & 3) * 8 + 6), v19);
    v8 = ap_vreduce_add_vu32(v3);
    v1 = ap_vmul_vu16(v6, v10);
    v8 = ap_ld_be64((char *)G + (((v12 & 7) * 8) + 0));
    v22 = ap_nand_i32(v13, v3);
    v6 = ap_ld_be32((char *)G + (((v19 & 7) * 8) + 0));
    v2 = (ap_word)((unsigned long long)(v9) * (unsigned long long)(v13) + 100ULL);
    v15 = ap_vsub_vi8(v12, v9);
  }
  v1 = ap_ld_u16((char *)G + ((v5 & 7) * 8 + 6));
  v20 = ap_abs_vi4(v13);
  { long long ix = 0; for (int j = 0; j < 3; j++) { v14 = ap_mul_i64(v21, ap_ldpi_u8((char *)G, &ix, 3)); v23 = ap_xor_i64(v22, j); } }
  q1[0] = v2; v12 = ap_xor_i64(q2[1], v13);
  for (int i44 = 0; i44 < nlim; i44++) {
    v17 = ap_div_u16(v13, ((v20) & 7) | 1);
    ap_st_i32((char *)G + ((v12 & 3) * 8 + 0), v20);
    v14 = ap_pack_64_32(v14, v1);
    ap_st_u32((char *)G + ((v16 & 3) * 8 + 0), v20);
    ;
  }
  v7 = ap_cmov_ge_i64(v0, v13, v10);
  v18 = ap_shl_i8(v0, (v7) & 7);
  v16 = ap_mul_u32(v22, v14);
  for (int i51 = 0; i51 < 33; i51++) {
    v19 = ap_add_i32(v17, v13);
    v6 = ap_ld_i16((char *)G + ((v21 & 7) * 8 + 0));
    v14 = ap_vreduce_max_vi32(v9);
    v21 = ap_vcast_vu16_from_vi16(v12);
    v10 = ap_sub_i8(v17, v11);
    v13 = ap_xor_i16(v3, v16);
    v14 = ap_dot_vu32(v10, v14);
    v4 = ap_nor_i8(v15, v6);
    v22 = ap_shr_u16(v22, (v21) & 7);
    ;
  }
  v1 = ap_dot_acc_vu8(v15, v16, v8);
  { long long ix = 0; for (int j = 0; j < 3; j++) { v3 = ap_mul_i64(v20, ap_ldpi_i16((char *)G, &ix, 3)); v9 = ap_xor_i64(v16, j); } }
  v14 = ap_vsub_vu16(v20, v3);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
