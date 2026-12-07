#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[20]; int nloop = 29, nlim = 20;
static const long long INIT[32] = {(long long)0x43f3537a536fd66cULL,(long long)0xcbd73d9037debf7eULL,99,11,(long long)0x84838c441eb0348bULL,(long long)0x19b44213f380315ULL,(long long)0x75b881eadf6ad32cULL,(long long)0x76c95a7cfedb0412ULL,(long long)0x2c82ed58ab56b990ULL,(long long)0x7159f58dc539c2f8ULL,(long long)0x75b991d2ba5b7721ULL,288,(long long)0x981a4c79461d0b1ULL,(long long)0x3ca8270c12c4a1aULL,(long long)0x1105d2105fe6ff96ULL,217,-216,(long long)0x2f2a22cb068e8bbfULL,(long long)0x8ab2f9398e87fe24ULL,(long long)0x555618cd286fb34cULL,-61,(long long)0x2c8dfc2de8631cb8ULL,(long long)0xf79c728f8127ff1aULL,(long long)0x9d087680c9300d84ULL,(long long)0x75aee9c600bbe26bULL,197,-235,(long long)0x1e2ff312806aa1b0ULL,(long long)0x1253ec7ef2759797ULL,(long long)0x868c85029441a05dULL,(long long)0x9a6af03520dee6acULL,(long long)0x55ed9cf85c2275baULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_sub_i32(v2, v3);
  v1 = ap_xnor_u32(v3, v0);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_nand_i32(v1, v0);
  v2 = ap_or_i64(v2, v2);
  v1 = ap_mul_u32(v0, v3);
  v2 = ap_add_u32(v2, v3);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v7 = ap_dot_vu8(v7, v5);
  { long long ix = 120; for (int j = 0; j < 4; j++) { v6 = ap_xor_i64(v15, ap_ldpi_i64((char *)G, &ix, -2)); v2 = ap_add_i32(v0, j); } }
  for (int i2 = 0; i2 < nloop; i2++) {
    v7 = ap_shl_i8(v5, (v12) & 7);
    v6 = ap_vadd_rep_vi8(v12, v1);
    { ap_u256 w = ap_ld_u256((char *)G + (v6 & 1) * 32); w[3] = v4; ap_st_u256((char *)G + (v1 & 1) * 32, w); v1 = ap_pack_64_16(w); }
    v0 = ap_shr_u4(v11, (v4) & 7);
    v14 = ap_vadd_rep_vi8(v15, v4);
    ap_st_i32((char *)G + ((v7 & 15) * 8 + 0), v4);
    v2 = ap_addi_u32(v10, 0);
  }
  v10 = ap_mul_u8(v2, v9);
  ap_st_u8((char *)G + ((v5 & 15) * 8 + 4), v13);
  v9 = ap_dot_acc_vu8(v6, v8, v15);
  v3 = ap_vmul_rep_vi32(v9, v8);
  ap_st_u128((char *)G + (v2 & 3) * 16, q0);
  v11 = ap_vcast_vi32_from_vu32(v15);
  v14 = ap_sub_i32(v6, v9);
  for (int i16 = 0; i16 < nlim; i16++) {
    v12 = v12 ^ ap_set(5, 17762);
    v1 = ap_slice(v3, 8, 1);
    { long long ix = 32; v5 = ap_xor_i64(v6, ap_ldpi_u16((char *)G, &ix, 3)); v13 = ap_add_i64(v7, ix); }
    if ((v12 & 1) == 1) { v7 = ap_add_i64(v11, v3); } else { v10 = ap_xor_i64(v8, v1); }
    v9 = ap_vsub_vu8(v13, v13);
    v2 = ap_slice(v10, 49, 21);
    v6 = ap_vreduce_max_vi32(v15);
    v10 = ap_or_u8(v12, v13);
    ap_st_u128((char *)G + (v10 & 3) * 16, q0);
    v4 = v5 ^ ap_set(3, 29632);
  }
  { long long ix = 0; for (int j = 0; j < 15; j++) { v3 = ap_xor_i64(v13, ap_ldpi_i32((char *)G, &ix, 2)); v9 = ap_add_i32(v2, j); } }
  v14 = ap_vreduce_add_vu4(v3);
  { long long ix = 126; for (int j = 0; j < 5; j++) { v0 = ap_mul_i64(v12, ap_ldpi_i16((char *)G, &ix, -1)); v2 = ap_add_i32(v2, j); } }
  for (int i29 = 0; i29 < nlim; i29++) {
    v8 = ap_cmov_ne_u4(v1, v8, v2);
    v5 = ap_cmov_ne_i16(v6, v12, v2);
    v1 = ap_xnor_u8(v15, v12);
    v0 = (ap_word)((unsigned long long)(v2) * (unsigned long long)(v1) + 100ULL);
    v8 = v4 ^ ap_set(2, 21446);
    v5 = ap_and_u4(v0, v15);
    v1 = ap_addi_i64(v1, -305419896);
    v7 = ap_ld_u16((char *)G + ((v9 & 15) * 8 + 4));
    v10 = ap_div_u4(v4, ((v11) & 7) | 1);
    ;
  }
  for (int i38 = 0; i38 < nlim; i38++) {
    v3 = ap_vsub_rep_vi8(v13, v1);
    v9 = ap_vreduce_max_vu16(v12);
    v5 = ap_nor_u32(v8, v5);
    v5 = ap_vmul_vi32(v6, v5);
    v8 = ap_slice(v8, 58, 35);
    v0 = ap_dot_vi4(v10, v9);
    v2 = ap_pack_64_32(v8, v13);
    v5 = ap_cmov_lt_u16(v9, v10, v8);
    v12 = h1(v2, v2);
    v12 = ap_div_u64(v10, ((v15) & 7) | 1);
    ;
  }
  for (int i48 = 0; i48 < nloop; i48++) {
    v7 = ap_add_i64(v9, v12);
    v15 = ap_mul_i64(v13, v6);
    v5 = ap_ld_u8((char *)G + ((v2 & 7) * 8 + 0));
    v1 = ap_vsub_vi16(v15, v5);
    v10 = ap_vadd_vu16(v5, v5);
    v3 = h0(v9, v10);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15;
  OUT[16] = q0[0] ^ q1[1]; OUT[17] = q2[0] ^ (q3[1] >> 3); return 0; }
