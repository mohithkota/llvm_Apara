#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[20]; int nloop = 39, nlim = 30;
static const long long INIT[32] = {(long long)0xa05492ef6df985daULL,168,169,(long long)0x2b1d2bc47a2af0b1ULL,(long long)0x52f7442acd8c8422ULL,-179,70,(long long)0xf6a38ce06567fd86ULL,(long long)0x2ca36daef885d22fULL,184,127,-93,(long long)0x1a2401fa7d228467ULL,(long long)0xbe215e34a6e96faULL,(long long)0x89ea8ea4b352efe2ULL,176,-199,58,(long long)0xbc3b854e95eba6a3ULL,(long long)0xec0858925c222f88ULL,202,(long long)0x7cd7625d0465fa26ULL,(long long)0x353b61f6a25f02caULL,-83,(long long)0x1fde24ee4ed4638ULL,(long long)0x7a636eda473be423ULL,-273,-245,(long long)0x428e9f9168d8f091ULL,-214,(long long)0x75853337cbb06bdaULL,-286};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_mul_i32(v2, v0);
  v1 = ap_nor_u8(v3, v0);
  v3 = ap_mul_i32(v2, v3);
  v2 = ap_mul_u64(v0, v2);
  v2 = ap_nand_i32(v2, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  { long long ix = 0; for (int j = 0; j < 25; j++) { v14 = ap_mul_i64(v1, ap_ldpi_i32((char *)G, &ix, 1)); v0 = ap_add_i32(v10, j); } }
  for (int i1 = 0; i1 < 33; i1++) {
    v15 = ap_ld_i32((char *)G + ((v6 & 15) * 8 + 0));
    v5 = ap_dot_acc_vi32(v3, v14, v6);
    v0 = ap_nand_i8(v14, v1);
    ap_st_i16((char *)G + ((v3 & 7) * 8 + 4), v5);
  }
  v13 = ap_ld_i32((char *)G + ((v14 & 7) * 8 + 0));
  v0 = ap_nor_i8(v9, v1);
  for (int i7 = 0; i7 < nlim; i7++) {
    v0 = ap_shr_u16(v12, (v6) & 7);
    q2 = ap_ld_u128((char *)G + (v2 & 3) * 16);
    v3 = ap_addi_i16(v5, 127);
    v1 = ap_addi_u8(v11, 128);
    v8 = ap_slice(v15, 30, 19);
    v11 = ap_vadd_vi16(v1, v4);
    v7 = ap_dot_acc_vi32(v13, v6, v4);
    v9 = ap_cmov_eq_i64(v5, v8, v3);
    ;
  }
  for (int i15 = 0; i15 < nlim; i15++) {
    ap_st_u64((char *)G + ((v8 & 7) * 8 + 0), v5);
    v15 = ap_add_u8(v9, v5);
    v3 = ap_addi_u8(v5, -1);
    v5 = ap_slice(v12, 49, 32);
    v15 = ap_div_i64(v4, ((v14) & 7) | 1);
    v15 = ap_div_u4(v1, ((v14) & 7) | 1);
    v13 = ap_abs_vi4(v5);
    ap_st_i32((char *)G + ((v9 & 7) * 8 + 0), v15);
    v15 = ap_cmov_le_u16(v6, v3, v9);
  }
  { long long ix = 124; for (int j = 0; j < 24; j++) { v10 = ap_xor_i64(v0, ap_ldpi_i32((char *)G, &ix, -1)); v0 = ap_xor_i64(v2, j); } }
  v5 = v10 ^ ap_set(1, 63120);
  ap_st_u128((char *)G + (v3 & 3) * 16, q2);
  ap_st_u64((char *)G + ((v4 & 3) * 8 + 0), v13);
  v11 = ap_cmov_ge_i64(v14, v12, v15);
  ap_st_u128((char *)G + (v11 & 3) * 16, q2);
  for (int i30 = 0; i30 < nlim; i30++) {
    v0 = v11 ^ ap_set(4, 6432);
    v0 = ap_pack_64_32(v7, v4);
    v14 = ap_vmul_rep_vi16(v7, v8);
    ap_st_i16((char *)G + ((v1 & 3) * 8 + 4), v5);
    v15 = ap_addi_u64(v1, 32767);
  }
  v15 = ap_slice(v6, 13, 5);
  for (int i36 = 0; i36 < nlim; i36++) {
    v2 = ap_ld_u32((char *)G + ((v0 & 3) * 8 + 0));
    v6 = ap_div_u4(v9, ((v0) & 7) | 1);
    v4 = ap_div_i64(v3, ((v8) & 7) | 1);
    ap_st_i16((char *)G + ((v15 & 15) * 8 + 6), v1);
    ;
  }
  for (int i40 = 0; i40 < 8; i40++) {
    v13 = ap_addi_u32(v15, 5);
    v3 = ap_dot_acc_vi4(v8, v15, v0);
    v11 = (ap_word)((unsigned long long)(v9) * (unsigned long long)(v1) + 305419896ULL);
    v8 = ap_sub_u64(v13, v10);
    v1 = ap_slice(v7, 21, 7);
    v9 = ap_shr_i16(v7, (v15) & 7);
    v10 = v8 ^ ap_set(0, 34647);
  }
  v9 = ap_shl_i64(v2, (v8) & 7);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15;
  OUT[16] = q0[0] ^ q1[1]; OUT[17] = q2[0] ^ (q3[1] >> 3); return 0; }
