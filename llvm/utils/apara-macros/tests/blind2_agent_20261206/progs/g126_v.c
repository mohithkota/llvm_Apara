#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[34]; int nloop = 38, nlim = 15;
static volatile const long long INIT[46] = {183,-66,(long long)0xea517c092208e3e5ULL,-210,3,(long long)0x3347178d5bd3a140ULL,95,(long long)0xccc78930682df0ecULL,(long long)0x84125f437d539140ULL,-233,(long long)0x3e3702a72cdcbe32ULL,109,(long long)0x6c04abcceb8cdd3bULL,(long long)0x684b21c2c4ef7c04ULL,(long long)0x5970887fa6b22ddULL,(long long)0xa7b93938b143141dULL,(long long)0x272a892231ef819eULL,(long long)0x1c77cfedc4f5f3fULL,76,-208,(long long)0x9280448ee2ec5180ULL,35,(long long)0xb9c25c656859e325ULL,(long long)0xd6ad2722ca13d234ULL,65,-277,(long long)0x26ff5144b8585d6cULL,(long long)0xd91cb96f28bfa727ULL,(long long)0xf348dd11f308f936ULL,(long long)0x1312456696ea59c1ULL,104,(long long)0x8413318c12717d4eULL,(long long)0xdb8533777dd2d662ULL,(long long)0xbb0704fed0c047ccULL,135,-83,249,(long long)0xcfc02cfe608235b4ULL,296,-48,202,(long long)0xfc25ed50c02399b7ULL,(long long)0xad284cb3b56c7c37ULL,(long long)0x89a51395fd7957fbULL,(long long)0x6c3c51984ac386d1ULL,-175};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v18 = ap_xnor_u8(v11, v23);
  v2 = ap_dot_acc_vu16(v9, v0, v18);
  { long long ix = 0; for (int j = 0; j < 26; j++) { v5 = ap_sub_i64(v14, ap_ldpi_i8((char *)G, &ix, 1)); v3 = ap_xor_i64(v29, j); } }
  for (int i3 = 0; i3 < nlim; i3++) {
    v22 = ap_add_i16(v6, v16);
    v26 = ap_sub_u8(v22, v14);
    v13 = ap_vadd_rep_vi16(v22, v1);
    v5 = ap_xnor_u4(v22, v0);
    v11 = ap_vcast_vu8_from_vi8(v19);
    v18 = ap_cmov_gt_i32(v13, v0, v10);
    ;
  }
  v26 = ap_mul_i16(v13, v7);
  v22 = ap_addi_i8(v8, 5);
  for (int i11 = 0; i11 < nloop; i11++) {
    v13 = ap_shr_u64(v0, (v28) & 7);
    v4 = ap_xor_u8(v20, v12);
    v4 = (ap_word)((unsigned long long)(v20) * (unsigned long long)(v20) + 100ULL);
    q0 = ap_ld_u128((char *)G + (v14 & 3) * 16);
    v14 = ap_vcast_vi8_from_vu8(v16);
    v3 = ap_dot_vi32(v20, v15);
    v17 = ap_ld_u16((char *)G + ((v26 & 7) * 8 + 2));
    v19 = ap_vadd_rep_vi8(v7, v4);
  }
  v2 = ap_vmul_vi8(v22, v4);
  v26 = ap_addi_u16(v7, -305419896);
  v9 = ap_dot_acc_vi4(v18, v18, v12);
  v5 = ap_vreduce_max_vi4(v10);
  v22 = v24 ^ ap_set(4, 51353);
  v3 = ap_addi_i16(v21, 305419896);
  v6 = ap_and_i4(v22, v10);
  v6 = ap_ld_u8((char *)G + ((v5 & 15) * 8 + 1));
  q3 = ap_ld_u128((char *)G + (v2 & 3) * 16);
  for (int i28 = 0; i28 < nloop; i28++) {
    v0 = ap_nand_i64(v1, v5);
    v18 = v1 ^ ap_set(2, 59948);
    v27 = ap_ld_u64((char *)G + ((v5 & 3) * 8 + 0));
    v15 = ap_cmov_ne_u32(v23, v9, v18);
    v18 = ap_xor_i16(v1, v5);
    v9 = ap_dot_acc_vu8(v2, v18, v2);
    v10 = ap_shr_i16(v13, (v21) & 7);
    { long long ix = 16; v14 = ap_xor_i64(v6, ap_ldpi_u32((char *)G, &ix, 1)); v6 = ap_add_i64(v7, ix); }
    v18 = ap_dot_vu16(v1, v22);
    ;
  }
  ap_st_u64((char *)G + ((v0 & 7) * 8 + 0), v21);
  v26 = ap_sub_i16(v11, v9);
  v7 = ap_abs_vi4(v8);
  v6 = ap_vsub_rep_vu8(v23, v13);
  v25 = ap_ld_be32((char *)G + (((v17 & 7) * 8) + 0));
  v12 = ap_shr_i16(v3, (v19) & 7);
  for (int i43 = 0; i43 < 16; i43++) {
    v3 = ap_addi_i8(v28, 255);
    v23 = ap_shr_u64(v16, (v12) & 7);
    v3 = ap_cmov_ne_i32(v0, v23, v29);
    v0 = ap_dot_acc_vi32(v23, v9, v19);
    v13 = ap_vmul_vu32(v23, v20);
    ap_st_u128((char *)G + (v3 & 3) * 16, q1);
    v9 = ap_dot_acc_vu8(v20, v28, v19);
    v1 = ap_addi_i32(v23, 1);
    v22 = ap_cmov_le_i64(v13, v27, v23);
  }
  v16 = ap_div_u8(v19, ((v2) & 7) | 1);
  for (int i53 = 0; i53 < nlim; i53++) {
    v21 = ap_mul_u64(v4, v28);
    v16 = ap_nor_u4(v25, v11);
    v24 = ap_vreduce_min_vi8(v3);
    v12 = ap_ld_i16((char *)G + ((v15 & 3) * 8 + 0));
    ap_st_i16((char *)G + ((v0 & 7) * 8 + 6), v18);
    ap_st_i32((char *)G + ((v3 & 15) * 8 + 0), v4);
    v17 = ap_dot_vu4(v19, v24);
    v13 = ap_ld_u8((char *)G + ((v17 & 15) * 8 + 0));
    v26 = ap_vreduce_max_vi4(v12);
    ;
  }
  v10 = ap_nor_i64(v5, v10);
  v12 = ap_cmov_gt_u16(v29, v25, v24);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
