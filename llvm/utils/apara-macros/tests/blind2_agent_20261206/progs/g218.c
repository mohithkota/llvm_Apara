#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[20]; int nloop = 15, nlim = 38;
static const long long INIT[32] = {(long long)0xdafd328834b740c5ULL,-250,(long long)0x597c7dbad8f6b9a7ULL,(long long)0x549112c35abedf01ULL,(long long)0xa18bfb4c3cb19ed4ULL,(long long)0x764dbc39ab49405fULL,(long long)0x3f94f05ea1be1871ULL,210,(long long)0x24678be1b89f1448ULL,(long long)0x1208fff77658612bULL,(long long)0xa8627fbb76084314ULL,(long long)0x1e1e85e4ea26beecULL,(long long)0x74c6f454dc591d5aULL,(long long)0x8639801db445fd0ULL,-28,(long long)0xd108d09a272d0b20ULL,(long long)0x97bf145331be09ffULL,143,(long long)0x2e3ed2a964d32cf3ULL,-177,(long long)0xd4d402431ceba49eULL,-88,(long long)0x97314d05294bea9fULL,(long long)0x7d20e0cdc445736aULL,(long long)0x414110f95d324852ULL,13,(long long)0x15eb048d069bccdcULL,-131,11,(long long)0x29b52f017effd6bdULL,-163,(long long)0x4d08f55400b54cdfULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  { long long ix = 126; for (int j = 0; j < 15; j++) { v7 = ap_add_i64(v1, ap_ldpi_i16((char *)G, &ix, -2)); v15 = ap_add_i32(v1, j); } }
  { long long ix = 120; for (int j = 0; j < 15; j++) { v10 = ap_add_i64(v15, ap_ldpi_i64((char *)G, &ix, -1)); v2 = ap_xor_i64(v8, j); } }
  v8 = v7 ^ ap_set(3, 24248);
  v10 = ap_cmov_eq_i32(v0, v9, v6);
  { ap_u256 w = ap_ld_u256((char *)G + (v6 & 1) * 32); w[3] = v15; ap_st_u256((char *)G + (v13 & 1) * 32, w); v3 = ap_pack_64_16(w); }
  for (int i5 = 0; i5 < nlim; i5++) {
    v15 = v7 ^ ap_set(3, 53809);
    if ((v5 & 1) == 0) { v13 = ap_add_i64(v12, v14); } else { v12 = ap_xor_i64(v7, v8); }
    v3 = ap_dot_acc_vi32(v10, v15, v5);
    v7 = ap_vcast_vi32_from_vu32(v10);
    v13 = ap_vcast_vu8_from_vi8(v4);
    v5 = ap_mul_i16(v13, v13);
    v10 = ap_cmov_eq_u8(v11, v8, v9);
    v10 = ap_ld_i32((char *)G + ((v14 & 3) * 8 + 0));
  }
  for (int i13 = 0; i13 < nlim; i13++) {
    v10 = ap_addi_i16(v14, 1);
    { ap_u256 w = ap_ld_u256((char *)G + (v14 & 1) * 32); w[3] = v15; ap_st_u256((char *)G + (v6 & 1) * 32, w); v11 = ap_pack_64_16(w); }
    { ap_u256 w = ap_ld_u256((char *)G + (v13 & 1) * 32); w[0] = v8; ap_st_u256((char *)G + (v6 & 1) * 32, w); v12 = ap_pack_64_16(w); }
    v9 = ap_shr_u64(v3, (v14) & 7);
    v10 = ap_or_u64(v2, v5);
    v4 = ap_vadd_vi16(v15, v6);
    v10 = ap_div_i64(v6, ((v10) & 7) | 1);
    v12 = ap_add_u8(v4, v1);
    ;
  }
  for (int i21 = 0; i21 < 8; i21++) {
    v14 = ap_xor_i32(v10, v15);
    v1 = ap_nor_i64(v15, v6);
    v1 = ap_vreduce_add_vu16(v15);
    v15 = ap_and_u16(v1, v11);
    ;
  }
  { long long ix = 120; v8 = ap_xor_i64(v7, ap_ldpi_i16((char *)G, &ix, -2)); v9 = ap_add_i64(v7, ix); }
  for (int i26 = 0; i26 < 33; i26++) {
    q3 = ap_ld_u128((char *)G + (v1 & 3) * 16);
    v0 = ap_vsub_rep_vi16(v0, v1);
    ap_st_i64((char *)G + ((v4 & 7) * 8 + 0), v11);
    if ((v1 & 15) == 1) { v2 = ap_add_i64(v2, v11); } else { v9 = ap_xor_i64(v5, v9); }
    v9 = ap_slice(v8, 3, 2);
    ;
  }
  v7 = ap_add_u8(v12, v2);
  v15 = ap_shr_i4(v9, (v4) & 7);
  v10 = ap_vcast_vu32_from_vi32(v10);
  v12 = ap_nand_u4(v3, v8);
  for (int i35 = 0; i35 < 16; i35++) {
    v1 = ap_vmul_vi32(v8, v15);
    v11 = ap_vreduce_add_vi8(v7);
    v3 = ap_shr_u32(v13, (v10) & 7);
    v14 = ap_slice(v7, 3, 2);
    ;
  }
  for (int i39 = 0; i39 < nloop; i39++) {
    v6 = ap_vreduce_add_vu4(v14);
    v11 = v11 ^ ap_set(6, 26598);
    v8 = ap_mul_i32(v15, v3);
    v7 = ap_cmov_eq_i8(v12, v13, v10);
    v6 = ap_cmov_ne_u8(v7, v5, v0);
  }
  v2 = ap_vadd_vi8(v3, v14);
  v14 = ap_dot_acc_vu16(v5, v2, v5);
  { long long ix = 0; for (int j = 0; j < 19; j++) { v15 = ap_add_i64(v4, ap_ldpi_i16((char *)G, &ix, 3)); v4 = ap_add_i32(v8, j); } }
  v12 = ap_cmov_ne_u32(v10, v1, v10);
  ap_st_u8((char *)G + ((v5 & 7) * 8 + 7), v7);
  for (int i49 = 0; i49 < 16; i49++) {
    ap_st_u64((char *)G + ((v10 & 7) * 8 + 0), v9);
    v0 = ap_sub_u16(v12, v13);
    v8 = ap_nor_i64(v0, v8);
    v0 = ap_cmov_lt_i16(v6, v1, v15);
    ap_st_i64((char *)G + ((v1 & 7) * 8 + 0), v15);
    v6 = ap_vreduce_add_vi8(v10);
    v14 = ap_vreduce_add_vi8(v4);
    v0 = ap_cmov_lt_u16(v15, v15, v0);
    v1 = ap_ld_u32((char *)G + ((v3 & 3) * 8 + 0));
    v10 = ap_vadd_rep_vu8(v2, v14);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15;
  OUT[16] = q0[0] ^ q1[1]; OUT[17] = q2[0] ^ (q3[1] >> 3); return 0; }
