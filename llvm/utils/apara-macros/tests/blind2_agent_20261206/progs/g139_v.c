#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[10]; int nloop = 28, nlim = 35;
static volatile const long long INIT[22] = {(long long)0xe38c003de297e9d0ULL,(long long)0x598c953a47594ad3ULL,(long long)0x26298bb9c0e7b987ULL,-23,277,(long long)0x23fac32a7dcaf4ffULL,(long long)0x874508030354b75aULL,(long long)0x517fa1bddf28d6f8ULL,(long long)0xc4e4b6d3102f987cULL,(long long)0xfbc14b194128b4f2ULL,-276,(long long)0x4c0709ab738e589aULL,-252,(long long)0x10c1395083772705ULL,-217,(long long)0x6f555c8fbcf54c96ULL,(long long)0xa76e7d1062d4babaULL,(long long)0x59f7d86248b8c0caULL,(long long)0x8298cb11aa8f4e6fULL,(long long)0x3d53cabbbf28cba0ULL,4,3};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_sub_u16(v2, v0);
  v1 = ap_sub_i32(v3, v2);
  v3 = ap_nand_u4(v0, v1);
  v0 = ap_xnor_i16(v2, v2);
  v2 = ap_add_i4(v1, v1);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_or_u4(v3, v1);
  v2 = ap_and_i32(v3, v1);
  v3 = ap_sub_i16(v3, v3);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v3 = ap_addi_u16(v5, -1);
  for (int i1 = 0; i1 < 12; i1++) {
    v0 = ap_cmov_gt_u16(v5, v5, v3);
    v1 = (ap_word)((unsigned long long)(v5) * (unsigned long long)(v5) + 1ULL);
    v3 = ap_and_i8(v3, v2);
    v4 = ap_ld_i8((char *)G + ((v3 & 15) * 8 + 0));
    v4 = ap_nor_u32(v3, v4);
    v3 = ap_ld_i64((char *)G + ((v3 & 3) * 8 + 0));
    v4 = ap_ld_be32((char *)G + (((v0 & 7) * 8) + 0));
    v5 = ap_mul_i4(v0, v4);
    ;
  }
  v4 = ap_add_u32(v4, v1);
  v0 = ap_or_u16(v3, v4);
  v2 = ap_ld_i16((char *)G + ((v2 & 15) * 8 + 0));
  { long long ix = 0; for (int j = 0; j < 28; j++) { v2 = ap_mul_i64(v4, ap_ldpi_u8((char *)G, &ix, 3)); v1 = ap_xor_i64(v1, j); } }
  for (int i13 = 0; i13 < 12; i13++) {
    v2 = ap_sub_u4(v0, v0);
    v5 = ap_vadd_vu8(v3, v1);
    v2 = ap_vcast_vu8_from_vi8(v5);
    v5 = ap_vcast_vu16_from_vi16(v1);
    { long long ix = 104; v0 = ap_xor_i64(v1, ap_ldpi_i16((char *)G, &ix, -2)); v0 = ap_add_i64(v2, ix); }
    v0 = ap_nand_i8(v4, v3);
    q0 = ap_ld_u128((char *)G + (v0 & 3) * 16);
    v0 = ap_addi_u64(v2, 65535);
    v4 = ap_dot_acc_vi4(v2, v0, v2);
    v5 = ap_nand_i4(v3, v2);
    ;
  }
  v3 = ap_ld_be64((char *)G + (((v2 & 7) * 8) + 0));
  { long long ix = 124; for (int j = 0; j < 11; j++) { v0 = ap_add_i64(v4, ap_ldpi_i32((char *)G, &ix, -2)); v2 = ap_add_i32(v2, j); } }
  v0 = ap_cmov_ge_i32(v0, v3, v0);
  v2 = (ap_word)((unsigned long long)(v5) * (unsigned long long)(v3) + 1ULL);
  v1 = ap_cmov_ge_u4(v3, v3, v2);
  for (int i28 = 0; i28 < 16; i28++) {
    ap_st_u8((char *)G + ((v3 & 7) * 8 + 0), v4);
    v1 = ap_ld_be32((char *)G + (((v1 & 7) * 8) + 0));
    q1 = ap_ld_u128((char *)G + (v2 & 3) * 16);
    { long long ix = 56; v2 = ap_xor_i64(v0, ap_ldpi_i32((char *)G, &ix, -3)); v1 = ap_add_i64(v1, ix); }
    v1 = ap_vcast_vu16_from_vi16(v5);
    ;
  }
  for (int i33 = 0; i33 < nloop; i33++) {
    v5 = ap_dot_acc_vi8(v3, v0, v2);
    v5 = ap_xnor_u32(v2, v0);
    ap_st_u8((char *)G + ((v3 & 15) * 8 + 4), v1);
    v5 = ap_dot_acc_vu8(v2, v1, v2);
    q1[1] = v5; v3 = ap_xor_i64(q3[1], v5);
    ;
  }
  v4 = ap_vcast_vi16_from_vu16(v3);
  q2 = ap_ld_u128((char *)G + (v0 & 3) * 16);
  { ap_u256 w = ap_ld_u256((char *)G + (v0 & 1) * 32); w[0] = v3; ap_st_u256((char *)G + (v5 & 1) * 32, w); v4 = ap_pack_64_16(w); }
  v0 = ap_slice(v1, 43, 6);
  for (int i42 = 0; i42 < nloop; i42++) {
    v3 = ap_ld_u16((char *)G + ((v2 & 7) * 8 + 0));
    q0 = ap_ld_u128((char *)G + (v1 & 3) * 16);
    v0 = ap_addi_i4(v4, -1);
    v1 = ap_add_i8(v2, v1);
    v3 = ap_shr_u32(v4, (v2) & 7);
    v2 = ap_div_u32(v0, ((v3) & 7) | 1);
    v5 = ap_add_u8(v1, v0);
    v5 = ap_shl_i16(v2, (v1) & 7);
  }
  v1 = ap_addi_i4(v2, -305419896);
  v2 = ap_or_i64(v2, v0);
  for (int i52 = 0; i52 < 12; i52++) {
    v0 = ap_mul_u4(v2, v0);
    v4 = ap_mul_u4(v2, v3);
    v3 = ap_vcast_vu8_from_vi8(v4);
    if ((v0 & 3) != 0) { v0 = ap_add_i64(v0, v3); } else { v5 = ap_xor_i64(v3, v4); }
    v0 = ap_xor_u8(v4, v5);
    v1 = ap_add_i4(v0, v2);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5;
  OUT[6] = q0[0] ^ q1[1]; OUT[7] = q2[0] ^ (q3[1] >> 3); return 0; }
