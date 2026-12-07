#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[14]; int nloop = 35, nlim = 36;
static const long long INIT[26] = {(long long)0xb13214a13620e943ULL,(long long)0x47da3290c07dbce8ULL,-234,(long long)0xc85744abf61f29c6ULL,(long long)0xa45de8c6fd459cdeULL,(long long)0x1a98b360c5f54d89ULL,-14,263,(long long)0xa377b3abd3f1c2d8ULL,86,76,77,(long long)0xa743aaddfb12b9eaULL,(long long)0x3f0a41e80e708057ULL,(long long)0xc1c4b4ef2feffa2bULL,(long long)0x46b668cc0d9cc94eULL,253,-282,(long long)0xf1fda339a259b52fULL,(long long)0xfa446fad1b7420c7ULL,46,(long long)0xf30b5eeaebbf8742ULL,209,58,(long long)0x8ec31a9a06011dfdULL,-86};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v2 = ap_ld_be64((char *)G + (((v6 & 7) * 8) + 0));
  v2 = ap_div_i16(v1, ((v1) & 7) | 1);
  v9 = ap_div_i64(v6, ((v9) & 7) | 1);
  v3 = ap_vcast_vu32_from_vi32(v8);
  v5 = ap_and_u64(v2, v3);
  { long long ix = 0; for (int j = 0; j < 15; j++) { v9 = ap_sub_i64(v2, ap_ldpi_u32((char *)G, &ix, 2)); v4 = ap_add_i32(v6, j); } }
  v5 = ap_sub_u4(v9, v5);
  v4 = ap_cmov_lt_u16(v5, v4, v3);
  { long long ix = 124; for (int j = 0; j < 8; j++) { v5 = ap_mul_i64(v3, ap_ldpi_u32((char *)G, &ix, -3)); v7 = ap_xor_i64(v8, j); } }
  { long long ix = 126; for (int j = 0; j < 22; j++) { v0 = ap_mul_i64(v6, ap_ldpi_u16((char *)G, &ix, -1)); v8 = ap_add_i32(v9, j); } }
  v0 = ap_vcast_vu32_from_vi32(v8);
  v2 = ap_vcast_vi16_from_vu16(v2);
  v2 = ap_shl_u8(v9, (v9) & 7);
  { long long ix = 120; for (int j = 0; j < 5; j++) { v8 = ap_sub_i64(v9, ap_ldpi_i64((char *)G, &ix, -3)); v5 = ap_add_i32(v8, j); } }
  v3 = ap_vreduce_max_vi8(v6);
  { long long ix = 124; for (int j = 0; j < 10; j++) { v7 = ap_mul_i64(v9, ap_ldpi_u32((char *)G, &ix, -3)); v9 = ap_add_i32(v0, j); } }
  v9 = ap_nor_i16(v1, v1);
  v7 = ap_nand_u4(v8, v7);
  v5 = ap_div_i64(v5, ((v4) & 7) | 1);
  v4 = ap_sub_u64(v6, v4);
  v9 = ap_slice(v3, 11, 10);
  v9 = ap_sub_i4(v6, v7);
  v3 = ap_div_i16(v8, ((v3) & 7) | 1);
  v9 = ap_cmov_gt_i16(v0, v8, v9);
  for (int i24 = 0; i24 < nlim; i24++) {
    v1 = (ap_word)((unsigned long long)(v3) * (unsigned long long)(v3) + 128ULL);
    v5 = ap_addi_i8(v5, -32768);
    v0 = ap_add_i32(v0, v2);
    q2 = ap_ld_u128((char *)G + (v2 & 3) * 16);
  }
  v8 = ap_dot_acc_vu16(v7, v8, v5);
  v5 = ap_shr_i16(v1, (v3) & 7);
  v1 = ap_vadd_rep_vi32(v2, v4);
  for (int i31 = 0; i31 < 8; i31++) {
    v8 = ap_dot_acc_vi8(v5, v6, v7);
    ap_st_u128((char *)G + (v0 & 3) * 16, q1);
    v5 = ap_vcast_vu16_from_vi16(v1);
    v3 = ap_xor_u8(v1, v7);
    v4 = ap_cmov_le_u8(v1, v1, v2);
    v9 = ap_sub_i4(v9, v2);
    { ap_u256 w = ap_ld_u256((char *)G + (v5 & 1) * 32); w[2] = v9; ap_st_u256((char *)G + (v2 & 1) * 32, w); v8 = ap_pack_64_16(w); }
    v2 = ap_xor_i8(v6, v8);
    v7 = ap_addi_u4(v8, 65535);
    ;
  }
  v5 = ap_sub_u32(v8, v6);
  for (int i41 = 0; i41 < 8; i41++) {
    v6 = ap_vreduce_min_vi4(v7);
    v1 = ap_ld_be32(H + ((v9 & 7) * 4));
    v5 = ap_ld_i32((char *)G + ((v4 & 3) * 8 + 0));
    v3 = ap_or_u64(v0, v6);
    q2 = ap_ld_u128((char *)G + (v5 & 3) * 16);
    v9 = ap_dot_acc_vu16(v1, v9, v8);
    v8 = ap_addi_u16(v5, 0);
    v9 = ap_and_i64(v3, v6);
    v3 = ap_xor_i4(v7, v6);
    v5 = ap_addi_u16(v2, 100);
  }
  for (int i51 = 0; i51 < nlim; i51++) {
    v7 = ap_slice(v0, 9, 9);
    v5 = ap_vcast_vu8_from_vi8(v1);
    ap_st_u8((char *)G + ((v9 & 3) * 8 + 0), v7);
    v8 = ap_shl_i32(v1, (v0) & 7);
    v6 = ap_vcast_vu32_from_vi32(v7);
    v3 = ap_ld_u16((char *)G + ((v5 & 15) * 8 + 0));
    v7 = ap_ld_be64((char *)G + (((v9 & 7) * 8) + 0));
    ;
  }
  v4 = ap_shl_i64(v0, (v1) & 7);
  for (int i59 = 0; i59 < 12; i59++) {
    v8 = v5 ^ ap_set(6, 36783);
    v5 = ap_xnor_u64(v6, v7);
    ap_st_u64((char *)G + ((v5 & 7) * 8 + 0), v6);
    v6 = ap_ld_i16((char *)G + ((v0 & 3) * 8 + 4));
    v1 = ap_vreduce_max_vi8(v8);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9;
  OUT[10] = q0[0] ^ q1[1]; OUT[11] = q2[0] ^ (q3[1] >> 3); return 0; }
