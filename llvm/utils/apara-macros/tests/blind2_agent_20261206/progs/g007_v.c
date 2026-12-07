#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[20]; int nloop = 4, nlim = 0;
static volatile const long long INIT[32] = {(long long)0x1818e811892f902bULL,(long long)0xe8e25d940ed90475ULL,(long long)0x1600a35a099950d8ULL,(long long)0x3d9c172411e20b8fULL,(long long)0xf21ddb66cad4a26ULL,-174,296,290,(long long)0xf9ebdacc0cb1e29cULL,(long long)0xdbc496cb8e81973eULL,(long long)0x24ede6a46b4cb242ULL,(long long)0x4ef8aa3892276658ULL,(long long)0x2e44158bae97ba94ULL,(long long)0xa38fd547923a7369ULL,(long long)0x8c38fb2918f135d2ULL,277,(long long)0x7f15052434b9b5dfULL,137,176,(long long)0x5c90a9587403e430ULL,(long long)0x2e05319acb5c7427ULL,-51,(long long)0x867347214cdd2055ULL,(long long)0xbabced2057ee05cdULL,(long long)0xfaecbd389be4bcfcULL,(long long)0x6b0a18e8830e07bcULL,(long long)0x26e875555790f82eULL,131,(long long)0x13deef86ab1031d0ULL,286,21,(long long)0x98289fcd59a54a7bULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v2 = ap_vreduce_min_vi8(v1);
  v14 = ap_div_u64(v9, ((v12) & 7) | 1);
  v5 = ap_shr_u4(v3, (v15) & 7);
  for (int i3 = 0; i3 < nloop; i3++) {
    v5 = ap_vadd_vu8(v14, v12);
    v8 = ap_dot_acc_vi16(v13, v11, v12);
    q1[0] = v5; v4 = ap_xor_i64(q1[0], v0);
    ;
  }
  v4 = ap_addi_i4(v13, 255);
  v1 = ap_cmov_ne_i16(v14, v12, v12);
  v6 = ap_nor_i4(v2, v6);
  v0 = ap_add_i8(v4, v3);
  v12 = ap_cmov_gt_i8(v4, v8, v11);
  v14 = ap_abs_vi8(v15);
  v8 = ap_sub_u4(v15, v5);
  v4 = ap_xnor_u4(v0, v9);
  ap_st_u8((char *)G + ((v11 & 3) * 8 + 5), v7);
  if ((v10 & 3) == 0) { v12 = ap_add_i64(v7, v6); } else { v15 = ap_xor_i64(v11, v0); }
  v11 = ap_ld_u64((char *)G + ((v8 & 3) * 8 + 0));
  q2 = ap_ld_u128((char *)G + (v11 & 3) * 16);
  if (v3 < 2) {
    v0 = ap_shr_u64(v15, (v11) & 7);
  } else {
    v6 = ap_sub_u8(v15, v5);
    v2 = ap_vmul_vu32(v12, v14);
    v5 = ap_vmul_rep_vi8(v5, v4);
  }
  for (int i22 = 0; i22 < nlim; i22++) {
    v11 = ap_cmov_ne_u16(v4, v4, v0);
    v4 = ap_sub_u32(v13, v6);
    v6 = ap_ld_i64((char *)G + ((v0 & 7) * 8 + 0));
    ;
  }
  v13 = ap_cmov_le_i64(v4, v1, v11);
  v13 = v4 ^ ap_set(2, 2451);
  if ((v0 & 3) == 0) { v15 = ap_add_i64(v3, v1); } else { v10 = ap_xor_i64(v15, v3); }
  v1 = ap_and_i64(v3, v14);
  v2 = (ap_word)((unsigned long long)(v14) * (unsigned long long)(v10) + 32767ULL);
  v8 = ap_cmov_ne_i32(v14, v15, v7);
  ap_st_u8((char *)G + ((v6 & 7) * 8 + 2), v13);
  v6 = ap_vreduce_max_vi8(v9);
  ap_st_i32((char *)G + ((v11 & 3) * 8 + 4), v4);
  v15 = ap_sub_u8(v5, v7);
  v10 = ap_vadd_rep_vu16(v13, v6);
  v10 = ap_xor_i4(v14, v14);
  v9 = ap_vsub_rep_vu16(v2, v3);
  if ((v3 & 1) != 1) { v1 = ap_add_i64(v5, v8); } else { v4 = ap_xor_i64(v13, v8); }
  v2 = ap_dot_acc_vu32(v8, v1, v5);
  v8 = ap_add_i8(v2, v7);
  for (int i41 = 0; i41 < nlim; i41++) {
    v4 = ap_shr_i64(v1, (v7) & 7);
    q1 = ap_ld_u128((char *)G + (v8 & 3) * 16);
    ;
  }
  v6 = ap_shr_u32(v9, (v14) & 7);
  v8 = ap_xor_i4(v1, v0);
  for (int i45 = 0; i45 < 5; i45++) {
    v3 = ap_dot_acc_vi32(v13, v15, v12);
    { ap_u256 w = ap_ld_u256((char *)G + (v9 & 1) * 32); w[1] = v7; ap_st_u256((char *)G + (v10 & 1) * 32, w); v6 = ap_pack_64_16(w); }
    v0 = ap_ld_i32((char *)G + ((v11 & 3) * 8 + 0));
    ;
  }
  v1 = ap_addi_i16(v2, -32768);
  ap_st_u8((char *)G + ((v7 & 15) * 8 + 4), v1);
  v8 = ap_nand_i4(v11, v10);
  v9 = ap_dot_vi32(v6, v11);
  v8 = ap_shl_u16(v6, (v7) & 7);
  v4 = ap_or_i8(v12, v1);
  v2 = ap_div_i32(v4, ((v12) & 7) | 1);
  v4 = ap_vcast_vu16_from_vi16(v9);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15;
  OUT[16] = q0[0] ^ q1[1]; OUT[17] = q2[0] ^ (q3[1] >> 3); return 0; }
