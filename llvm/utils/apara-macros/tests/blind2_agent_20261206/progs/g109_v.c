#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[20]; int nloop = 38, nlim = 28;
static volatile const long long INIT[32] = {(long long)0x3a47d86019fbf155ULL,(long long)0x4c7c1dfcf4d4abc8ULL,(long long)0x14013f0484d4d859ULL,161,(long long)0xd6c686a16d937da6ULL,15,261,24,(long long)0xa0e7df3b2c5c5e3fULL,45,-160,(long long)0xfd414c222e0f1a5fULL,(long long)0xaa693409a9b362aeULL,-153,(long long)0x2f2da295274112b6ULL,(long long)0x6c29752f7c371bcULL,(long long)0xa2d0b63c639896e0ULL,(long long)0xd77c061dfbb36809ULL,-79,238,(long long)0xcbbce108d17d5a2fULL,(long long)0xc8a88e8e19fedbaULL,(long long)0x9609d84b5a208051ULL,192,-239,(long long)0x4ef201597a9d774eULL,-108,(long long)0x3a3c3d4165878a1bULL,206,(long long)0xdacc5e7e7e6024e0ULL,(long long)0x9424dc234fa0f841ULL,254};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v2 = ap_cmov_eq_u4(v7, v1, v8);
  v5 = ap_shl_u4(v8, (v4) & 7);
  for (int i2 = 0; i2 < 33; i2++) {
    v13 = ap_vreduce_min_vi8(v2);
    v4 = ap_add_i32(v15, v14);
    v5 = ap_vcast_vi8_from_vu8(v0);
    v4 = ap_slice(v5, 19, 3);
    v15 = ap_mul_i8(v12, v5);
    v2 = ap_ld_i8((char *)G + ((v7 & 3) * 8 + 0));
    v13 = ap_shl_i16(v6, (v0) & 7);
  }
  v8 = ap_addi_i32(v8, 100);
  v7 = ap_xor_i32(v15, v2);
  v1 = v4 ^ ap_set(5, 32098);
  v3 = ap_slice(v8, 13, 2);
  v5 = ap_ld_be32((char *)G + (((v10 & 7) * 8) + 0));
  v0 = ap_vreduce_min_vi4(v0);
  q2 = ap_ld_u128((char *)G + (v1 & 3) * 16);
  { long long ix = 127; for (int j = 0; j < 26; j++) { v10 = ap_sub_i64(v2, ap_ldpi_i8((char *)G, &ix, -1)); v3 = ap_xor_i64(v1, j); } }
  { long long ix = 0; for (int j = 0; j < 12; j++) { v9 = ap_add_i64(v11, ap_ldpi_i16((char *)G, &ix, 3)); v12 = ap_add_i32(v1, j); } }
  v5 = ap_vcast_vu16_from_vi16(v2);
  v2 = ap_pack_64_32(v8, v13);
  for (int i20 = 0; i20 < nlim; i20++) {
    v10 = ap_cmov_ne_u8(v13, v9, v13);
    v1 = ap_vmul_rep_vu32(v6, v10);
    v13 = (ap_word)((unsigned long long)(v8) * (unsigned long long)(v2) + 305419896ULL);
    v0 = ap_cmov_eq_i16(v8, v8, v13);
    v9 = ap_vreduce_min_vu4(v11);
    v3 = ap_xor_i8(v12, v2);
    v8 = ap_div_u32(v6, ((v6) & 7) | 1);
    v11 = ap_slice(v14, 1, 0);
    ;
  }
  { long long ix = 24; v7 = ap_xor_i64(v10, ap_ldpi_i8((char *)G, &ix, 1)); v2 = ap_add_i64(v12, ix); }
  for (int i29 = 0; i29 < nloop; i29++) {
    v4 = ap_abs_vi32(v0);
    v3 = (ap_word)((unsigned long long)(v5) * (unsigned long long)(v11) + 32767ULL);
    v9 = ap_vsub_vi32(v4, v12);
    v11 = ap_vsub_vu8(v0, v13);
    v5 = ap_nand_i64(v4, v13);
    v6 = ap_ld_i8((char *)G + ((v9 & 3) * 8 + 0));
    v11 = ap_vadd_vi16(v12, v1);
    ;
  }
  for (int i36 = 0; i36 < nlim; i36++) {
    v1 = ap_ld_be64((char *)G + (((v8 & 7) * 8) + 0));
    v7 = ap_vreduce_max_vi16(v5);
    v4 = ap_shr_u4(v6, (v12) & 7);
    v5 = ap_vmul_vu8(v2, v9);
    v9 = v5 ^ ap_set(4, 42872);
    ;
  }
  v4 = ap_ld_u8((char *)G + ((v13 & 15) * 8 + 0));
  v13 = ap_add_u32(v8, v8);
  for (int i43 = 0; i43 < nloop; i43++) {
    v8 = ap_vadd_vu32(v10, v3);
    v3 = ap_shl_u64(v8, (v15) & 7);
    v5 = ap_ld_be32((char *)G + (((v13 & 7) * 8) + 0));
    v0 = ap_xnor_i32(v6, v10);
    v1 = ap_dot_acc_vu8(v7, v14, v10);
    v6 = ap_vsub_vi8(v14, v4);
    v8 = ap_ld_be32((char *)G + (((v2 & 7) * 8) + 0));
  }
  v12 = ap_xor_u64(v8, v10);
  v2 = ap_nor_u64(v3, v3);
  v2 = ap_vreduce_add_vi4(v4);
  v9 = (ap_word)((unsigned long long)(v14) * (unsigned long long)(v8) + 1ULL);
  ap_st_i16((char *)G + ((v5 & 7) * 8 + 4), v4);
  v15 = ap_cmov_lt_i32(v8, v3, v0);
  for (int i56 = 0; i56 < nloop; i56++) {
    ap_st_u8((char *)G + ((v2 & 3) * 8 + 2), v8);
    v8 = ap_vsub_vi32(v4, v13);
    if ((v11 & 1) == 1) { v8 = ap_add_i64(v13, v2); } else { v2 = ap_xor_i64(v0, v14); }
    v14 = ap_ld_be32((char *)G + (((v7 & 7) * 8) + 0));
    v9 = ap_vreduce_max_vi16(v4);
    v8 = ap_slice(v12, 1, 0);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15;
  OUT[16] = q0[0] ^ q1[1]; OUT[17] = q2[0] ^ (q3[1] >> 3); return 0; }
