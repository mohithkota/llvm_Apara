#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[34]; int nloop = 29, nlim = 2;
static const long long INIT[46] = {-176,289,-19,(long long)0xb5af2f9400dc7614ULL,52,(long long)0x6005e68e2dfba7d8ULL,-95,-29,261,69,(long long)0x383f738380c1a4cULL,(long long)0x5a6e972647f3c2c0ULL,(long long)0x4a9a34cb1687e458ULL,(long long)0x1834005e672b05a3ULL,-59,-177,(long long)0x6392b962ee892d14ULL,(long long)0x234900dc825fd335ULL,40,(long long)0x97ec3eac1863bfbeULL,(long long)0xf13de2f5c96f00f4ULL,(long long)0x928cf52cc75cd534ULL,(long long)0x276886c30bccd7d6ULL,(long long)0x6344a40e34da40f0ULL,(long long)0xf282ad8d44c721f5ULL,122,(long long)0x293512ab8bd91dcbULL,(long long)0xdce0f78f698b93b9ULL,128,111,(long long)0x8992edc8ff0a0615ULL,(long long)0x5027dbd880b32fe9ULL,117,-15,223,112,154,(long long)0xe6ea81947b5d87f8ULL,(long long)0x1cebb89d2167f54fULL,(long long)0xf1f07d0c03890b84ULL,-153,-295,140,-95,160,-152};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_mul_i16(v1, v1);
  v3 = ap_xnor_u4(v3, v3);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_and_i8(v0, v3);
  v0 = ap_xnor_i4(v1, v2);
  v0 = ap_add_i64(v1, v2);
  v1 = ap_and_i16(v1, v0);
  v3 = ap_and_u64(v0, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < nloop; i0++) {
    v15 = ap_pack_64_32(v13, v12);
    v16 = ap_xnor_u16(v19, v27);
    v7 = ap_cmov_lt_u16(v21, v29, v10);
    v17 = ap_or_u8(v5, v9);
    v20 = ap_vsub_rep_vi32(v0, v13);
    v26 = ap_ld_i32((char *)G + ((v19 & 15) * 8 + 0));
    ap_st_i32((char *)G + ((v29 & 7) * 8 + 0), v1);
  }
  v0 = ap_vreduce_add_vi16(v4);
  v13 = ap_dot_acc_vi16(v19, v27, v22);
  v3 = ap_xor_i64(v2, H[(v23 & 31)]);
  { long long ix = 126; for (int j = 0; j < 3; j++) { v15 = ap_xor_i64(v8, ap_ldpi_u16((char *)G, &ix, -1)); v9 = ap_add_i32(v6, j); } }
  v27 = ap_div_u16(v21, ((v28) & 7) | 1);
  { long long ix = 0; for (int j = 0; j < 9; j++) { v26 = ap_mul_i64(v3, ap_ldpi_i8((char *)G, &ix, 1)); v5 = ap_add_i32(v22, j); } }
  for (int i13 = 0; i13 < nloop; i13++) {
    v17 = ap_vcast_vu32_from_vi32(v24);
    v15 = ap_or_i16(v4, v27);
    v25 = ap_ld_i16((char *)G + ((v20 & 15) * 8 + 6));
    q0[0] = v27; v15 = ap_xor_i64(q2[0], v26);
  }
  v29 = ap_nand_u4(v29, v24);
  v26 = ap_xnor_u16(v26, v11);
  v21 = ap_vsub_rep_vu32(v26, v18);
  v15 = v29 ^ ap_set(1, 32377);
  { long long ix = 0; for (int j = 0; j < 5; j++) { v10 = ap_mul_i64(v27, ap_ldpi_u8((char *)G, &ix, 3)); v1 = ap_add_i32(v28, j); } }
  for (int i22 = 0; i22 < 8; i22++) {
    ap_st_i32((char *)G + ((v17 & 3) * 8 + 4), v7);
    v27 = ap_dot_vi16(v2, v12);
    v25 = ap_mul_i32(v20, v3);
    v8 = ap_ld_be64((char *)G + (((v18 & 7) * 8) + 0));
    v29 = ap_ld_i64((char *)G + ((v22 & 15) * 8 + 0));
    v25 = ap_ld_be32((char *)G + (((v28 & 7) * 8) + 0));
    v5 = h0(v11, v8);
    ap_st_i16((char *)G + ((v15 & 7) * 8 + 2), v14);
    v14 = ap_vreduce_min_vu4(v7);
    v27 = ap_nand_u8(v18, v3);
    ;
  }
  for (int i32 = 0; i32 < 16; i32++) {
    v29 = h1(v17, v20);
    ap_st_u128((char *)G + (v13 & 3) * 16, q0);
    v25 = ap_vsub_rep_vi8(v25, v6);
    v15 = ap_nor_u32(v17, v18);
    v26 = ap_cmov_gt_u16(v12, v28, v12);
    v5 = ap_and_i8(v18, v23);
    v9 = ap_vsub_vi32(v27, v7);
    ;
  }
  { ap_u256 w = ap_ld_u256((char *)G + (v9 & 1) * 32); w[1] = v0; ap_st_u256((char *)G + (v26 & 1) * 32, w); v14 = ap_pack_64_16(w); }
  v25 = ap_or_u8(v18, v16);
  v5 = ap_slice(v9, 41, 16);
  for (int i42 = 0; i42 < nlim; i42++) {
    v13 = ap_mul_i4(v18, v19);
    v11 = ap_ld_i64((char *)G + ((v17 & 3) * 8 + 0));
    v15 = ap_cmov_ge_u8(v25, v6, v27);
    v22 = ap_slice(v9, 52, 32);
    v26 = ap_pack_64_32(v17, v25);
    v4 = ap_addi_i4(v11, 65535);
    v17 = ap_vreduce_max_vu8(v12);
    v7 = ap_vreduce_max_vu8(v7);
    v27 = ap_vcast_vu16_from_vi16(v4);
    v18 = ap_cmov_ge_u8(v8, v10, v2);
    ;
  }
  v5 = ap_ld_be32((char *)G + (((v23 & 7) * 8) + 0));
  { long long ix = 0; for (int j = 0; j < 13; j++) { v4 = ap_add_i64(v23, ap_ldpi_u8((char *)G, &ix, 1)); v16 = ap_xor_i64(v19, j); } }
  ap_st_i8((char *)G + ((v11 & 15) * 8 + 7), v15);
  v10 = ap_addi_u64(v20, -32768);
  for (int i56 = 0; i56 < nloop; i56++) {
    v11 = ap_sub_i4(v24, v17);
    v15 = ap_shl_i4(v16, (v5) & 7);
    v12 = ap_addi_i32(v8, -100);
    v7 = ap_div_u4(v1, ((v22) & 7) | 1);
    v9 = (ap_word)((unsigned long long)(v21) * (unsigned long long)(v22) + 5ULL);
    ;
  }
  v17 = ap_vreduce_max_vi32(v18);
  v17 = ap_dot_acc_vi4(v0, v19, v12);
  v9 = ap_abs_vi16(v4);
  v15 = ap_div_u4(v4, ((v14) & 7) | 1);
  v16 = ap_cmov_ne_u32(v0, v13, v6);
  v25 = ap_addi_i16(v21, -100);
  v0 = ap_vreduce_mul_vu32(v10);
  v8 = ap_cmov_eq_i4(v17, v16, v20);
  v26 = ap_div_u4(v22, ((v6) & 7) | 1);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
