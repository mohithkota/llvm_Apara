#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[10]; int nloop = 30, nlim = 25;
static const long long INIT[22] = {(long long)0x59f9da98967aac8fULL,235,(long long)0xd1c1cf57e84fe746ULL,(long long)0x781d48306de91b1cULL,(long long)0x1e182c39d267a93dULL,(long long)0xc61847e3a87d174ULL,(long long)0x82007172ed8a14a5ULL,(long long)0xd53b17ae4a02f42bULL,(long long)0xf411a62bfa3ff685ULL,(long long)0xae1b4813bf4d2c65ULL,(long long)0x9ea60127bf817d7dULL,-11,(long long)0xbbb7274ebd265250ULL,-221,(long long)0x694bfa1f2796c4a2ULL,(long long)0xb04c5bb2b52c62c4ULL,104,(long long)0x5dea7ed5eb5fa61ULL,254,-275,300,-250};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_xnor_u8(v1, v2);
  v0 = ap_nor_i4(v2, v2);
  v3 = ap_add_u32(v1, v1);
  v0 = ap_sub_i4(v0, v0);
  v3 = ap_xnor_i32(v0, v0);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_mul_u64(v1, v2);
  v3 = ap_nor_u4(v2, v1);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  { long long ix = 0; for (int j = 0; j < 9; j++) { v2 = ap_mul_i64(v5, ap_ldpi_u16((char *)G, &ix, 3)); v1 = ap_add_i32(v5, j); } }
  for (int i1 = 0; i1 < nlim; i1++) {
    v2 = ap_vadd_vi16(v0, v4);
    v1 = ap_div_i8(v3, ((v1) & 7) | 1);
    v3 = ap_vreduce_min_vu16(v4);
    v0 = ap_nand_u16(v1, v1);
    ;
  }
  v1 = (ap_word)((unsigned long long)(v1) * (unsigned long long)(v5) + 100ULL);
  v0 = ap_dot_vi16(v1, v5);
  v5 = ap_sub_u4(v3, v4);
  { long long ix = 0; for (int j = 0; j < 3; j++) { v5 = ap_mul_i64(v1, ap_ldpi_u8((char *)G, &ix, 1)); v3 = ap_add_i32(v0, j); } }
  v0 = ap_xnor_u16(v1, v0);
  for (int i10 = 0; i10 < nloop; i10++) {
    ap_st_u16((char *)G + ((v3 & 3) * 8 + 0), v2);
    v4 = ap_slice(v4, 33, 3);
    v0 = ap_cmov_lt_i32(v5, v4, v2);
    v5 = ap_nand_i64(v3, v4);
    v4 = ap_and_u64(v2, v4);
    v2 = ap_cmov_gt_i16(v1, v0, v2);
    v0 = ap_sub_i16(v3, v2);
    ;
  }
  v0 = ap_div_i4(v4, ((v1) & 7) | 1);
  for (int i18 = 0; i18 < nlim; i18++) {
    v3 = ap_cmov_gt_u32(v1, v3, v1);
    v0 = ap_pack_64_32(v2, v5);
    v1 = ap_addi_i16(v1, 128);
    v3 = ap_div_u16(v1, ((v3) & 7) | 1);
    v5 = ap_vcast_vu8_from_vi8(v5);
    v3 = ap_cmov_ge_i8(v5, v2, v3);
  }
  { long long ix = 0; for (int j = 0; j < 10; j++) { v1 = ap_xor_i64(v2, ap_ldpi_i32((char *)G, &ix, 3)); v2 = ap_xor_i64(v3, j); } }
  v1 = ap_nor_i8(v5, v2);
  v5 = ap_addi_u4(v1, 5);
  ap_st_u128((char *)G + (v5 & 3) * 16, q3);
  q2 = ap_ld_u128((char *)G + (v4 & 3) * 16);
  v0 = ap_addi_i32(v5, -305419896);
  v3 = ap_slice(v1, 54, 1);
  { long long ix = 120; for (int j = 0; j < 7; j++) { v3 = ap_xor_i64(v4, ap_ldpi_i64((char *)G, &ix, -2)); v2 = ap_xor_i64(v1, j); } }
  v3 = ap_shl_u4(v1, (v0) & 7);
  v0 = ap_ld_be32((char *)G + (((v5 & 7) * 8) + 0));
  v0 = ap_vmul_rep_vi32(v0, v1);
  v5 = ap_xnor_u64(v1, v0);
  v5 = ap_cmov_ge_i16(v0, v3, v1);
  for (int i37 = 0; i37 < nlim; i37++) {
    v0 = ap_and_u64(v1, v4);
    if ((v1 & 1) == 1) { v4 = ap_add_i64(v2, v3); } else { v5 = ap_xor_i64(v5, v4); }
    q0 = ap_ld_u128((char *)G + (v2 & 3) * 16);
    ap_st_u8((char *)G + ((v3 & 3) * 8 + 2), v2);
    v5 = ap_pack_64_32(v2, v5);
    v4 = ap_shl_i8(v1, (v5) & 7);
    ;
  }
  ap_st_i64((char *)G + ((v1 & 7) * 8 + 0), v1);
  v1 = ap_slice(v3, 7, 2);
  v3 = ap_cmov_ge_u4(v2, v3, v1);
  v1 = ap_or_u64(v3, v0);
  v3 = ap_vmul_rep_vu32(v4, v1);
  v2 = ap_ld_u8((char *)G + ((v3 & 3) * 8 + 0));
  v5 = ap_or_i16(v2, v3);
  v3 = ap_ld_u8((char *)G + ((v2 & 15) * 8 + 2));
  for (int i51 = 0; i51 < nlim; i51++) {
    v2 = ap_or_u16(v4, v0);
    v5 = ap_xnor_i32(v0, v4);
    v5 = ap_div_i8(v3, ((v2) & 7) | 1);
    q1 = ap_ld_u128((char *)G + (v4 & 3) * 16);
    v1 = ap_abs_vi8(v5);
    ;
  }
  v2 = ap_cmov_ne_u32(v3, v0, v3);
  v5 = ap_sub_i4(v3, v0);
  v2 = ap_addi_i64(v1, 255);
  v2 = v1 ^ ap_set(0, 13241);
  v2 = ap_slice(v5, 59, 10);
  v0 = ap_vcast_vi32_from_vu32(v5);
  for (int i62 = 0; i62 < nloop; i62++) {
    v5 = ap_addi_i16(v1, -32768);
    v1 = ap_vcast_vi16_from_vu16(v0);
    v1 = ap_vreduce_add_vu4(v4);
    v0 = ap_div_i16(v5, ((v5) & 7) | 1);
    v0 = ap_addi_u64(v3, 65535);
    v4 = ap_dot_acc_vi32(v5, v2, v1);
    v3 = ap_vreduce_add_vi4(v0);
    v0 = ap_pack_64_32(v4, v4);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5;
  OUT[6] = q0[0] ^ q1[1]; OUT[7] = q2[0] ^ (q3[1] >> 3); return 0; }
