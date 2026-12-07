#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[14]; int nloop = 38, nlim = 11;
static volatile const long long INIT[26] = {58,(long long)0x1c26ffa8ccce240cULL,(long long)0xbc991c531484f407ULL,(long long)0xa8a82a070c425b3fULL,-91,(long long)0xd6c2703c4f353a13ULL,-92,-156,(long long)0x5ebc64cb58d548aaULL,-85,(long long)0x8e2eac2a760b3c5eULL,(long long)0xd169a3f8cad5e297ULL,(long long)0xa606e864db427e48ULL,-116,(long long)0x25c9686f65408c73ULL,279,(long long)0xd75739f82ac177c6ULL,(long long)0x3cbac810aa6bb2bdULL,96,(long long)0xc1c1aef28dcfc5fbULL,-47,219,46,(long long)0x8adfffdc57e06e14ULL,71,111};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_sub_i64(v3, v2);
  v2 = ap_xnor_u16(v2, v1);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  { long long ix = 124; for (int j = 0; j < 25; j++) { v9 = ap_xor_i64(v4, ap_ldpi_u32((char *)G, &ix, -1)); v8 = ap_add_i32(v9, j); } }
  v8 = ap_abs_vi8(v1);
  v6 = ap_nor_i8(v2, v9);
  v2 = ap_slice(v0, 4, 3);
  ap_st_i8((char *)G + ((v3 & 3) * 8 + 2), v1);
  { long long ix = 127; for (int j = 0; j < 11; j++) { v6 = ap_add_i64(v8, ap_ldpi_i8((char *)G, &ix, -1)); v6 = ap_xor_i64(v7, j); } }
  v3 = ap_vreduce_min_vi32(v6);
  for (int i7 = 0; i7 < nlim; i7++) {
    v3 = ap_addi_i8(v3, 0);
    v4 = ap_vadd_vi32(v4, v0);
    q2 = ap_ld_u128((char *)G + (v3 & 3) * 16);
    v3 = ap_vadd_vu32(v4, v0);
    ap_st_u16((char *)G + ((v5 & 15) * 8 + 6), v0);
    v1 = ap_vcast_vu8_from_vi8(v0);
    v5 = ap_pack_64_32(v8, v2);
    v5 = ap_add_i4(v8, v6);
    v3 = ap_nor_u16(v3, v2);
    v1 = ap_cmov_lt_u32(v7, v2, v6);
  }
  v1 = ap_or_i16(v9, v9);
  for (int i18 = 0; i18 < nlim; i18++) {
    v0 = ap_shl_i8(v7, (v6) & 7);
    v1 = ap_mul_u16(v1, v4);
    v9 = ap_slice(v2, 12, 8);
    v2 = ap_xnor_u64(v2, v5);
    v1 = ap_vcast_vu16_from_vi16(v7);
    v3 = ap_ld_i16((char *)G + ((v4 & 3) * 8 + 4));
    v8 = ap_add_i32(v1, v8);
    v7 = ap_nand_i4(v5, v8);
    v8 = ap_vreduce_add_vu32(v9);
    ;
  }
  v0 = ap_dot_acc_vi8(v9, v3, v7);
  v5 = ap_and_u4(v1, v4);
  { long long ix = 0; for (int j = 0; j < 5; j++) { v3 = ap_sub_i64(v1, ap_ldpi_i64((char *)G, &ix, 3)); v2 = ap_xor_i64(v9, j); } }
  v6 = ap_cmov_ne_i32(v1, v1, v5);
  v7 = ap_shl_i8(v0, (v3) & 7);
  v7 = ap_add_u32(v5, v0);
  { long long ix = 0; for (int j = 0; j < 9; j++) { v3 = ap_sub_i64(v4, ap_ldpi_u8((char *)G, &ix, 1)); v3 = ap_xor_i64(v6, j); } }
  ap_st_u128((char *)G + (v4 & 3) * 16, q2);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9;
  OUT[10] = q0[0] ^ q1[1]; OUT[11] = q2[0] ^ (q3[1] >> 3); return 0; }
