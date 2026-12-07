#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[10]; int nloop = 26, nlim = 1;
static volatile const long long INIT[22] = {(long long)0xadeed6440d9a30e1ULL,-285,(long long)0xb4ec64f9ffbcb46cULL,(long long)0x63517ffaa2e540ddULL,(long long)0xe4adbfba0cab9f9eULL,(long long)0x308778629a97b57fULL,120,-2,(long long)0x6c5ac63c8da5b19fULL,(long long)0xd8b16917dc3365dULL,273,(long long)0x2bde1a60de21d9a0ULL,-194,187,22,(long long)0xb107d4d224a75584ULL,(long long)0x4ea2507a145f913eULL,(long long)0x3abc855c24d6f5b4ULL,85,(long long)0xde2ad43afe3957dcULL,(long long)0xf6e3162c59ad2665ULL,186};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v5 = ap_cmov_ge_i64(v2, v5, v2);
  v3 = ap_vsub_rep_vi32(v2, v1);
  v2 = ap_dot_vi16(v1, v3);
  { long long ix = 120; for (int j = 0; j < 15; j++) { v4 = ap_sub_i64(v5, ap_ldpi_i64((char *)G, &ix, -1)); v5 = ap_xor_i64(v5, j); } }
  { long long ix = 124; for (int j = 0; j < 10; j++) { v2 = ap_sub_i64(v1, ap_ldpi_u32((char *)G, &ix, -3)); v4 = ap_xor_i64(v2, j); } }
  for (int i5 = 0; i5 < 33; i5++) {
    q3 = ap_ld_u128((char *)G + (v1 & 3) * 16);
    v1 = ap_pack_64_32(v2, v4);
    { long long ix = 32; v2 = ap_xor_i64(v4, ap_ldpi_u32((char *)G, &ix, 2)); v2 = ap_add_i64(v3, ix); }
    v5 = ap_ld_be32((char *)G + (((v0 & 7) * 8) + 0));
    v5 = ap_ld_u16((char *)G + ((v0 & 7) * 8 + 0));
    v3 = ap_vsub_rep_vu16(v3, v5);
    if ((v1 & 3) == 1) { v2 = ap_add_i64(v4, v3); } else { v5 = ap_xor_i64(v5, v3); }
    { long long ix = 64; v1 = ap_xor_i64(v1, ap_ldpi_u32((char *)G, &ix, -1)); v2 = ap_add_i64(v1, ix); }
    ;
  }
  q1 = ap_ld_u128((char *)G + (v1 & 3) * 16);
  for (int i14 = 0; i14 < nloop; i14++) {
    { ap_u256 w = ap_ld_u256((char *)G + (v5 & 1) * 32); w[0] = v5; ap_st_u256((char *)G + (v1 & 1) * 32, w); v5 = ap_pack_64_16(w); }
    v4 = ap_vsub_vi16(v0, v5);
    v5 = ap_dot_acc_vu16(v5, v5, v5);
    ap_st_u16((char *)G + ((v5 & 3) * 8 + 0), v0);
  }
  v3 = ap_slice(v4, 49, 39);
  v3 = ap_vcast_vi16_from_vu16(v1);
  v4 = ap_vreduce_max_vi4(v5);
  v1 = ap_xor_u64(v1, v4);
  { long long ix = 124; for (int j = 0; j < 17; j++) { v3 = ap_add_i64(v5, ap_ldpi_i32((char *)G, &ix, -1)); v1 = ap_add_i32(v0, j); } }
  for (int i23 = 0; i23 < nlim; i23++) {
    v0 = ap_shl_u32(v1, (v5) & 7);
    v2 = ap_or_u8(v4, v2);
    v3 = ap_ld_be64((char *)G + (((v4 & 7) * 8) + 0));
    v2 = ap_nor_i64(v2, v1);
    if ((v0 & 7) != 1) { v2 = ap_add_i64(v4, v2); } else { v3 = ap_xor_i64(v3, v4); }
    ap_st_u16((char *)G + ((v4 & 7) * 8 + 4), v5);
    v4 = ap_slice(v3, 22, 0);
  }
  v4 = ap_nand_i64(v1, v0);
  for (int i31 = 0; i31 < nlim; i31++) {
    v4 = ap_xor_i8(v0, v2);
    v2 = ap_vcast_vu32_from_vi32(v1);
    v1 = ap_mul_i16(v5, v0);
    v4 = v5 ^ ap_set(6, 27907);
    v0 = ap_dot_acc_vi8(v5, v3, v3);
    v0 = ap_div_u4(v0, ((v5) & 7) | 1);
    v4 = ap_xor_u16(v0, v4);
    v1 = ap_abs_vi8(v3);
  }
  v2 = v1 ^ ap_set(2, 14108);
  v5 = ap_cmov_le_u16(v0, v0, v0);
  v0 = ap_xor_u8(v5, v3);
  v0 = ap_ld_u16((char *)G + ((v2 & 3) * 8 + 0));
  for (int i43 = 0; i43 < 33; i43++) {
    v2 = ap_vcast_vi16_from_vu16(v3);
    v0 = ap_cmov_lt_i8(v4, v4, v0);
    v0 = ap_add_u16(v2, v3);
    v1 = ap_mul_u64(v1, v1);
    v2 = ap_xor_i32(v0, v5);
    v0 = ap_dot_vi32(v0, v4);
    v1 = ap_cmov_le_u32(v0, v1, v5);
    v1 = ap_slice(v2, 31, 5);
  }
  for (int i51 = 0; i51 < nlim; i51++) {
    v0 = ap_vmul_vi32(v2, v3);
    v3 = ap_cmov_le_i64(v5, v3, v4);
    v0 = ap_xor_i64(v1, v0);
    { long long ix = 56; v1 = ap_xor_i64(v5, ap_ldpi_i32((char *)G, &ix, 3)); v2 = ap_add_i64(v2, ix); }
    v5 = ap_addi_i8(v5, 128);
    q0 = ap_ld_u128((char *)G + (v1 & 3) * 16);
    v5 = ap_dot_acc_vu32(v0, v0, v0);
    ;
  }
  v4 = ap_cmov_ne_u16(v2, v2, v1);
  for (int i59 = 0; i59 < nloop; i59++) {
    v0 = ap_add_i32(v3, v5);
    v1 = ap_div_i16(v5, ((v4) & 7) | 1);
    v4 = ap_dot_acc_vu32(v2, v1, v1);
    v0 = ap_vreduce_add_vi4(v3);
    v0 = ap_vcast_vu8_from_vi8(v3);
    ap_st_u32((char *)G + ((v0 & 7) * 8 + 0), v2);
    v0 = ap_or_u32(v1, v0);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5;
  OUT[6] = q0[0] ^ q1[1]; OUT[7] = q2[0] ^ (q3[1] >> 3); return 0; }
