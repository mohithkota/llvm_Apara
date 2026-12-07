#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[14]; int nloop = 19, nlim = 13;
static volatile const long long INIT[26] = {(long long)0x8efd0f56289da082ULL,(long long)0xb74767201e0a5fa1ULL,(long long)0x54bea76c90f608e3ULL,(long long)0xa7e3edf1cf8091afULL,(long long)0x5fecf778f9b27e62ULL,(long long)0x6fa648af29fdaac4ULL,(long long)0x6a1880b46c3c406dULL,(long long)0x6cc197e1b403e0e1ULL,-155,(long long)0x712855e58ce5d732ULL,-63,(long long)0x9701dcc31cc8418fULL,-278,(long long)0x553bdf8ce0aaa635ULL,(long long)0x42cd8b1ca7321261ULL,(long long)0x8e473846601cd8d6ULL,(long long)0xb3a0b6b33ea1e7b3ULL,(long long)0x1c23f2d5e6aa1eeULL,(long long)0xe486d7128bd73b66ULL,(long long)0x53cef0d175a82cd6ULL,(long long)0xd92c2848710f8c86ULL,(long long)0xa59c2190ebbb9a66ULL,141,-250,(long long)0x720d1861d0d820e5ULL,288};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < nloop; i0++) {
    v3 = ap_ld_be64((char *)G + (((v4 & 7) * 8) + 0));
    v5 = ap_nand_i64(v0, v3);
    v3 = ap_addi_u16(v7, 1);
    v9 = ap_pack_64_32(v9, v8);
    ;
  }
  v9 = ap_div_u16(v5, ((v3) & 7) | 1);
  v3 = ap_nor_i64(v1, v4);
  for (int i6 = 0; i6 < nloop; i6++) {
    q3 = ap_ld_u128((char *)G + (v9 & 3) * 16);
    v9 = ap_dot_vu4(v5, v7);
    v1 = ap_addi_i8(v3, 127);
    v6 = v9 ^ ap_set(2, 5727);
    v5 = ap_mul_u8(v7, v6);
    v0 = ap_cmov_ne_u32(v3, v7, v4);
    ;
  }
  v8 = ap_dot_acc_vi8(v2, v6, v4);
  for (int i13 = 0; i13 < nlim; i13++) {
    v1 = ap_xnor_u16(v7, v9);
    { ap_u256 w = ap_ld_u256((char *)G + (v0 & 1) * 32); w[2] = v7; ap_st_u256((char *)G + (v9 & 1) * 32, w); v1 = ap_pack_64_16(w); }
    v7 = ap_vadd_vi32(v7, v9);
    v9 = ap_shl_u64(v0, (v8) & 7);
    v8 = ap_vsub_vi8(v7, v6);
    v3 = ap_add_u32(v7, v9);
    v9 = (ap_word)((unsigned long long)(v1) * (unsigned long long)(v4) + 305419896ULL);
    v0 = ap_shl_i64(v1, (v6) & 7);
  }
  for (int i21 = 0; i21 < nloop; i21++) {
    v3 = ap_div_u32(v7, ((v1) & 7) | 1);
    v0 = v7 ^ ap_set(4, 8632);
    v1 = ap_addi_i64(v2, 32767);
    v0 = ap_dot_vu4(v3, v8);
    v2 = ap_ld_i32((char *)G + ((v5 & 15) * 8 + 4));
    v3 = ap_or_i8(v9, v4);
    v4 = ap_add_u8(v2, v8);
    v5 = ap_shr_i64(v4, (v7) & 7);
    v4 = ap_vcast_vi32_from_vu32(v8);
  }
  v6 = ap_vreduce_add_vi16(v1);
  v0 = ap_vcast_vu16_from_vi16(v3);
  v7 = ap_nand_i4(v3, v1);
  for (int i33 = 0; i33 < nloop; i33++) {
    v2 = ap_add_i8(v5, v9);
    v6 = ap_slice(v3, 21, 8);
    v8 = ap_cmov_ne_i16(v0, v2, v5);
    v2 = ap_ld_u32((char *)G + ((v3 & 15) * 8 + 4));
  }
  v1 = ap_abs_vu8(v3);
  v1 = v8 ^ ap_set(1, 3032);
  v2 = ap_dot_acc_vi16(v1, v5, v8);
  if ((v3 & 1) != 1) { v4 = ap_add_i64(v2, v5); } else { v9 = ap_xor_i64(v2, v9); }
  v1 = ap_dot_acc_vu16(v4, v2, v2);
  v6 = ap_slice(v3, 53, 39);
  for (int i43 = 0; i43 < 16; i43++) {
    { ap_u256 w = ap_ld_u256((char *)G + (v9 & 1) * 32); w[0] = v5; ap_st_u256((char *)G + (v3 & 1) * 32, w); v1 = ap_pack_64_16(w); }
    v8 = ap_add_u8(v5, v0);
    v2 = ap_mul_i16(v6, v2);
    v4 = ap_vsub_vu8(v6, v6);
    v6 = ap_or_i4(v8, v3);
    v4 = ap_cmov_lt_i4(v5, v3, v3);
    v2 = ap_nand_u32(v0, v3);
    ;
  }
  v1 = ap_addi_u16(v0, -100);
  v4 = ap_sub_i8(v8, v2);
  v3 = ap_shl_i4(v7, (v9) & 7);
  v1 = ap_slice(v5, 41, 34);
  v4 = ap_vmul_rep_vu16(v0, v1);
  for (int i55 = 0; i55 < nloop; i55++) {
    ap_st_u32((char *)G + ((v5 & 7) * 8 + 4), v3);
    v0 = ap_vreduce_add_vu4(v3);
    v1 = ap_cmov_ge_i16(v2, v0, v1);
    v1 = (ap_word)((unsigned long long)(v7) * (unsigned long long)(v5) + 5ULL);
    v1 = ap_nand_u4(v0, v9);
  }
  v0 = ap_add_u16(v2, v1);
  v2 = ap_slice(v8, 6, 2);
  v4 = ap_cmov_lt_i16(v3, v0, v3);
  v9 = ap_vreduce_add_vi32(v9);
  v6 = ap_addi_u8(v5, 1);
  v3 = ap_cmov_ne_i32(v3, v4, v0);
  v6 = ap_addi_i8(v2, 0);
  v9 = ap_slice(v1, 6, 2);
  v1 = ap_xnor_i8(v7, v7);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9;
  OUT[10] = q0[0] ^ q1[1]; OUT[11] = q2[0] ^ (q3[1] >> 3); return 0; }
