#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[14]; int nloop = 4, nlim = 2;
static const long long INIT[26] = {(long long)0x7d50e092f3b08f69ULL,-113,(long long)0xe3089c7a75553000ULL,(long long)0xe6342c1c40f91904ULL,32,(long long)0xc9843faac32f9525ULL,(long long)0xf1abd893f796ef6eULL,-127,(long long)0x5d93bf78bc1d8977ULL,(long long)0xcf7dd28333adb83cULL,205,(long long)0x43d6c44a4c87f36aULL,(long long)0x67c7eeb2f9c6245aULL,(long long)0x67eadff1ba23814cULL,(long long)0x92bdb98e97ed2981ULL,(long long)0x4502df36d355dd53ULL,(long long)0x8d460a374d9dc8f8ULL,(long long)0x9161915e7a373571ULL,-152,(long long)0xa1908d8acb494c35ULL,-106,(long long)0xce7fa355afadd3efULL,(long long)0x83736e026831c2e8ULL,(long long)0xe98d2c9619e9ae0dULL,-35,(long long)0xca6b50e456f25271ULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v2 = ap_mul_u16(v7, v1);
  v6 = ap_xor_i32(v9, v8);
  v1 = ap_dot_acc_vi16(v7, v6, v6);
  v6 = ap_vmul_rep_vi32(v5, v2);
  v4 = ap_vcast_vi32_from_vu32(v2);
  v0 = ap_pack_64_32(v9, v6);
  v8 = ap_nor_i4(v8, v8);
  v4 = ap_dot_acc_vi4(v6, v6, v7);
  v2 = ap_vreduce_max_vu16(v5);
  v1 = ap_div_i4(v5, ((v8) & 7) | 1);
  { ap_u256 w = ap_ld_u256((char *)G + (v8 & 1) * 32); w[1] = v3; ap_st_u256((char *)G + (v4 & 1) * 32, w); v1 = ap_pack_64_16(w); }
  v4 = ap_cmov_gt_i32(v1, v9, v5);
  for (int i12 = 0; i12 < nloop; i12++) {
    v2 = ap_addi_u4(v6, 65535);
    v8 = ap_vadd_rep_vu16(v0, v4);
    q0 = ap_ld_u128((char *)G + (v9 & 3) * 16);
    v1 = ap_addi_i64(v3, 100);
    v1 = ap_mul_u16(v1, v5);
    v3 = ap_ld_u8((char *)G + ((v8 & 15) * 8 + 1));
  }
  ap_st_u16((char *)G + ((v2 & 15) * 8 + 0), v3);
  v8 = ap_dot_acc_vu32(v6, v6, v4);
  v0 = ap_and_i32(v1, v6);
  v0 = ap_vsub_rep_vi8(v4, v3);
  v2 = ap_xor_i4(v3, v7);
  v2 = ap_dot_vi16(v7, v9);
  v8 = ap_div_i4(v9, ((v5) & 7) | 1);
  v4 = ap_cmov_ne_i64(v9, v0, v3);
  ap_st_i64((char *)G + ((v0 & 3) * 8 + 0), v3);
  v0 = ap_xnor_i16(v7, v8);
  v7 = ap_abs_vu32(v5);
  v6 = ap_vsub_vi16(v5, v8);
  ap_st_u16((char *)G + ((v3 & 3) * 8 + 0), v9);
  { ap_u256 w = ap_ld_u256((char *)G + (v6 & 1) * 32); w[0] = v1; ap_st_u256((char *)G + (v7 & 1) * 32, w); v4 = ap_pack_64_16(w); }
  v5 = ap_sub_i8(v2, v5);
  v4 = ap_vadd_vi16(v3, v3);
  v3 = ap_cmov_ne_u4(v0, v9, v0);
  v2 = ap_ld_u16((char *)G + ((v0 & 3) * 8 + 0));
  v5 = ap_pack_64_32(v9, v5);
  v7 = ap_ld_u16((char *)G + ((v4 & 7) * 8 + 2));
  v4 = ap_vadd_vu16(v7, v2);
  v7 = ap_ld_u64((char *)G + ((v5 & 3) * 8 + 0));
  v4 = ap_mul_i64(v6, v5);
  q3 = ap_ld_u128((char *)G + (v4 & 3) * 16);
  v3 = ap_cmov_ne_u8(v6, v0, v8);
  ap_st_u16((char *)G + ((v0 & 7) * 8 + 6), v1);
  v5 = ap_cmov_ge_u4(v8, v3, v6);
  v8 = ap_dot_acc_vi32(v1, v3, v1);
  v4 = ap_cmov_lt_u8(v6, v5, v5);
  v9 = ap_vmul_rep_vi32(v2, v4);
  v3 = ap_shl_u8(v5, (v8) & 7);
  v2 = ap_or_u4(v1, v4);
  v6 = ap_div_u8(v3, ((v1) & 7) | 1);
  v3 = ap_shr_u64(v0, (v1) & 7);
  v8 = v9 ^ ap_set(2, 21511);
  v0 = v8 ^ ap_set(2, 51104);
  v9 = ap_mul_u32(v3, v6);
  v0 = ap_shr_u8(v8, (v6) & 7);
  v7 = ap_abs_vu8(v0);
  v0 = ap_or_i16(v4, v9);
  v1 = ap_slice(v0, 43, 40);
  v5 = ap_sub_i64(v4, v4);
  v4 = ap_dot_vu8(v1, v1);
  v4 = ap_cmov_gt_i8(v8, v5, v3);
  v6 = ap_nand_i8(v5, v1);
  v4 = v2 ^ ap_set(0, 41383);
  v3 = ap_dot_vi32(v2, v7);
  v5 = ap_dot_vi4(v5, v4);
  v8 = ap_dot_acc_vu16(v3, v5, v3);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9;
  OUT[10] = q0[0] ^ q1[1]; OUT[11] = q2[0] ^ (q3[1] >> 3); return 0; }
