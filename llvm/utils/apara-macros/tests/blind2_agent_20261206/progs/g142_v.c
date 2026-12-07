#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[34]; int nloop = 40, nlim = 10;
static volatile const long long INIT[46] = {(long long)0x5b9ce4105867873bULL,-32,(long long)0x2bf79ae74af06404ULL,(long long)0xde51dbf334f9fa10ULL,-261,(long long)0x197a5c7cef89ba2aULL,233,(long long)0x10d5bff0e7fdcda9ULL,(long long)0xa4063368d1955dd0ULL,-178,(long long)0xf1245d02b603f96aULL,151,(long long)0x3dee0e85c8afc4a1ULL,32,-187,(long long)0xb605692e44ab0659ULL,(long long)0xfe7e822b07e0da7eULL,(long long)0x80ca197f3c681af1ULL,(long long)0x1d17bd58bcc8eab8ULL,(long long)0x2debc6480e2136aeULL,(long long)0x2eac760c20085d5fULL,(long long)0x3510f998999ccebfULL,(long long)0xfc6edbc1448f9309ULL,(long long)0xc02b3399b986c50ULL,-60,(long long)0x4939c332f8c9a24aULL,(long long)0x7d492c9e134da720ULL,(long long)0x588102fa37e295a2ULL,-135,-215,272,129,130,202,-261,-224,-257,(long long)0xc48952d19c3697abULL,(long long)0x12bc1c759f83078dULL,(long long)0xf6481616e036dd51ULL,215,-166,(long long)0xcea0e436c77f510bULL,(long long)0xd11abf9973e49376ULL,-278,-70};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_and_u64(v2, v2);
  v3 = ap_sub_u64(v2, v3);
  v3 = ap_or_u16(v0, v0);
  v1 = ap_nand_u64(v0, v2);
  v2 = ap_mul_i64(v0, v3);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_nor_i64(v1, v1);
  v1 = ap_xnor_i8(v1, v3);
  v1 = ap_sub_u4(v3, v3);
  v3 = ap_xnor_u8(v2, v0);
  v3 = ap_add_u4(v3, v2);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v16 = ap_addi_u4(v25, 255);
  for (int i1 = 0; i1 < nloop; i1++) {
    v28 = ap_add_u16(v12, v19);
    ap_st_u64((char *)G + ((v25 & 7) * 8 + 0), v14);
    v17 = ap_div_i8(v10, ((v8) & 7) | 1);
    v17 = ap_cmov_ge_u4(v20, v7, v22);
    v22 = ap_cmov_ge_u8(v2, v22, v22);
    v24 = ap_dot_acc_vi8(v3, v22, v1);
    ;
  }
  v25 = ap_vmul_rep_vu16(v26, v24);
  ap_st_u128((char *)G + (v10 & 3) * 16, q2);
  v0 = ap_sub_u4(v1, v10);
  { long long ix = 120; for (int j = 0; j < 15; j++) { v25 = ap_xor_i64(v1, ap_ldpi_i64((char *)G, &ix, -1)); v28 = ap_xor_i64(v11, j); } }
  { long long ix = 0; for (int j = 0; j < 10; j++) { v6 = ap_add_i64(v27, ap_ldpi_i32((char *)G, &ix, 3)); v7 = ap_xor_i64(v4, j); } }
  v17 = ap_vsub_rep_vu8(v20, v18);
  { long long ix = 0; for (int j = 0; j < 9; j++) { v14 = ap_add_i64(v21, ap_ldpi_u16((char *)G, &ix, 3)); v20 = ap_xor_i64(v10, j); } }
  v28 = ap_add_i4(v17, v17);
  for (int i15 = 0; i15 < nlim; i15++) {
    ap_st_i32((char *)G + ((v5 & 15) * 8 + 4), v8);
    v19 = (ap_word)((unsigned long long)(v20) * (unsigned long long)(v6) + 65535ULL);
    v16 = ap_dot_acc_vi4(v0, v18, v25);
    v13 = ap_pack_64_32(v2, v17);
    v5 = ap_xor_u4(v8, v26);
    { ap_u256 w = ap_ld_u256((char *)G + (v25 & 1) * 32); w[2] = v0; ap_st_u256((char *)G + (v19 & 1) * 32, w); v16 = ap_pack_64_16(w); }
    ap_st_u128((char *)G + (v20 & 3) * 16, q3);
  }
  v12 = ap_xnor_i64(v2, v26);
  for (int i23 = 0; i23 < 33; i23++) {
    v0 = ap_mul_i16(v4, v29);
    v28 = ap_abs_vi8(v27);
    v8 = ap_addi_i8(v3, -1);
    v24 = ap_xnor_u8(v12, v9);
    v3 = ap_slice(v7, 1, 0);
    v23 = ap_mul_i64(v27, v21);
    v0 = ap_div_u16(v12, ((v11) & 7) | 1);
    v29 = ap_addi_u8(v8, -32768);
  }
  if ((v13 & 3) == 1) { v1 = ap_add_i64(v28, v26); } else { v2 = ap_xor_i64(v6, v17); }
  v11 = ap_xnor_u32(v28, v24);
  v16 = ap_shl_u4(v27, (v0) & 7);
  v20 = ap_shr_u4(v13, (v7) & 7);
  v12 = ap_xnor_i32(v7, v22);
  v1 = ap_dot_vi4(v25, v9);
  v14 = ap_sub_u32(v3, v13);
  v4 = ap_vreduce_min_vu4(v7);
  { long long ix = 0; for (int j = 0; j < 17; j++) { v15 = ap_mul_i64(v27, ap_ldpi_i16((char *)G, &ix, 2)); v21 = ap_add_i32(v10, j); } }
  { long long ix = 120; for (int j = 0; j < 5; j++) { v9 = ap_add_i64(v16, ap_ldpi_i64((char *)G, &ix, -3)); v26 = ap_add_i32(v6, j); } }
  v29 = ap_shr_u8(v28, (v4) & 7);
  q3[0] = v2; v5 = ap_xor_i64(q0[0], v0);
  v21 = ap_cmov_ge_i4(v28, v16, v12);
  v26 = ap_nor_i16(v7, v16);
  v15 = ap_xor_i4(v12, v9);
  v29 = ap_or_u8(v25, v7);
  v4 = ap_div_i8(v22, ((v15) & 7) | 1);
  { long long ix = 0; for (int j = 0; j < 8; j++) { v7 = ap_xor_i64(v6, ap_ldpi_u32((char *)G, &ix, 2)); v15 = ap_add_i32(v26, j); } }
  v28 = ap_addi_i64(v14, -32768);
  v17 = ap_addi_i64(v23, 128);
  for (int i51 = 0; i51 < nloop; i51++) {
    v4 = ap_add_i16(v5, v0);
    v25 = ap_vreduce_max_vi32(v21);
    v18 = ap_vcast_vi16_from_vu16(v9);
    v24 = ap_cmov_lt_i32(v27, v14, v6);
    v5 = ap_xnor_u32(v2, v24);
    v27 = ap_nor_i64(v21, v12);
    v12 = ap_vsub_rep_vu16(v12, v20);
    q0 = ap_ld_u128((char *)G + (v2 & 3) * 16);
    v23 = ap_dot_vu16(v10, v18);
    v29 = ap_vreduce_min_vu4(v27);
  }
  v21 = ap_ld_be32((char *)G + (((v15 & 7) * 8) + 0));
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
