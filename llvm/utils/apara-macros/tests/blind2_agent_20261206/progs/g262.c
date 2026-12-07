#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[20]; int nloop = 35, nlim = 29;
static const long long INIT[32] = {(long long)0x557c1d5fd93f0f5fULL,-294,300,125,(long long)0xfe4143c3510bb085ULL,(long long)0x9115ecd3328aa63dULL,26,(long long)0x5fc0426bb9d5539ULL,144,-297,-2,152,(long long)0xf11e99b8986ff6ccULL,(long long)0x8c7a7a4e4ddb9b34ULL,(long long)0x3810232bdbd7c1ffULL,0,(long long)0x99476a0926c0a58bULL,(long long)0x26f37508df614fe9ULL,(long long)0x632420147a931888ULL,-18,(long long)0x7b861930b76e9d80ULL,(long long)0xd5e4187017983368ULL,288,-243,(long long)0x35b9b4b4632b35f2ULL,-84,(long long)0xbb483f69737008fcULL,273,(long long)0x6187d41e02f68d6dULL,193,(long long)0x68c2a6672d3c274dULL,84};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_nand_i4(v2, v0);
  v2 = ap_mul_i64(v3, v2);
  v0 = ap_sub_i16(v0, v2);
  v1 = ap_mul_i4(v1, v1);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_nor_i4(v0, v2);
  v2 = ap_xor_i64(v3, v2);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < nlim; i0++) {
    v4 = ap_ld_i64((char *)G + ((v3 & 7) * 8 + 0));
    v0 = ap_and_u16(v8, v10);
    v7 = ap_sub_u8(v15, v2);
    v11 = ap_add_i32(v11, v7);
    v10 = ap_vadd_vi8(v13, v2);
    v10 = ap_addi_u8(v9, 0);
    ;
  }
  v11 = ap_ld_be32((char *)G + (((v14 & 7) * 8) + 0));
  v0 = ap_ld_i64((char *)G + ((v13 & 3) * 8 + 0));
  for (int i8 = 0; i8 < nlim; i8++) {
    v10 = ap_ld_u64((char *)G + ((v14 & 3) * 8 + 0));
    v1 = ap_div_i64(v8, ((v5) & 7) | 1);
    v4 = ap_xor_i64(v13, v5);
    v0 = ap_vsub_vu32(v9, v7);
    v1 = ap_vcast_vu8_from_vi8(v2);
    v2 = ap_ld_u64((char *)G + ((v3 & 3) * 8 + 0));
    v13 = ap_vreduce_min_vu8(v4);
    v12 = ap_and_u8(v9, v5);
    v9 = (ap_word)((unsigned long long)(v7) * (unsigned long long)(v1) + 305419896ULL);
    v4 = ap_ld_i8((char *)G + ((v9 & 3) * 8 + 0));
    ;
  }
  q0[1] = v8; v0 = ap_xor_i64(q2[1], v2);
  v3 = ap_ld_i16((char *)G + ((v0 & 15) * 8 + 2));
  ap_st_i32((char *)G + ((v0 & 3) * 8 + 4), v10);
  v13 = ap_vreduce_min_vi4(v3);
  for (int i22 = 0; i22 < nlim; i22++) {
    v9 = ap_ld_be32((char *)G + (((v0 & 7) * 8) + 0));
    v6 = ap_shl_i8(v2, (v8) & 7);
    v7 = ap_addi_u4(v11, 32767);
    v11 = ap_ld_u16(H + ((v10 & 7) * 4 / 2) * 2);
    ;
  }
  v10 = ap_vadd_vu32(v14, v7);
  v2 = ap_vcast_vu8_from_vi8(v11);
  ap_st_u8((char *)G + ((v1 & 15) * 8 + 6), v11);
  { long long ix = 0; for (int j = 0; j < 5; j++) { v4 = ap_sub_i64(v9, ap_ldpi_i64((char *)G, &ix, 3)); v13 = ap_xor_i64(v0, j); } }
  { long long ix = 120; for (int j = 0; j < 15; j++) { v14 = ap_mul_i64(v15, ap_ldpi_i64((char *)G, &ix, -1)); v4 = ap_add_i32(v3, j); } }
  { long long ix = 0; for (int j = 0; j < 27; j++) { v11 = ap_sub_i64(v8, ap_ldpi_i32((char *)G, &ix, 1)); v12 = ap_add_i32(v4, j); } }
  v10 = ap_mul_u64(v1, v9);
  { long long ix = 0; for (int j = 0; j < 10; j++) { v2 = ap_xor_i64(v7, ap_ldpi_i8((char *)G, &ix, 1)); v14 = ap_xor_i64(v13, j); } }
  for (int i34 = 0; i34 < nlim; i34++) {
    v14 = ap_ld_u64((char *)G + ((v11 & 15) * 8 + 0));
    v9 = ap_cmov_ge_i16(v4, v15, v0);
    ap_st_u64((char *)G + ((v14 & 15) * 8 + 0), v10);
    v13 = h0(v12, v0);
    v14 = ap_dot_acc_vu32(v9, v12, v11);
    v11 = ap_nand_i8(v6, v7);
    v14 = v0 ^ ap_set(2, 45744);
    v11 = ap_vreduce_min_vi32(v12);
    v2 = (ap_word)((unsigned long long)(v1) * (unsigned long long)(v9) + 1ULL);
    { ap_u256 w = ap_ld_u256((char *)G + (v7 & 1) * 32); w[0] = v3; ap_st_u256((char *)G + (v5 & 1) * 32, w); v15 = ap_pack_64_16(w); }
    ;
  }
  for (int i44 = 0; i44 < nlim; i44++) {
    v13 = ap_vreduce_min_vi32(v8);
    v10 = ap_sub_i4(v2, v2);
    v3 = ap_div_u32(v0, ((v4) & 7) | 1);
    v5 = (ap_word)((unsigned long long)(v0) * (unsigned long long)(v0) + 5ULL);
    v9 = ap_addi_i32(v12, 100);
    v12 = ap_nor_u16(v1, v4);
    v3 = ap_shr_i4(v4, (v13) & 7);
    v14 = ap_dot_vi8(v0, v8);
    v6 = (ap_word)((unsigned long long)(v11) * (unsigned long long)(v8) + 255ULL);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15;
  OUT[16] = q0[0] ^ q1[1]; OUT[17] = q2[0] ^ (q3[1] >> 3); return 0; }
