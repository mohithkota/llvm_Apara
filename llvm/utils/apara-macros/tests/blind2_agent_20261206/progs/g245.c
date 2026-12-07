#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[14]; int nloop = 39, nlim = 4;
static const long long INIT[26] = {(long long)0xbd4ac539cf4baab9ULL,174,-81,-149,191,14,(long long)0x8ed101f8334c53f0ULL,(long long)0x9fda91694725d60dULL,(long long)0xda6b43f8acad5699ULL,(long long)0x79e2459ba9aa5f44ULL,(long long)0xaee02bb9b6dc6a72ULL,-108,-212,-158,(long long)0xd0b9d1b0e015e12ULL,44,85,105,51,(long long)0x9cd593c3c6f631e2ULL,(long long)0xf9d0c1d28f150ddbULL,(long long)0xa674bd7d7b7ea7cbULL,(long long)0x8c8b5e3f8727a2c4ULL,-177,(long long)0x637d174ef407a598ULL,(long long)0x6b34fba796bd9b3cULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_add_u64(v0, v2);
  v2 = ap_add_u64(v0, v2);
  v2 = ap_nand_i32(v0, v0);
  v0 = ap_nor_u64(v0, v3);
  v3 = ap_xnor_i32(v2, v3);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v7 = h0(v2, v7);
  v6 = ap_cmov_ge_u16(v0, v4, v9);
  v3 = ap_ld_i32((char *)G + ((v3 & 3) * 8 + 0));
  for (int i3 = 0; i3 < 8; i3++) {
    v1 = ap_xor_u16(v2, v7);
    v7 = ap_vsub_rep_vi8(v1, v8);
    v2 = ap_shl_u4(v4, (v9) & 7);
    v7 = ap_pack_64_32(v7, v7);
    ;
  }
  v2 = ap_vreduce_min_vu4(v7);
  v9 = ap_xnor_i32(v7, v5);
  v1 = ap_ld_be64((char *)G + (((v0 & 7) * 8) + 0));
  for (int i10 = 0; i10 < nlim; i10++) {
    v5 = ap_ld_i8((char *)G + ((v4 & 15) * 8 + 3));
    v4 = ap_ld_u8((char *)G + ((v5 & 15) * 8 + 0));
    v5 = v8 ^ ap_set(6, 19561);
    v3 = ap_ld_i32((char *)G + ((v9 & 3) * 8 + 0));
    v6 = ap_pack_64_32(v7, v5);
    v8 = ap_cmov_eq_i64(v9, v5, v5);
    ;
  }
  { long long ix = 0; for (int j = 0; j < 15; j++) { v3 = ap_xor_i64(v3, ap_ldpi_u32((char *)G, &ix, 2)); v6 = ap_add_i32(v8, j); } }
  v6 = ap_shl_i16(v7, (v0) & 7);
  for (int i18 = 0; i18 < nlim; i18++) {
    v6 = ap_div_i64(v0, ((v9) & 7) | 1);
    ap_st_u32((char *)G + ((v0 & 15) * 8 + 4), v7);
    v4 = ap_cmov_gt_u4(v6, v0, v9);
    v4 = ap_vmul_vu32(v3, v9);
    v0 = ap_dot_vu4(v4, v4);
    q3 = ap_ld_u128((char *)G + (v7 & 3) * 16);
    v2 = ap_nand_i8(v7, v3);
    v7 = ap_slice(v9, 41, 15);
    v9 = ap_vmul_rep_vi8(v4, v3);
    v0 = ap_ld_i64((char *)G + ((v2 & 15) * 8 + 0));
    ;
  }
  v4 = ap_addi_u4(v5, -1);
  v9 = (ap_word)((unsigned long long)(v4) * (unsigned long long)(v7) + 1ULL);
  { long long ix = 126; for (int j = 0; j < 23; j++) { v0 = ap_sub_i64(v7, ap_ldpi_i16((char *)G, &ix, -1)); v6 = ap_add_i32(v4, j); } }
  v1 = v4 ^ ap_set(3, 36283);
  for (int i32 = 0; i32 < nlim; i32++) {
    v5 = ap_div_i8(v2, ((v4) & 7) | 1);
    if ((v9 & 15) != 0) { v0 = ap_add_i64(v3, v7); } else { v6 = ap_xor_i64(v6, v4); }
    v7 = ap_div_i4(v5, ((v6) & 7) | 1);
    v1 = ap_ld_be32((char *)G + (((v4 & 7) * 8) + 0));
    q3[1] = v1; v2 = ap_xor_i64(q3[1], v3);
    v6 = ap_pack_64_32(v8, v6);
    v1 = ap_nand_u64(v3, v3);
    ;
  }
  v7 = ap_xor_i64(v5, v1);
  v0 = ap_vcast_vi32_from_vu32(v0);
  { long long ix = 0; for (int j = 0; j < 20; j++) { v7 = ap_add_i64(v7, ap_ldpi_u16((char *)G, &ix, 3)); v5 = ap_xor_i64(v3, j); } }
  v3 = ap_vadd_vu8(v7, v5);
  v6 = ap_cmov_gt_u4(v6, v9, v3);
  v8 = ap_nor_i8(v1, v8);
  v5 = ap_div_i32(v1, ((v4) & 7) | 1);
  ap_st_u8((char *)G + ((v1 & 3) * 8 + 7), v5);
  v4 = v8 ^ ap_set(5, 53663);
  q0 = ap_ld_u128((char *)G + (v9 & 3) * 16);
  v3 = ap_abs_vu4(v7);
  { long long ix = 0; for (int j = 0; j < 10; j++) { v3 = ap_sub_i64(v1, ap_ldpi_i32((char *)G, &ix, 3)); v9 = ap_xor_i64(v9, j); } }
  v7 = ap_xor_u16(v0, v6);
  v8 = ap_ld_be32((char *)G + (((v1 & 7) * 8) + 0));
  v4 = ap_vsub_rep_vu16(v9, v9);
  v1 = ap_addi_i4(v9, 128);
  ap_st_u64((char *)G + ((v2 & 3) * 8 + 0), v7);
  v1 = ap_ld_i8((char *)G + ((v0 & 3) * 8 + 0));
  { long long ix = 126; for (int j = 0; j < 25; j++) { v7 = ap_sub_i64(v7, ap_ldpi_i16((char *)G, &ix, -2)); v4 = ap_add_i32(v7, j); } }
  v7 = ap_xnor_u16(v6, v6);
  for (int i59 = 0; i59 < nlim; i59++) {
    v6 = ap_addi_u8(v4, -305419896);
    v1 = ap_vmul_vu8(v3, v7);
    v2 = ap_vmul_rep_vu16(v7, v8);
    v5 = ap_dot_vi32(v9, v8);
    v2 = ap_addi_u16(v5, 127);
    v9 = ap_slice(v8, 51, 1);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9;
  OUT[10] = q0[0] ^ q1[1]; OUT[11] = q2[0] ^ (q3[1] >> 3); return 0; }
