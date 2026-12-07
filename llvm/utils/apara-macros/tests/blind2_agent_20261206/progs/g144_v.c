#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[28]; int nloop = 38, nlim = 5;
static volatile const long long INIT[40] = {-127,-210,208,(long long)0xaf6f4f0b77320f58ULL,(long long)0x9f3012b6b67077dULL,(long long)0x3df84e93ed631f68ULL,-38,(long long)0x426bbb77fcb77716ULL,(long long)0x15c14664ae359b3fULL,(long long)0x9f87655a340b4cb8ULL,(long long)0x98e02411a54ea4e6ULL,(long long)0x70df927c160049a6ULL,(long long)0x3142b93399176facULL,105,(long long)0x42319a8a25103ee1ULL,(long long)0x64e3f97672c51a70ULL,30,(long long)0x5ad967a28a3f3551ULL,(long long)0x86e16861360b0b87ULL,209,(long long)0x6665027b9bbbc910ULL,(long long)0xa56fb8cabe8417c0ULL,144,(long long)0x7179fa6095da0ac1ULL,(long long)0x2708e9a78cb4b82bULL,222,(long long)0x74c5cb628aee53e9ULL,(long long)0xff2ecd18a2829f97ULL,(long long)0xf90b43cdf1db7e4cULL,-239,(long long)0xcb8360c27c83b58aULL,-257,-38,-81,55,(long long)0x4149d0af0b5c6430ULL,(long long)0x152a780ae9bf6a09ULL,(long long)0x9e21595e5cd8daa0ULL,(long long)0x876141c776be8f57ULL,(long long)0x7eabe8dc1811a1ccULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v7 = ap_div_i16(v1, ((v5) & 7) | 1);
  for (int i1 = 0; i1 < nloop; i1++) {
    v14 = ap_nand_i64(v5, v0);
    v1 = ap_ld_u32((char *)G + ((v14 & 7) * 8 + 0));
    v11 = ap_xnor_u8(v10, v17);
    v23 = ap_addi_i32(v7, 100);
    v11 = ap_vreduce_add_vi8(v21);
    v8 = ap_pack_64_32(v16, v18);
    ;
  }
  for (int i7 = 0; i7 < nloop; i7++) {
    v10 = ap_slice(v18, 2, 1);
    v15 = ap_addi_i8(v6, 32767);
    ap_st_i64((char *)G + ((v2 & 7) * 8 + 0), v6);
    v15 = ap_nor_i32(v21, v3);
    v21 = ap_slice(v21, 47, 34);
    { long long ix = 16; v22 = ap_xor_i64(v1, ap_ldpi_i8((char *)G, &ix, 1)); v7 = ap_add_i64(v8, ix); }
    v21 = ap_cmov_ne_i16(v7, v5, v18);
    v10 = ap_slice(v19, 29, 11);
    { ap_u256 w = ap_ld_u256((char *)G + (v22 & 1) * 32); w[2] = v2; ap_st_u256((char *)G + (v19 & 1) * 32, w); v20 = ap_pack_64_16(w); }
    v23 = ap_vmul_vi16(v2, v1);
    ;
  }
  for (int i17 = 0; i17 < nlim; i17++) {
    v17 = ap_vadd_vi16(v22, v3);
    v21 = ap_dot_acc_vi32(v1, v23, v16);
    v10 = ap_slice(v6, 2, 0);
    ap_st_u128((char *)G + (v1 & 3) * 16, q1);
    v11 = ap_cmov_ge_i4(v14, v19, v6);
    v4 = ap_nor_u16(v2, v3);
    v10 = ap_sub_u16(v7, v4);
    v14 = v20 ^ ap_set(5, 64727);
    v6 = ap_addi_i64(v13, 128);
    ap_st_u64((char *)G + ((v2 & 7) * 8 + 0), v0);
  }
  v23 = v18 ^ ap_set(0, 17832);
  for (int i28 = 0; i28 < nloop; i28++) {
    v22 = ap_div_u8(v2, ((v12) & 7) | 1);
    v2 = ap_shl_i8(v0, (v11) & 7);
    v14 = ap_ld_i64((char *)G + ((v13 & 15) * 8 + 0));
    v17 = ap_cmov_gt_u8(v9, v18, v7);
    ap_st_u32((char *)G + ((v8 & 15) * 8 + 4), v21);
    q1 = ap_ld_u128((char *)G + (v3 & 3) * 16);
  }
  v5 = ap_shr_u16(v0, (v9) & 7);
  ap_st_u16((char *)G + ((v19 & 7) * 8 + 4), v22);
  for (int i36 = 0; i36 < nloop; i36++) {
    if ((v17 & 1) != 0) { v2 = ap_add_i64(v6, v7); } else { v8 = ap_xor_i64(v8, v7); }
    v4 = (ap_word)((unsigned long long)(v8) * (unsigned long long)(v22) + 1ULL);
    v20 = ap_cmov_gt_i32(v10, v21, v17);
    v16 = ap_cmov_gt_i4(v13, v23, v4);
    v18 = ap_vcast_vi16_from_vu16(v13);
    v8 = ap_shr_i32(v12, (v2) & 7);
    v22 = ap_nor_i64(v8, v20);
    v20 = ap_cmov_le_i16(v12, v7, v12);
    v12 = ap_dot_vu16(v16, v16);
    v3 = ap_mul_u16(v17, v15);
  }
  v3 = ap_shl_u16(v23, (v18) & 7);
  v22 = ap_or_i64(v21, v17);
  if ((v8 & 3) != 1) { v18 = ap_add_i64(v14, v16); } else { v15 = ap_xor_i64(v13, v17); }
  for (int i49 = 0; i49 < 16; i49++) {
    v10 = ap_vcast_vi32_from_vu32(v4);
    v19 = ap_vadd_rep_vi8(v15, v20);
    v19 = ap_cmov_lt_u4(v6, v23, v14);
    v10 = ap_dot_acc_vi4(v13, v1, v22);
    v2 = ap_ld_u16((char *)G + ((v7 & 15) * 8 + 2));
    v16 = ap_shl_i4(v9, (v10) & 7);
    v8 = ap_addi_u8(v12, 127);
    v18 = ap_sub_u8(v9, v19);
    v1 = ap_addi_u16(v5, 1);
  }
  v23 = ap_xor_i4(v22, v12);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
