#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[34]; int nloop = 21, nlim = 40;
static volatile const long long INIT[46] = {173,(long long)0x36c0e8f4caf8606fULL,(long long)0xb90fc5c9404cef84ULL,(long long)0x293740d1bd4f282cULL,24,(long long)0x4953bb6d483b1841ULL,(long long)0x8092e22930d15b3bULL,-182,(long long)0xe0f0e303f5514ed3ULL,(long long)0x184c581a078fcd5dULL,(long long)0x72f154e4f336862dULL,104,146,257,89,(long long)0x64902b8f07a0daaaULL,(long long)0xb90b88514a08f7d5ULL,-81,(long long)0xe83d329e6bdb5d88ULL,(long long)0xc6b1b3957afc8176ULL,(long long)0x6d03b69eb08dd2d6ULL,(long long)0xaa3f738ffe862ff5ULL,(long long)0xde08e9b9808acfb9ULL,60,(long long)0x8d87b93752f480a6ULL,(long long)0x3cc68e74e11301bdULL,(long long)0x86f725bcfc1706e1ULL,2,(long long)0x9af68b8ad8bc217fULL,-218,(long long)0x3c940bf95627a02fULL,(long long)0xfa00d61cce58f10aULL,-164,(long long)0xe16e994b4464d77ULL,176,177,(long long)0xd62c6b1897df95f7ULL,(long long)0x5d2e61a18b6b434cULL,(long long)0xd3dc12617b975f8bULL,241,(long long)0x9b72015b9c3475a6ULL,55,104,127,184,(long long)0xd70fcd7972935e9cULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v14 = ap_pack_64_32(v14, v12);
  for (int i1 = 0; i1 < 8; i1++) {
    v21 = ap_or_u16(v24, v23);
    v3 = ap_ld_i32((char *)G + ((v20 & 15) * 8 + 0));
    q0[0] = v7; v0 = ap_xor_i64(q1[0], v24);
    v26 = ap_dot_vu8(v26, v11);
    v4 = ap_slice(v8, 11, 1);
    v15 = ap_slice(v16, 32, 28);
    ;
  }
  v10 = ap_div_u64(v7, ((v6) & 7) | 1);
  { long long ix = 124; for (int j = 0; j < 10; j++) { v17 = ap_sub_i64(v7, ap_ldpi_i32((char *)G, &ix, -3)); v29 = ap_xor_i64(v3, j); } }
  v25 = ap_ld_i32((char *)G + ((v17 & 15) * 8 + 0));
  { long long ix = 56; v26 = ap_xor_i64(v22, ap_ldpi_u16((char *)G, &ix, -3)); v4 = ap_add_i64(v7, ix); }
  v12 = ap_sub_u8(v7, v24);
  v28 = ap_vsub_rep_vi32(v23, v21);
  { long long ix = 0; v22 = ap_xor_i64(v23, ap_ldpi_u8((char *)G, &ix, 1)); v2 = ap_add_i64(v19, ix); }
  v13 = ap_add_i16(v22, v21);
  v2 = ap_vadd_vu16(v4, v18);
  for (int i16 = 0; i16 < nloop; i16++) {
    v6 = ap_vadd_vi16(v15, v4);
    v17 = ap_nor_i64(v29, v19);
    v28 = ap_nand_i16(v11, v0);
    v20 = ap_dot_acc_vi4(v4, v2, v24);
    q3 = ap_ld_u128((char *)G + (v24 & 3) * 16);
    v22 = ap_div_u64(v23, ((v29) & 7) | 1);
    v24 = ap_shl_u4(v16, (v21) & 7);
    v17 = ap_ld_u64((char *)G + ((v6 & 7) * 8 + 0));
    v3 = ap_vsub_vu32(v14, v27);
    ;
  }
  v25 = ap_mul_u16(v12, v4);
  v11 = ap_vreduce_max_vu4(v19);
  if ((v18 & 3) != 1) { v16 = ap_add_i64(v22, v11); } else { v15 = ap_xor_i64(v22, v3); }
  q3 = ap_ld_u128((char *)G + (v10 & 3) * 16);
  v8 = ap_mul_i64(v3, v12);
  for (int i30 = 0; i30 < 12; i30++) {
    q3 = ap_ld_u128((char *)G + (v22 & 3) * 16);
    v23 = ap_shl_i16(v26, (v14) & 7);
    v2 = ap_dot_vu4(v14, v7);
    q2 = ap_ld_u128((char *)G + (v7 & 3) * 16);
    q0 = ap_ld_u128((char *)G + (v10 & 3) * 16);
    { ap_u256 w = ap_ld_u256((char *)G + (v9 & 1) * 32); w[2] = v16; ap_st_u256((char *)G + (v18 & 1) * 32, w); v0 = ap_pack_64_16(w); }
    v19 = ap_xnor_u32(v20, v22);
  }
  for (int i37 = 0; i37 < nlim; i37++) {
    v4 = ap_vsub_rep_vi32(v18, v9);
    { long long ix = 24; v29 = ap_xor_i64(v21, ap_ldpi_u8((char *)G, &ix, 3)); v20 = ap_add_i64(v10, ix); }
    v13 = ap_vreduce_add_vi8(v29);
    v23 = ap_or_i64(v29, v14);
    v3 = ap_xnor_u64(v29, v5);
    v7 = ap_add_u4(v25, v4);
    ;
  }
  v27 = ap_pack_64_32(v25, v3);
  q3 = ap_ld_u128((char *)G + (v19 & 3) * 16);
  v13 = ap_or_u16(v11, v17);
  for (int i46 = 0; i46 < nloop; i46++) {
    v15 = ap_div_i8(v18, ((v17) & 7) | 1);
    v23 = ap_ld_i8((char *)G + ((v16 & 7) * 8 + 0));
    v13 = ap_addi_i16(v7, -305419896);
    v14 = ap_vmul_rep_vu8(v26, v5);
    v10 = ap_vmul_vi16(v21, v0);
    v6 = ap_dot_acc_vu16(v17, v23, v23);
    v8 = ap_abs_vi8(v10);
    ap_st_u128((char *)G + (v25 & 3) * 16, q0);
    ap_st_i8((char *)G + ((v0 & 3) * 8 + 2), v0);
  }
  v23 = ap_sub_i32(v19, v16);
  for (int i56 = 0; i56 < nloop; i56++) {
    v9 = (ap_word)((unsigned long long)(v19) * (unsigned long long)(v14) + 0ULL);
    v2 = ap_vsub_vi8(v10, v3);
    v11 = ap_vreduce_add_vu8(v11);
    v6 = ap_or_u4(v5, v10);
    v18 = ap_shr_u64(v25, (v1) & 7);
  }
  for (int i61 = 0; i61 < 8; i61++) {
    v2 = ap_nor_i64(v3, v6);
    v9 = ap_dot_vu16(v2, v8);
    v2 = ap_cmov_lt_u4(v1, v13, v16);
    v17 = ap_sub_i8(v3, v27);
    v6 = ap_nand_u4(v24, v13);
    v8 = ap_mul_i16(v11, v24);
    v29 = ap_ld_be32((char *)G + (((v27 & 7) * 8) + 0));
    v26 = ap_slice(v27, 63, 40);
    v0 = ap_vsub_vi16(v16, v6);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
