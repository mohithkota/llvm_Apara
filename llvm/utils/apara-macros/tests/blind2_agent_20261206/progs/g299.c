#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[20]; int nloop = 21, nlim = 0;
static const long long INIT[32] = {(long long)0xc654fff7857b3ef3ULL,16,-251,(long long)0xbb88cef9e84fd0c2ULL,(long long)0x578c3305a96f1cdcULL,126,(long long)0x5169a75dfadd9fe8ULL,-46,111,-97,70,-255,-164,-128,(long long)0xbc158fa0cec71375ULL,(long long)0x7ebb014ec23bd18bULL,(long long)0xa40bf34b1087dd15ULL,(long long)0x6f62af7692b12135ULL,(long long)0x35c0234edd806407ULL,(long long)0x24354ea247024d9dULL,222,269,-299,(long long)0x959ca439ff57ad4ULL,60,(long long)0xa59b1ff687e1e128ULL,(long long)0x281e0efa2f208abULL,198,-115,-247,(long long)0x3d990f6c4ff25de8ULL,-147};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_or_i4(v1, v3);
  v2 = ap_nand_u64(v2, v2);
  v3 = ap_xor_i32(v2, v3);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_mul_i4(v0, v3);
  v2 = ap_nand_u16(v2, v2);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  q0[1] = v3; v13 = ap_xor_i64(q2[0], v9);
  v7 = ap_div_i16(v15, ((v11) & 7) | 1);
  v13 = ap_cmov_gt_i16(v0, v12, v1);
  { long long ix = 0; for (int j = 0; j < 10; j++) { v12 = ap_mul_i64(v8, ap_ldpi_i32((char *)G, &ix, 3)); v13 = ap_add_i32(v10, j); } }
  v9 = ap_shl_i64(v8, (v1) & 7);
  v0 = ap_add_i8(v6, v14);
  v13 = ap_div_i8(v15, ((v5) & 7) | 1);
  v15 = ap_and_u64(v10, v9);
  q3 = ap_ld_u128((char *)G + (v2 & 3) * 16);
  v11 = ap_cmov_lt_i16(v8, v8, v1);
  v3 = ap_vsub_rep_vu32(v5, v9);
  v9 = ap_div_u32(v10, ((v13) & 7) | 1);
  { long long ix = 0; for (int j = 0; j < 15; j++) { v0 = ap_add_i64(v1, ap_ldpi_i64((char *)G, &ix, 1)); v0 = ap_xor_i64(v2, j); } }
  v7 = (ap_word)((unsigned long long)(v11) * (unsigned long long)(v11) + 65535ULL);
  for (int i14 = 0; i14 < nloop; i14++) {
    v8 = ap_dot_vu8(v0, v12);
    v12 = ap_vmul_vu8(v2, v9);
    v6 = v15 ^ ap_set(0, 55989);
    v14 = ap_nor_i32(v4, v2);
    v3 = ap_pack_64_32(v4, v8);
  }
  v13 = ap_nor_i4(v14, v6);
  v15 = ap_xnor_i8(v2, v10);
  for (int i21 = 0; i21 < nloop; i21++) {
    v9 = v12 ^ ap_set(6, 22635);
    v1 = ap_abs_vi4(v14);
    v14 = ap_slice(v5, 52, 52);
    v8 = ap_nand_u32(v8, v8);
    v14 = ap_nand_i4(v13, v7);
    v11 = ap_pack_64_32(v13, v14);
    v14 = ap_shr_u4(v10, (v1) & 7);
    v3 = ap_and_u64(v1, v15);
    v8 = ap_sub_u16(v13, v0);
    v9 = ap_or_u64(v14, v10);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15;
  OUT[16] = q0[0] ^ q1[1]; OUT[17] = q2[0] ^ (q3[1] >> 3); return 0; }
