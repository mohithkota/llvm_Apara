#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[20]; int nloop = 21, nlim = 3;
static const long long INIT[32] = {(long long)0x41259644903193c3ULL,168,(long long)0xbd4f49e1ae0355aeULL,170,(long long)0x229035402d79f185ULL,7,266,102,(long long)0x9d6af3dc429cbcb6ULL,(long long)0x8959d17a9d2e8847ULL,(long long)0x3fc7baaa66c65885ULL,(long long)0x7c4dc4c594144fd4ULL,(long long)0xe5f5651e39b7d55fULL,(long long)0xa60b1c95fddd7a73ULL,-142,-83,-270,-3,(long long)0xcd79979cf32e3c6cULL,-268,(long long)0x86c4e32c4178dbdeULL,(long long)0x5c1de82d59ae269dULL,(long long)0x3ece7661de3779ccULL,103,136,(long long)0x9328b8b61f00dd1ULL,(long long)0xc68a6acd16d842ecULL,-51,-151,(long long)0x5981681a8ebdb79fULL,(long long)0xf5f0057f46944a64ULL,153};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_or_u16(v0, v1);
  v1 = ap_nand_i32(v2, v0);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_nand_i16(v3, v2);
  v1 = ap_xor_i8(v2, v0);
  v1 = ap_nand_i16(v3, v2);
  v1 = ap_nor_u16(v0, v3);
  v2 = ap_xor_i32(v3, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  { long long ix = 127; for (int j = 0; j < 28; j++) { v4 = ap_mul_i64(v15, ap_ldpi_i8((char *)G, &ix, -1)); v10 = ap_xor_i64(v11, j); } }
  for (int i1 = 0; i1 < nlim; i1++) {
    { ap_u256 w = ap_ld_u256((char *)G + (v14 & 1) * 32); w[2] = v7; ap_st_u256((char *)G + (v10 & 1) * 32, w); v7 = ap_pack_64_16(w); }
    v10 = ap_pack_64_32(v11, v3);
    v5 = ap_div_i4(v6, ((v4) & 7) | 1);
    v1 = ap_cmov_ge_i64(v13, v6, v8);
    v15 = ap_nor_u32(v5, v0);
    v14 = ap_xor_i32(v14, v13);
    v5 = ap_dot_vi16(v2, v14);
    q3 = ap_ld_u128((char *)G + (v10 & 3) * 16);
    v5 = ap_ld_i16((char *)G + ((v8 & 15) * 8 + 0));
    v14 = ap_cmov_gt_u4(v8, v0, v4);
  }
  for (int i11 = 0; i11 < 16; i11++) {
    v7 = ap_ld_be64((char *)G + (((v11 & 7) * 8) + 0));
    v0 = ap_pack_64_32(v1, v15);
    v12 = ap_vreduce_max_vu32(v3);
    v2 = ap_div_i8(v9, ((v9) & 7) | 1);
    v6 = v7 ^ ap_set(2, 56652);
    v12 = ap_nand_i64(v10, v1);
    ;
  }
  { long long ix = 0; for (int j = 0; j < 26; j++) { v7 = ap_xor_i64(v1, ap_ldpi_u8((char *)G, &ix, 2)); v15 = ap_xor_i64(v12, j); } }
  v1 = ap_dot_vi8(v9, v13);
  { long long ix = 0; for (int j = 0; j < 30; j++) { v11 = ap_sub_i64(v8, ap_ldpi_i32((char *)G, &ix, 1)); v1 = ap_xor_i64(v4, j); } }
  v14 = ap_xnor_u8(v2, v13);
  v10 = (ap_word)((unsigned long long)(v5) * (unsigned long long)(v4) + 1ULL);
  v8 = ap_xnor_i8(v0, v4);
  v12 = ap_shl_i64(v3, (v4) & 7);
  for (int i24 = 0; i24 < nlim; i24++) {
    v9 = ap_nand_u64(v7, v8);
    v9 = ap_vadd_rep_vu8(v1, v6);
    v5 = ap_vreduce_add_vu8(v4);
    v10 = ap_div_i16(v3, ((v11) & 7) | 1);
    v1 = ap_ld_u8((char *)G + ((v15 & 7) * 8 + 6));
    v11 = ap_div_u16(v0, ((v8) & 7) | 1);
  }
  for (int i30 = 0; i30 < nloop; i30++) {
    v0 = ap_vmul_rep_vi8(v15, v12);
    v7 = ap_nor_i4(v14, v1);
    v3 = ap_vreduce_min_vi8(v13);
    v1 = ap_abs_vi8(v15);
    v2 = ap_ld_i16((char *)G + ((v8 & 7) * 8 + 4));
  }
  for (int i35 = 0; i35 < 33; i35++) {
    v1 = ap_vmul_rep_vi32(v4, v0);
    v14 = ap_vreduce_min_vu4(v4);
    v14 = ap_xor_i64(v5, v8);
    v12 = ap_dot_vi32(v9, v9);
    v13 = ap_vadd_vu16(v2, v11);
    v7 = ap_slice(v2, 35, 35);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15;
  OUT[16] = q0[0] ^ q1[1]; OUT[17] = q2[0] ^ (q3[1] >> 3); return 0; }
