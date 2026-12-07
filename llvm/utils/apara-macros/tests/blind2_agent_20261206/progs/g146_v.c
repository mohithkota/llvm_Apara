#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[14]; int nloop = 30, nlim = 4;
static volatile const long long INIT[26] = {(long long)0xe5f76e21483b3768ULL,(long long)0xa1f73a8cf0c15b9ULL,(long long)0x69e9b940a8e262b5ULL,(long long)0xb50014248926f140ULL,-142,41,(long long)0x263db3909c5a42aULL,154,102,149,-102,(long long)0x3809d222dad729f8ULL,98,(long long)0x73b2efdd5672fe38ULL,(long long)0xe27a7df97a87bf13ULL,(long long)0xec1a2d0194c435b3ULL,(long long)0xa8d21d29a9171e9fULL,(long long)0x2b6cf4f53e11ffc9ULL,(long long)0x72ad2381558e8c77ULL,200,(long long)0xe4fd3cc2deeb43d9ULL,(long long)0x209331f2063a124cULL,136,(long long)0x216ea7fc1137727bULL,-27,(long long)0xc372a3b8f927ba8bULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v1 = ap_slice(v4, 63, 15);
  v7 = ap_slice(v2, 63, 53);
  v4 = ap_dot_acc_vu32(v3, v2, v6);
  { long long ix = 0; for (int j = 0; j < 10; j++) { v3 = ap_xor_i64(v7, ap_ldpi_u32((char *)G, &ix, 3)); v5 = ap_add_i32(v6, j); } }
  v7 = ap_cmov_gt_i4(v6, v6, v3);
  for (int i5 = 0; i5 < 8; i5++) {
    v0 = ap_pack_64_32(v9, v8);
    v8 = ap_vreduce_add_vu32(v2);
    { long long ix = 16; v5 = ap_xor_i64(v0, ap_ldpi_i16((char *)G, &ix, 2)); v0 = ap_add_i64(v2, ix); }
    v0 = ap_shl_i4(v9, (v9) & 7);
  }
  for (int i9 = 0; i9 < 12; i9++) {
    v1 = ap_vreduce_mul_vu32(v4);
    v6 = ap_nand_i16(v9, v7);
    v2 = ap_vadd_rep_vi16(v7, v7);
    v9 = ap_vcast_vi32_from_vu32(v8);
    { long long ix = 96; v2 = ap_xor_i64(v5, ap_ldpi_i16((char *)G, &ix, -1)); v2 = ap_add_i64(v8, ix); }
    v6 = ap_ld_i8((char *)G + ((v0 & 3) * 8 + 0));
    v6 = ap_div_i16(v0, ((v3) & 7) | 1);
    v8 = ap_vadd_rep_vu16(v3, v9);
    ;
  }
  v0 = ap_ld_i64((char *)G + ((v3 & 15) * 8 + 0));
  v4 = ap_pack_64_32(v4, v8);
  ap_st_u128((char *)G + (v3 & 3) * 16, q0);
  v1 = ap_ld_be32((char *)G + (((v8 & 7) * 8) + 0));
  v9 = (ap_word)((unsigned long long)(v6) * (unsigned long long)(v4) + 127ULL);
  v2 = ap_vreduce_max_vi4(v7);
  for (int i23 = 0; i23 < nlim; i23++) {
    v8 = (ap_word)((unsigned long long)(v8) * (unsigned long long)(v5) + 100ULL);
    v0 = ap_or_i32(v6, v7);
    v2 = ap_or_u4(v0, v8);
    v1 = ap_vsub_rep_vu8(v6, v7);
  }
  v1 = ap_ld_u64((char *)G + ((v0 & 15) * 8 + 0));
  v8 = ap_mul_u32(v0, v6);
  v1 = ap_shr_i8(v9, (v5) & 7);
  v7 = ap_mul_u32(v5, v2);
  ap_st_i16((char *)G + ((v8 & 7) * 8 + 0), v8);
  v8 = (ap_word)((unsigned long long)(v8) * (unsigned long long)(v6) + 5ULL);
  v7 = ap_sub_i4(v0, v9);
  for (int i34 = 0; i34 < nloop; i34++) {
    v7 = ap_ld_i32((char *)G + ((v5 & 15) * 8 + 0));
    v4 = ap_vadd_rep_vi16(v4, v9);
    v3 = ap_sub_i64(v0, v6);
    v4 = ap_vsub_rep_vu32(v2, v0);
    ap_st_i32((char *)G + ((v9 & 15) * 8 + 4), v4);
    ap_st_u128((char *)G + (v0 & 3) * 16, q0);
    v3 = ap_div_i4(v3, ((v1) & 7) | 1);
    v8 = ap_shr_i4(v2, (v4) & 7);
    v5 = ap_cmov_gt_u8(v5, v1, v4);
    v6 = ap_addi_u8(v0, 65535);
    ;
  }
  for (int i44 = 0; i44 < nloop; i44++) {
    v6 = ap_add_u32(v6, v0);
    v9 = ap_dot_vi4(v3, v9);
    v0 = ap_vcast_vu32_from_vi32(v3);
    v7 = ap_vsub_vu16(v2, v9);
    v8 = ap_ld_i32((char *)G + ((v9 & 3) * 8 + 0));
    v9 = ap_nand_i4(v0, v3);
  }
  { long long ix = 0; for (int j = 0; j < 17; j++) { v9 = ap_xor_i64(v0, ap_ldpi_u8((char *)G, &ix, 1)); v4 = ap_xor_i64(v8, j); } }
  v9 = ap_xor_u32(v3, v1);
  v3 = ap_ld_i64((char *)G + ((v8 & 15) * 8 + 0));
  ap_st_i16((char *)G + ((v6 & 7) * 8 + 0), v8);
  for (int i54 = 0; i54 < nlim; i54++) {
    v3 = (ap_word)((unsigned long long)(v9) * (unsigned long long)(v1) + 255ULL);
    v6 = v1 ^ ap_set(2, 44844);
    v9 = ap_mul_i32(v6, v7);
    ap_st_u32((char *)G + ((v8 & 15) * 8 + 0), v3);
    v5 = ap_div_i64(v6, ((v8) & 7) | 1);
    v7 = ap_shr_u8(v8, (v6) & 7);
    ap_st_u32((char *)G + ((v5 & 3) * 8 + 4), v5);
    v5 = ap_cmov_gt_u32(v2, v3, v1);
    v4 = ap_xnor_u64(v3, v8);
    v6 = ap_shr_i64(v7, (v5) & 7);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9;
  OUT[10] = q0[0] ^ q1[1]; OUT[11] = q2[0] ^ (q3[1] >> 3); return 0; }
