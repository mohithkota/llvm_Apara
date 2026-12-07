#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[20]; int nloop = 31, nlim = 5;
static const long long INIT[32] = {(long long)0xc0b7a38a273ebb20ULL,(long long)0x28ab3cd1905c5396ULL,(long long)0xcad52ded410f5ecaULL,(long long)0xbb2c383beddcb50dULL,153,(long long)0xdbcaf9533622ea5fULL,(long long)0x18677a24ed343b58ULL,(long long)0xd331ccc0cc698a3ULL,(long long)0x57126e10cccc645bULL,(long long)0x156d7db5b163ebc6ULL,(long long)0x4658fde7e195f532ULL,(long long)0x7495a789556b697fULL,(long long)0x2e4ec15cb74e364ULL,(long long)0x7d8adc4dacb8ba14ULL,270,(long long)0x647fe13e7945f8f0ULL,230,-172,(long long)0x98e6ed28d6bd87cfULL,(long long)0xb5bef471a12b7e9eULL,-11,-253,202,(long long)0xafdea7e7c4b3b901ULL,51,(long long)0x2e7c5fb0741709d6ULL,286,252,-206,182,-192,24};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_xor_u16(v3, v0);
  v3 = ap_and_u4(v1, v3);
  v1 = ap_and_i64(v1, v3);
  v3 = ap_and_i16(v0, v0);
  v1 = ap_nand_i32(v2, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v5 = ap_or_u8(v8, v14);
  for (int i1 = 0; i1 < nloop; i1++) {
    v15 = (ap_word)((unsigned long long)(v4) * (unsigned long long)(v4) + 65535ULL);
    v7 = ap_ld_i8((char *)G + ((v0 & 3) * 8 + 3));
    v4 = ap_and_u32(v8, v6);
    v10 = ap_ld_i8((char *)G + ((v0 & 15) * 8 + 5));
    ;
  }
  v6 = ap_ld_u8((char *)G + ((v9 & 7) * 8 + 7));
  v2 = ap_or_i8(v3, v4);
  v0 = ap_div_i8(v8, ((v0) & 7) | 1);
  v9 = ap_or_i4(v10, v15);
  for (int i9 = 0; i9 < nloop; i9++) {
    v7 = ap_nand_u64(v11, v8);
    v2 = ap_ld_be32((char *)G + (((v2 & 7) * 8) + 0));
    v2 = ap_cmov_eq_u4(v11, v13, v10);
    v12 = v8 ^ ap_set(4, 49574);
    v15 = ap_or_i64(v12, v10);
    v10 = ap_and_i8(v15, v11);
    ;
  }
  v6 = ap_div_i16(v8, ((v3) & 7) | 1);
  for (int i16 = 0; i16 < nlim; i16++) {
    v7 = ap_vcast_vu16_from_vi16(v7);
    v6 = ap_vmul_rep_vi32(v1, v6);
    v13 = ap_vmul_vi8(v6, v9);
    v4 = ap_vreduce_add_vi4(v2);
    v2 = ap_nand_i4(v6, v8);
    v13 = ap_ld_i32((char *)G + ((v9 & 3) * 8 + 4));
    v6 = ap_div_u64(v6, ((v2) & 7) | 1);
    v3 = ap_pack_64_32(v2, v2);
    v8 = ap_vcast_vu16_from_vi16(v7);
    v3 = ap_add_u64(v12, v6);
  }
  v9 = ap_abs_vi4(v15);
  for (int i27 = 0; i27 < nloop; i27++) {
    v15 = ap_nor_i32(v2, v14);
    v2 = ap_dot_acc_vi32(v15, v5, v5);
    v15 = ap_cmov_eq_u8(v5, v10, v1);
    v2 = ap_cmov_lt_i64(v11, v9, v12);
    ;
  }
  v11 = ap_vreduce_add_vi32(v9);
  { long long ix = 0; for (int j = 0; j < 29; j++) { v6 = ap_mul_i64(v11, ap_ldpi_u32((char *)G, &ix, 1)); v6 = ap_xor_i64(v4, j); } }
  v13 = ap_nand_u4(v5, v9);
  { long long ix = 124; for (int j = 0; j < 3; j++) { v8 = ap_xor_i64(v13, ap_ldpi_u32((char *)G, &ix, -2)); v6 = ap_xor_i64(v1, j); } }
  v14 = ap_slice(v3, 55, 41);
  { long long ix = 0; for (int j = 0; j < 30; j++) { v13 = ap_sub_i64(v3, ap_ldpi_u16((char *)G, &ix, 1)); v7 = ap_xor_i64(v10, j); } }
  for (int i37 = 0; i37 < 16; i37++) {
    v2 = ap_ld_i32((char *)G + ((v13 & 3) * 8 + 4));
    v11 = ap_abs_vu16(v10);
    v6 = ap_xnor_u32(v4, v12);
    v7 = ap_xor_i64(v14, H[(v9 & 31)]);
    v15 = ap_pack_64_32(v8, v4);
    v14 = ap_vreduce_min_vi32(v6);
    v11 = ap_nand_i4(v6, v5);
    q3 = ap_ld_u128((char *)G + (v7 & 3) * 16);
    v8 = ap_abs_vi4(v9);
    v1 = ap_div_i4(v0, ((v8) & 7) | 1);
    ;
  }
  for (int i47 = 0; i47 < nlim; i47++) {
    v5 = ap_abs_vi16(v0);
    v7 = ap_nand_i64(v7, v9);
    q2[0] = v7; v11 = ap_xor_i64(q3[1], v15);
    v10 = ap_ld_be32((char *)G + (((v14 & 7) * 8) + 0));
    v11 = ap_mul_i8(v12, v1);
    v0 = ap_xor_u4(v2, v5);
    v3 = ap_ld_i16(H + ((v7 & 7) * 4 / 2) * 2);
    if ((v12 & 3) == 1) { v12 = ap_add_i64(v14, v1); } else { v3 = ap_xor_i64(v13, v3); }
  }
  v12 = ap_dot_acc_vu8(v12, v14, v4);
  for (int i56 = 0; i56 < 8; i56++) {
    v8 = (ap_word)((unsigned long long)(v10) * (unsigned long long)(v6) + 100ULL);
    v11 = ap_cmov_eq_u8(v6, v14, v10);
    v10 = ap_and_i32(v8, v12);
    v1 = v6 ^ ap_set(1, 21625);
    v9 = ap_vreduce_max_vu32(v12);
    v10 = h0(v14, v15);
    v8 = ap_nor_i32(v9, v9);
    ;
  }
  v7 = ap_or_u4(v8, v8);
  v15 = ap_div_i4(v5, ((v4) & 7) | 1);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15;
  OUT[16] = q0[0] ^ q1[1]; OUT[17] = q2[0] ^ (q3[1] >> 3); return 0; }
