#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[20]; int nloop = 14, nlim = 25;
static volatile const long long INIT[32] = {(long long)0xc774292f63f611aeULL,56,(long long)0x19af41fff7255cd8ULL,-73,266,152,-95,257,(long long)0xe70ba8eb2af62099ULL,(long long)0xc9180f46977edf90ULL,144,-233,(long long)0xc4dd28efe34d6468ULL,(long long)0xa48315926f85cfc2ULL,(long long)0xc6be41a6273edb58ULL,(long long)0xe8305dee17932379ULL,82,(long long)0xfc086ce28aa87a3eULL,87,(long long)0x9e7d515828b16566ULL,204,-271,-127,(long long)0x2972ca948229e2bULL,(long long)0x561038de2624e154ULL,-221,(long long)0x31526e649146dd8eULL,-224,206,(long long)0xea11ef01235bfdbaULL,(long long)0x62e4604764aa93cdULL,-155};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_xor_i16(v2, v0);
  v1 = ap_add_i8(v1, v2);
  v0 = ap_nand_i64(v1, v3);
  v1 = ap_add_u32(v2, v2);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < nloop; i0++) {
    v8 = ap_vadd_vu32(v15, v10);
    v5 = ap_cmov_ne_u32(v10, v13, v15);
    v5 = ap_addi_i4(v5, 65535);
    v4 = ap_shl_i8(v12, (v5) & 7);
    v3 = ap_vreduce_min_vi32(v12);
    v9 = ap_dot_acc_vi4(v0, v4, v3);
    v8 = ap_pack_64_32(v3, v6);
  }
  v4 = ap_vcast_vi8_from_vu8(v12);
  v2 = ap_vmul_vu32(v14, v13);
  for (int i9 = 0; i9 < nloop; i9++) {
    v5 = (ap_word)((unsigned long long)(v1) * (unsigned long long)(v8) + 1ULL);
    v9 = ap_or_i64(v1, v3);
    v7 = ap_nand_u32(v2, v2);
    v0 = ap_shl_i8(v7, (v4) & 7);
    v10 = ap_addi_i8(v6, 1);
    v12 = ap_ld_i16((char *)G + ((v9 & 3) * 8 + 6));
    if ((v6 & 3) == 0) { v12 = ap_add_i64(v1, v11); } else { v13 = ap_xor_i64(v2, v3); }
    v6 = ap_shl_u16(v15, (v8) & 7);
    q1 = ap_ld_u128((char *)G + (v11 & 3) * 16);
    v9 = ap_xnor_i32(v7, v12);
  }
  v3 = ap_shl_u4(v14, (v9) & 7);
  { long long ix = 0; for (int j = 0; j < 12; j++) { v8 = ap_sub_i64(v15, ap_ldpi_u16((char *)G, &ix, 1)); v15 = ap_xor_i64(v11, j); } }
  { long long ix = 0; for (int j = 0; j < 11; j++) { v0 = ap_mul_i64(v9, ap_ldpi_u32((char *)G, &ix, 2)); v0 = ap_xor_i64(v6, j); } }
  v1 = ap_add_u8(v11, v12);
  { long long ix = 126; for (int j = 0; j < 23; j++) { v14 = ap_sub_i64(v12, ap_ldpi_i16((char *)G, &ix, -2)); v10 = ap_xor_i64(v2, j); } }
  v9 = ap_mul_u32(v0, v12);
  for (int i25 = 0; i25 < nlim; i25++) {
    v1 = ap_addi_u32(v2, -305419896);
    v10 = ap_vreduce_max_vi32(v15);
    v1 = ap_shr_i16(v11, (v13) & 7);
    v10 = ap_and_i32(v3, v2);
    v11 = ap_addi_i8(v11, -32768);
    v9 = ap_vcast_vi8_from_vu8(v0);
    v2 = ap_dot_acc_vi32(v12, v3, v6);
    v2 = ap_add_u16(v6, v4);
  }
  { long long ix = 0; for (int j = 0; j < 14; j++) { v11 = ap_sub_i64(v14, ap_ldpi_u8((char *)G, &ix, 1)); v9 = ap_xor_i64(v14, j); } }
  { long long ix = 127; for (int j = 0; j < 30; j++) { v15 = ap_add_i64(v14, ap_ldpi_i8((char *)G, &ix, -3)); v8 = ap_xor_i64(v8, j); } }
  v13 = ap_abs_vu16(v6);
  for (int i36 = 0; i36 < nloop; i36++) {
    v13 = ap_dot_acc_vi16(v1, v10, v0);
    v12 = ap_nand_u8(v3, v13);
    ap_st_i16((char *)G + ((v14 & 7) * 8 + 4), v1);
    v14 = ap_sub_u4(v8, v11);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15;
  OUT[16] = q0[0] ^ q1[1]; OUT[17] = q2[0] ^ (q3[1] >> 3); return 0; }
