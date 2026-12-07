#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[20]; int nloop = 23, nlim = 5;
static const long long INIT[32] = {(long long)0x459570def3f04febULL,-136,(long long)0xf12537bf800d1b69ULL,(long long)0x5fadadf245309d3dULL,(long long)0xcb562f7f12b934c6ULL,(long long)0x75aec231720ab5e2ULL,-123,145,-231,(long long)0x2c49811452e3755bULL,(long long)0x5bcb5d2b96427fabULL,(long long)0x28adf55eeae4de10ULL,87,(long long)0x22bcfa3834e49926ULL,57,(long long)0xa0f46a8104dd404eULL,(long long)0x19372ee034d68ab5ULL,-267,(long long)0x8f96ba401870c616ULL,(long long)0x7b1cf83bba316cb2ULL,(long long)0x526caf2ea4d0d7ceULL,(long long)0x6c0ccac8d6b4d6a4ULL,(long long)0x3ef542a1f831d91eULL,243,-221,(long long)0x4990abacb24c899dULL,(long long)0x1494242b768fb386ULL,(long long)0x259fd60f955a6b55ULL,-82,-109,(long long)0x45efedb9ddb2e7c3ULL,248};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v4 = ap_addi_i32(v15, 127);
  v11 = ap_cmov_le_u32(v11, v8, v14);
  v1 = ap_vmul_rep_vi16(v15, v1);
  for (int i3 = 0; i3 < nloop; i3++) {
    v7 = ap_slice(v8, 35, 25);
    v7 = ap_slice(v2, 12, 9);
    if ((v10 & 7) == 0) { v11 = ap_add_i64(v8, v2); } else { v14 = ap_xor_i64(v6, v10); }
    v1 = ap_cmov_eq_u32(v12, v0, v14);
    v13 = ap_xor_i64(v11, v3);
    { ap_u256 w = ap_ld_u256((char *)G + (v4 & 1) * 32); w[2] = v9; ap_st_u256((char *)G + (v13 & 1) * 32, w); v11 = ap_pack_64_16(w); }
    ;
  }
  v7 = ap_pack_64_32(v15, v7);
  for (int i10 = 0; i10 < 33; i10++) {
    v13 = ap_slice(v3, 22, 1);
    q3 = ap_ld_u128((char *)G + (v3 & 3) * 16);
    v5 = ap_ld_u8((char *)G + ((v14 & 15) * 8 + 4));
    v8 = ap_nand_u64(v6, v15);
    v13 = ap_ld_i32((char *)G + ((v6 & 7) * 8 + 0));
    v0 = ap_vreduce_add_vu8(v15);
    v8 = ap_addi_i64(v3, 5);
    v8 = ap_xor_u4(v5, v0);
    v14 = ap_vreduce_add_vu16(v15);
    v9 = ap_vreduce_add_vu8(v0);
  }
  v9 = ap_slice(v5, 1, 1);
  v12 = ap_ld_u8((char *)G + ((v14 & 15) * 8 + 4));
  for (int i22 = 0; i22 < nlim; i22++) {
    v3 = ap_ld_u8((char *)G + ((v5 & 15) * 8 + 0));
    v14 = (ap_word)((unsigned long long)(v0) * (unsigned long long)(v5) + 100ULL);
    v11 = ap_and_i8(v7, v1);
    v13 = ap_dot_vu8(v12, v13);
    v1 = ap_mul_i64(v12, v0);
    v12 = ap_ld_u32((char *)G + ((v8 & 15) * 8 + 0));
    v4 = ap_ld_u64((char *)G + ((v6 & 7) * 8 + 0));
    v4 = (ap_word)((unsigned long long)(v10) * (unsigned long long)(v13) + 5ULL);
    ;
  }
  v13 = (ap_word)((unsigned long long)(v1) * (unsigned long long)(v13) + 32768ULL);
  v11 = ap_dot_acc_vi8(v6, v13, v12);
  v10 = ap_div_u32(v0, ((v5) & 7) | 1);
  v12 = ap_shr_i4(v13, (v3) & 7);
  v1 = ap_abs_vi4(v5);
  for (int i35 = 0; i35 < 16; i35++) {
    v13 = ap_addi_i4(v0, 32767);
    v6 = ap_dot_acc_vi8(v3, v15, v12);
    v2 = ap_dot_vu32(v6, v11);
    v3 = ap_vmul_rep_vu32(v1, v8);
    v7 = ap_cmov_lt_u8(v6, v2, v13);
    ;
  }
  for (int i40 = 0; i40 < 8; i40++) {
    v3 = ap_pack_64_32(v10, v0);
    v1 = ap_xor_i64(v8, v0);
    v2 = ap_and_u32(v1, v4);
    v8 = ap_vsub_vu32(v14, v4);
    v15 = ap_cmov_le_i64(v0, v1, v4);
    v14 = ap_ld_i64((char *)G + ((v9 & 7) * 8 + 0));
    v1 = ap_shl_u8(v12, (v12) & 7);
    v11 = ap_dot_vu16(v13, v0);
    v1 = ap_vmul_rep_vi16(v7, v1);
    v12 = ap_dot_vu8(v2, v9);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15;
  OUT[16] = q0[0] ^ q1[1]; OUT[17] = q2[0] ^ (q3[1] >> 3); return 0; }
