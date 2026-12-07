#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[28]; int nloop = 29, nlim = 30;
static const long long INIT[40] = {(long long)0x34b7407f504511ecULL,-103,(long long)0x3b0907c2a9cf4013ULL,-255,(long long)0x685253442a15ad12ULL,(long long)0xd958e02d3802f8bdULL,(long long)0x48099ed49e94ba7aULL,(long long)0x8d1f5cf690bbeaefULL,(long long)0x6846135e377236d2ULL,(long long)0x7076a46904b9e483ULL,51,(long long)0x6730712091f01874ULL,(long long)0x89721e01aaffd801ULL,(long long)0xffb59c13567b4bb7ULL,87,(long long)0x390448bfd0ba3d5dULL,(long long)0xc26c7e910eb5f614ULL,189,-29,(long long)0xdcc298e3f85e374fULL,(long long)0xc017312d270f75d8ULL,178,176,-290,(long long)0x80ca3b8450221fe0ULL,93,(long long)0x78ec5807bccc8a1eULL,43,(long long)0x118965a9b4657936ULL,-241,(long long)0x8d0a68dabbf42f88ULL,(long long)0x87106497b54a5dd3ULL,-290,(long long)0x567fa409736f8334ULL,(long long)0xc8b30e7a91120c6bULL,31,-76,(long long)0x26cd0bc836844c30ULL,(long long)0x1b6dfe70050d3a9eULL,199};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_mul_u32(v0, v0);
  v2 = ap_xor_i32(v1, v3);
  v2 = ap_sub_i64(v2, v1);
  v1 = ap_nor_u32(v2, v3);
  v2 = ap_nor_i8(v2, v1);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v17 = ap_vadd_rep_vu8(v11, v18);
  { long long ix = 126; for (int j = 0; j < 20; j++) { v14 = ap_xor_i64(v17, ap_ldpi_u16((char *)G, &ix, -3)); v14 = ap_add_i32(v13, j); } }
  v21 = ap_xnor_i8(v15, v22);
  for (int i3 = 0; i3 < nloop; i3++) {
    v1 = ap_dot_acc_vi32(v12, v12, v8);
    v23 = ap_vsub_vi8(v8, v21);
    v18 = ap_vreduce_min_vu4(v9);
    v2 = ap_vmul_rep_vi16(v11, v23);
  }
  v19 = ap_shl_i32(v9, (v9) & 7);
  v20 = ap_dot_vi32(v10, v16);
  { ap_u256 w = ap_ld_u256((char *)G + (v7 & 1) * 32); w[1] = v13; ap_st_u256((char *)G + (v20 & 1) * 32, w); v6 = ap_pack_64_16(w); }
  v14 = ap_slice(v5, 33, 2);
  ap_st_u16((char *)G + ((v12 & 3) * 8 + 4), v16);
  v13 = ap_ld_i8((char *)G + ((v15 & 7) * 8 + 0));
  v15 = ap_add_u4(v11, v19);
  { long long ix = 0; for (int j = 0; j < 9; j++) { v23 = ap_mul_i64(v3, ap_ldpi_i64((char *)G, &ix, 1)); v22 = ap_xor_i64(v20, j); } }
  v20 = ap_vcast_vi16_from_vu16(v16);
  v2 = ap_add_i16(v0, v12);
  v8 = ap_pack_64_32(v9, v21);
  v8 = ap_and_u4(v0, v6);
  for (int i19 = 0; i19 < nlim; i19++) {
    v6 = ap_add_u32(v17, v20);
    v8 = ap_vadd_rep_vi8(v10, v18);
    v17 = ap_vreduce_min_vu16(v2);
    v3 = ap_vcast_vi16_from_vu16(v6);
    v16 = v1 ^ ap_set(2, 31333);
  }
  { long long ix = 124; for (int j = 0; j < 9; j++) { v21 = ap_mul_i64(v20, ap_ldpi_i32((char *)G, &ix, -2)); v23 = ap_xor_i64(v17, j); } }
  v19 = ap_dot_vi16(v22, v19);
  v21 = ap_cmov_lt_i32(v19, v5, v0);
  for (int i27 = 0; i27 < nloop; i27++) {
    v22 = ap_addi_i4(v0, 305419896);
    v14 = ap_or_i8(v10, v4);
    v20 = ap_vmul_rep_vu32(v18, v9);
    q0 = ap_ld_u128((char *)G + (v8 & 3) * 16);
    v8 = ap_vcast_vi8_from_vu8(v22);
    ;
  }
  { long long ix = 0; for (int j = 0; j < 20; j++) { v23 = ap_xor_i64(v13, ap_ldpi_u16((char *)G, &ix, 3)); v0 = ap_xor_i64(v7, j); } }
  v17 = (ap_word)((unsigned long long)(v14) * (unsigned long long)(v22) + 1ULL);
  v2 = ap_ld_be32(H + ((v9 & 7) * 4));
  for (int i35 = 0; i35 < 16; i35++) {
    v7 = ap_addi_i16(v15, 5);
    v6 = ap_shr_u32(v5, (v13) & 7);
    v19 = ap_vadd_vi32(v3, v0);
    v18 = ap_shl_u4(v0, (v18) & 7);
    v18 = ap_pack_64_32(v17, v14);
    v20 = ap_nand_i32(v14, v7);
    v18 = ap_cmov_lt_i32(v9, v12, v21);
    v3 = ap_cmov_eq_i8(v4, v22, v16);
    v22 = ap_slice(v11, 59, 43);
    v14 = ap_shr_i16(v17, (v7) & 7);
  }
  v19 = ap_pack_64_32(v2, v8);
  v3 = ap_vmul_rep_vi32(v16, v18);
  v3 = ap_and_u4(v2, v3);
  { long long ix = 0; for (int j = 0; j < 10; j++) { v19 = ap_sub_i64(v8, ap_ldpi_u32((char *)G, &ix, 3)); v22 = ap_xor_i64(v21, j); } }
  v14 = ap_or_u8(v7, v23);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
