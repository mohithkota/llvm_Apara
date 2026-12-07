#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[14]; int nloop = 39, nlim = 12;
static const long long INIT[26] = {-207,(long long)0x918fb9d99a1df6c4ULL,106,159,(long long)0x3b95e47f9862a4d4ULL,12,(long long)0x846bc8cc85ad7cb1ULL,(long long)0x46f9615744e8f0faULL,(long long)0x737dad4b74aa0480ULL,-128,(long long)0xdac99cb88c9f7bfdULL,(long long)0xf2535ebc4b2573d8ULL,(long long)0xb6f2abe95a84de71ULL,(long long)0x7471ac51abcc9299ULL,(long long)0x764d6e1f41239152ULL,(long long)0x735466d5cf5a4d46ULL,(long long)0x327592ccdf0132baULL,-268,(long long)0x76bb98a5954db6b4ULL,(long long)0x27a15f1128cd6b1dULL,111,(long long)0x9e8e6d4e47d40e1aULL,-215,(long long)0x232764bca3286777ULL,-62,(long long)0x57cf94acbd5d2832ULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v4 = ap_xnor_i16(v8, v4);
  v4 = ap_or_i64(v6, v3);
  v9 = ap_xnor_u16(v2, v3);
  for (int i3 = 0; i3 < 8; i3++) {
    v8 = ap_and_i8(v1, v9);
    v0 = ap_cmov_ge_u4(v3, v7, v1);
    ap_st_u64((char *)G + ((v4 & 7) * 8 + 0), v2);
    v7 = ap_vsub_rep_vi16(v9, v2);
    v8 = ap_cmov_lt_i8(v9, v6, v3);
    v8 = ap_vmul_rep_vi16(v1, v6);
    v9 = ap_vsub_vu16(v1, v3);
    v7 = ap_vcast_vu16_from_vi16(v6);
  }
  v6 = ap_xnor_u8(v7, v9);
  q0[0] = v2; v3 = ap_xor_i64(q0[1], v2);
  v1 = ap_vreduce_max_vu8(v3);
  v8 = ap_xor_u4(v5, v1);
  { long long ix = 0; for (int j = 0; j < 30; j++) { v0 = ap_sub_i64(v6, ap_ldpi_u8((char *)G, &ix, 3)); v0 = ap_add_i32(v5, j); } }
  v6 = ap_vcast_vi8_from_vu8(v4);
  v7 = ap_nor_i64(v0, v3);
  v1 = ap_nand_i32(v8, v1);
  v4 = ap_abs_vu8(v8);
  { ap_u256 w = ap_ld_u256((char *)G + (v1 & 1) * 32); w[2] = v1; ap_st_u256((char *)G + (v7 & 1) * 32, w); v3 = ap_pack_64_16(w); }
  for (int i21 = 0; i21 < 12; i21++) {
    v5 = ap_shl_i16(v6, (v4) & 7);
    v8 = (ap_word)((unsigned long long)(v2) * (unsigned long long)(v3) + 100ULL);
    { long long ix = 88; v4 = ap_xor_i64(v2, ap_ldpi_u32((char *)G, &ix, -1)); v8 = ap_add_i64(v9, ix); }
    v9 = ap_vadd_vu32(v7, v5);
    v2 = ap_vreduce_max_vi8(v2);
    v9 = ap_vcast_vi16_from_vu16(v3);
    v1 = ap_cmov_ge_u8(v3, v9, v5);
    v0 = ap_xnor_i8(v3, v7);
  }
  ap_st_u8((char *)G + ((v3 & 7) * 8 + 2), v3);
  for (int i30 = 0; i30 < nloop; i30++) {
    v0 = ap_ld_be64((char *)G + (((v9 & 7) * 8) + 0));
    v9 = ap_vreduce_max_vu16(v2);
    v6 = ap_vadd_vu32(v8, v7);
    v0 = ap_nand_i32(v7, v0);
    q3[0] = v5; v5 = ap_xor_i64(q0[0], v5);
    v1 = ap_cmov_lt_i4(v9, v6, v4);
    ap_st_u128((char *)G + (v3 & 3) * 16, q2);
    v5 = ap_xnor_i8(v0, v3);
    ;
  }
  ap_st_u128((char *)G + (v1 & 3) * 16, q3);
  v4 = ap_vcast_vu16_from_vi16(v2);
  for (int i40 = 0; i40 < nloop; i40++) {
    ap_st_u64((char *)G + ((v2 & 3) * 8 + 0), v6);
    v8 = ap_shl_i64(v6, (v6) & 7);
    v8 = ap_vmul_vu32(v5, v7);
    ap_st_u128((char *)G + (v7 & 3) * 16, q2);
    v9 = ap_vreduce_max_vi32(v8);
    v9 = ap_dot_vu16(v8, v5);
    ;
  }
  v1 = ap_dot_acc_vi8(v7, v3, v5);
  v8 = ap_slice(v2, 61, 13);
  v1 = ap_ld_i8((char *)G + ((v6 & 7) * 8 + 4));
  for (int i49 = 0; i49 < nlim; i49++) {
    v9 = ap_pack_64_32(v8, v8);
    v3 = ap_vadd_vi16(v1, v2);
    v6 = ap_nand_i4(v2, v0);
    q3[1] = v1; v1 = ap_xor_i64(q0[0], v3);
    v2 = ap_nor_u64(v3, v1);
    v2 = ap_mul_u64(v1, v8);
    v4 = ap_ld_u8(H + ((v3 & 7) * 4 / 1) * 1);
    ;
  }
  v7 = ap_vreduce_max_vi4(v9);
  { long long ix = 0; for (int j = 0; j < 5; j++) { v6 = ap_sub_i64(v3, ap_ldpi_i64((char *)G, &ix, 3)); v5 = ap_xor_i64(v1, j); } }
  { long long ix = 0; for (int j = 0; j < 12; j++) { v5 = ap_xor_i64(v8, ap_ldpi_u8((char *)G, &ix, 2)); v7 = ap_add_i32(v8, j); } }
  v4 = ap_mul_i32(v5, v0);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9;
  OUT[10] = q0[0] ^ q1[1]; OUT[11] = q2[0] ^ (q3[1] >> 3); return 0; }
