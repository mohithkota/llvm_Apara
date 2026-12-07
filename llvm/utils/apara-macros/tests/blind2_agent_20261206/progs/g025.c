#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[28]; int nloop = 2, nlim = 2;
static const long long INIT[40] = {-257,-39,(long long)0x6c90847f9092a4d9ULL,(long long)0x1fd8218adbcf34d8ULL,(long long)0xd50db719ba9e5c47ULL,(long long)0xcb61c8adf6a6c411ULL,23,-115,(long long)0x782a3ae88384a7f7ULL,(long long)0xf91d8131e220bb92ULL,-200,64,(long long)0xad16dc33307c4826ULL,(long long)0x128c999d75f34990ULL,(long long)0x11c120289025de04ULL,(long long)0xbab8ab0a20884f39ULL,-259,(long long)0xd132983b13cab901ULL,(long long)0x6c997ce6c5b14c92ULL,157,(long long)0x9c80eef27e7fafddULL,(long long)0x7139d0da7b94c216ULL,(long long)0x7eafa663d0fb6e34ULL,(long long)0xfcb87ed20c38acb6ULL,(long long)0x6076cc87d07f6a0aULL,168,(long long)0x3839653df0018da4ULL,(long long)0x59b7893b93839013ULL,-167,(long long)0xaf3b59213be4bf02ULL,(long long)0xc1682f09a2bd033eULL,(long long)0x25a78d7fecc8efe0ULL,82,(long long)0x9249d4bda195b8f4ULL,253,(long long)0x4dc41d915e88d1aeULL,(long long)0x751fcbb87f07bd70ULL,(long long)0x72c146506c03cf22ULL,(long long)0xfc7482528091fa49ULL,-31};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v0 = ap_and_u64(v5, v23);
  v1 = ap_dot_acc_vu4(v1, v16, v5);
  v10 = ap_mul_u64(v2, v3);
  { ap_u256 w = ap_ld_u256((char *)G + (v22 & 1) * 32); w[1] = v17; ap_st_u256((char *)G + (v11 & 1) * 32, w); v4 = ap_pack_64_16(w); }
  v6 = ap_sub_u64(v17, v22);
  ap_st_i32((char *)G + ((v2 & 3) * 8 + 0), v10);
  v22 = ap_dot_vi32(v2, v22);
  v9 = ap_or_u4(v8, v8);
  for (int i8 = 0; i8 < nlim; i8++) {
    v9 = ap_or_i4(v2, v23);
    v15 = ap_cmov_lt_i16(v1, v7, v15);
    v9 = ap_vreduce_min_vi4(v4);
    v1 = ap_vsub_vi8(v20, v3);
    ap_st_u128((char *)G + (v18 & 3) * 16, q3);
  }
  ap_st_i16((char *)G + ((v22 & 15) * 8 + 4), v9);
  { long long ix = 40; v3 = ap_xor_i64(v3, ap_ldpi_i8((char *)G, &ix, 1)); v17 = ap_add_i64(v19, ix); }
  for (int i15 = 0; i15 < 6; i15++) {
    v6 = ap_sub_i8(v2, v15);
    q3[1] = v23; v23 = ap_xor_i64(q1[1], v22);
    v2 = ap_vadd_vi8(v9, v23);
    q1 = ap_ld_u128((char *)G + (v5 & 3) * 16);
    v23 = ap_nor_i8(v14, v2);
  }
  v4 = ap_addi_i16(v16, 5);
  ap_st_i64((char *)G + ((v2 & 7) * 8 + 0), v4);
  v13 = ap_shl_i16(v1, (v10) & 7);
  v6 = ap_vcast_vu32_from_vi32(v10);
  v1 = ap_cmov_lt_u16(v6, v11, v20);
  v3 = ap_add_i8(v17, v12);
  v13 = ap_ld_i32((char *)G + ((v11 & 7) * 8 + 0));
  v13 = ap_shl_i8(v15, (v14) & 7);
  v0 = ap_cmov_ge_i64(v13, v0, v2);
  v1 = ap_add_i8(v15, v1);
  v3 = ap_xnor_i64(v16, v12);
  v18 = ap_vsub_rep_vi16(v5, v16);
  v13 = ap_add_u8(v1, v16);
  v4 = (ap_word)((unsigned long long)(v3) * (unsigned long long)(v15) + 100ULL);
  v17 = ap_or_u64(v14, v17);
  ap_st_u32((char *)G + ((v18 & 15) * 8 + 0), v16);
  if (v3 < -2) {
    v4 = ap_ld_u16((char *)G + ((v4 & 7) * 8 + 0));
    v22 = ap_shr_i64(v13, (v20) & 7);
    v22 = ap_vreduce_max_vu32(v0);
  } else {
    ap_st_i8((char *)G + ((v7 & 7) * 8 + 4), v22);
  }
  if (v11 == -5) {
    v19 = ap_sub_i4(v13, v15);
    v4 = ap_cmov_le_i32(v0, v17, v5);
    v17 = ap_cmov_le_i4(v20, v17, v14);
  } else {
    v1 = ap_div_i64(v7, ((v0) & 7) | 1);
    ap_st_u128((char *)G + (v13 & 3) * 16, q3);
  }
  v18 = ap_nor_i64(v2, v10);
  v23 = ap_cmov_lt_u16(v9, v8, v7);
  v8 = ap_xor_i16(v1, v19);
  v19 = ap_vmul_vi16(v0, v22);
  for (int i49 = 0; i49 < nloop; i49++) {
    v2 = ap_vreduce_add_vu8(v15);
    v11 = ap_addi_u64(v20, 100);
    if ((v5 & 7) == 0) { v5 = ap_add_i64(v5, v17); } else { v7 = ap_xor_i64(v21, v13); }
    v21 = ap_shl_i32(v18, (v22) & 7);
    v8 = (ap_word)((unsigned long long)(v3) * (unsigned long long)(v10) + 127ULL);
    v18 = ap_ld_u64((char *)G + ((v20 & 7) * 8 + 0));
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
