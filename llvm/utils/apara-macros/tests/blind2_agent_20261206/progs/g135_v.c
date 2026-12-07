#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[20]; int nloop = 26, nlim = 31;
static volatile const long long INIT[32] = {(long long)0x1ee49a7cb4b011b3ULL,(long long)0x97e16ecb02fd53adULL,82,69,(long long)0x4595413e4efff863ULL,(long long)0xeee26ef5d860cf35ULL,-37,(long long)0x48766b06314becfeULL,(long long)0x85c5316cfd29d5f7ULL,-219,(long long)0xc2f1c388b8100385ULL,(long long)0x13b40e7357b3a799ULL,(long long)0xf8507450d80aab58ULL,-72,-115,98,(long long)0xb7fb9e750d46c20cULL,134,13,(long long)0xbc8f915d3d5625c3ULL,(long long)0x3db8e34afdc1b840ULL,(long long)0x267368d3869a8ce0ULL,37,(long long)0x497e0ee62ea4fc94ULL,-108,-121,(long long)0x7e496a4c08688629ULL,(long long)0xa8385faa1f4c9b05ULL,(long long)0x3bb0d655842d86d5ULL,(long long)0x735629687257a27aULL,(long long)0x970841ea27bff793ULL,(long long)0x653ae373a9ff5fdfULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_and_u16(v1, v1);
  v3 = ap_mul_u32(v0, v3);
  v0 = ap_sub_u8(v0, v2);
  v3 = ap_and_u64(v0, v2);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_xor_i32(v1, v3);
  v3 = ap_xnor_u8(v1, v0);
  v2 = ap_nor_u16(v2, v0);
  v0 = ap_xnor_u64(v2, v2);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v9 = ap_vadd_rep_vu8(v9, v10);
  v11 = ap_vsub_rep_vu32(v5, v5);
  v4 = ap_and_i8(v15, v0);
  v7 = ap_xor_i64(v14, v8);
  v5 = ap_and_i32(v6, v1);
  v6 = ap_slice(v13, 35, 26);
  v8 = ap_addi_u16(v0, -32768);
  v1 = ap_addi_u8(v7, 65535);
  for (int i8 = 0; i8 < 33; i8++) {
    v11 = ap_abs_vu32(v0);
    v12 = ap_dot_vu4(v8, v5);
    v8 = ap_dot_acc_vi4(v14, v8, v13);
    v9 = ap_dot_vi32(v8, v0);
    v10 = ap_dot_vi8(v12, v2);
    v11 = ap_vreduce_add_vu8(v5);
  }
  if ((v8 & 7) == 0) { v10 = ap_add_i64(v11, v15); } else { v3 = ap_xor_i64(v8, v5); }
  v12 = ap_dot_vu32(v4, v14);
  { long long ix = 0; for (int j = 0; j < 22; j++) { v9 = ap_sub_i64(v13, ap_ldpi_u8((char *)G, &ix, 2)); v10 = ap_add_i32(v10, j); } }
  ap_st_i32((char *)G + ((v12 & 15) * 8 + 4), v1);
  for (int i18 = 0; i18 < 16; i18++) {
    v8 = ap_and_i64(v13, v3);
    v11 = ap_addi_i4(v1, 128);
    ap_st_u128((char *)G + (v12 & 3) * 16, q3);
    v5 = ap_or_i16(v5, v2);
    v4 = ap_mul_i8(v14, v6);
    q0 = ap_ld_u128((char *)G + (v11 & 3) * 16);
    v7 = ap_cmov_eq_u16(v13, v2, v9);
    ap_st_i32((char *)G + ((v12 & 3) * 8 + 4), v1);
    v5 = ap_and_u16(v10, v13);
    ;
  }
  v6 = ap_or_i8(v2, v5);
  v13 = ap_vcast_vi32_from_vu32(v7);
  q1 = ap_ld_u128((char *)G + (v12 & 3) * 16);
  { long long ix = 0; for (int j = 0; j < 20; j++) { v4 = ap_mul_i64(v4, ap_ldpi_u16((char *)G, &ix, 3)); v8 = ap_xor_i64(v13, j); } }
  { long long ix = 124; for (int j = 0; j < 10; j++) { v11 = ap_add_i64(v2, ap_ldpi_i32((char *)G, &ix, -3)); v4 = ap_add_i32(v2, j); } }
  v6 = ap_cmov_gt_i64(v13, v1, v4);
  { long long ix = 126; for (int j = 0; j < 4; j++) { v13 = ap_mul_i64(v10, ap_ldpi_u16((char *)G, &ix, -2)); v15 = ap_add_i32(v8, j); } }
  v12 = ap_dot_vu4(v5, v9);
  v12 = ap_vmul_vu32(v6, v6);
  for (int i36 = 0; i36 < nlim; i36++) {
    v14 = ap_ld_u64((char *)G + ((v2 & 7) * 8 + 0));
    v13 = ap_vcast_vi16_from_vu16(v0);
    v3 = ap_sub_i32(v9, v10);
    v12 = ap_shl_i4(v9, (v12) & 7);
    v2 = ap_vreduce_min_vu32(v9);
    v0 = ap_sub_i8(v11, v2);
    v14 = ap_vreduce_min_vu8(v13);
    q3 = ap_ld_u128((char *)G + (v3 & 3) * 16);
    v13 = ap_ld_u8((char *)G + ((v0 & 7) * 8 + 7));
  }
  { ap_u256 w = ap_ld_u256((char *)G + (v3 & 1) * 32); w[1] = v2; ap_st_u256((char *)G + (v3 & 1) * 32, w); v10 = ap_pack_64_16(w); }
  for (int i46 = 0; i46 < 16; i46++) {
    v4 = ap_slice(v12, 13, 5);
    v10 = ap_ld_u32((char *)G + ((v12 & 3) * 8 + 0));
    v10 = ap_cmov_ne_u4(v2, v13, v15);
    v3 = h0(v11, v6);
    v7 = ap_addi_u8(v9, 127);
    v11 = h0(v15, v12);
    v9 = ap_vreduce_add_vi4(v0);
    v3 = ap_nand_i16(v8, v13);
    v14 = ap_and_i32(v5, v6);
    v10 = ap_nor_i64(v12, v4);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15;
  OUT[16] = q0[0] ^ q1[1]; OUT[17] = q2[0] ^ (q3[1] >> 3); return 0; }
