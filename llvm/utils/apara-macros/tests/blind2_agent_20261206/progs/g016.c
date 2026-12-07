#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[20]; int nloop = 4, nlim = 2;
static const long long INIT[32] = {(long long)0x17f9ee6725ed09dULL,(long long)0xb6043106a85f68b6ULL,(long long)0x38f12d92a28f17d8ULL,(long long)0xd09e04924d52bc61ULL,(long long)0xf3a160712456de76ULL,17,(long long)0xf4c9da653868e6d9ULL,-280,-272,(long long)0xa0729b23994395a7ULL,-71,70,(long long)0x1600314ac9aee9cfULL,(long long)0x844948a86c51ce92ULL,276,(long long)0x486580790b44045fULL,-294,(long long)0x7d6933b93c1be0d0ULL,(long long)0x51001bc34de28c1aULL,(long long)0x2a0caf8c10d3cf3fULL,-287,(long long)0x7dd5094cdd4240c6ULL,(long long)0x799eb9f8d702c255ULL,-175,(long long)0x1401e13d9cef5bb5ULL,(long long)0xf7d457c805d33952ULL,(long long)0xeb6617ca3b757e78ULL,(long long)0x87470355e8718e3ULL,(long long)0xa67152b9a8cc3a89ULL,(long long)0x7a3beae651c287fdULL,(long long)0xd057a682f3e8793bULL,-228};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_xor_i8(v0, v0);
  v1 = ap_nor_i4(v0, v0);
  v1 = ap_or_i32(v1, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  if (v4 == 1) {
    v14 = ap_nand_u16(v8, v1);
    v8 = ap_and_u8(v12, v3);
  } else {
    v3 = ap_sub_i64(v14, v13);
  }
  v12 = ap_vsub_vi16(v13, v7);
  v13 = ap_vsub_vu8(v6, v13);
  v9 = ap_vreduce_add_vu4(v15);
  v14 = ap_slice(v4, 26, 18);
  v1 = ap_sub_u4(v14, v2);
  v10 = ap_vcast_vi8_from_vu8(v5);
  if (v11 != -1) {
    v6 = ap_and_u16(v0, v0);
    v6 = ap_addi_u8(v1, 100);
  } else {
    v7 = ap_add_i16(v6, v8);
    v15 = ap_dot_vi32(v11, v4);
    v5 = ap_vcast_vu32_from_vi32(v3);
  }
  v3 = ap_xor_i64(v4, v1);
  v7 = ap_cmov_ne_i8(v11, v6, v13);
  if (v2 != -4) {
    v5 = ap_cmov_ne_i16(v6, v13, v1);
  } else {
    v8 = ap_nor_u8(v3, v12);
    v14 = ap_cmov_ne_u4(v11, v13, v0);
  }
  v1 = ap_ld_i64((char *)G + ((v12 & 7) * 8 + 0));
  v10 = ap_vmul_rep_vu32(v1, v12);
  v10 = ap_slice(v5, 53, 15);
  v14 = ap_vmul_rep_vu8(v1, v4);
  v9 = ap_and_u64(v13, v0);
  for (int i24 = 0; i24 < 5; i24++) {
    { ap_u256 w = ap_ld_u256((char *)G + (v10 & 1) * 32); w[0] = v9; ap_st_u256((char *)G + (v14 & 1) * 32, w); v4 = ap_pack_64_16(w); }
    v13 = ap_cmov_le_i64(v2, v4, v1);
    ;
  }
  q3[1] = v2; v8 = ap_xor_i64(q3[1], v15);
  for (int i27 = 0; i27 < nlim; i27++) {
    v9 = ap_div_u16(v6, ((v8) & 7) | 1);
    q3[0] = v6; v2 = ap_xor_i64(q3[0], v7);
    q3 = ap_ld_u128((char *)G + (v3 & 3) * 16);
    v8 = (ap_word)((unsigned long long)(v0) * (unsigned long long)(v10) + 1ULL);
    v11 = ap_vmul_vu16(v6, v5);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15;
  OUT[16] = q0[0] ^ q1[1]; OUT[17] = q2[0] ^ (q3[1] >> 3); return 0; }
