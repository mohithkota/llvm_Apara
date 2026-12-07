#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[14]; int nloop = 15, nlim = 21;
static volatile const long long INIT[26] = {-51,-252,(long long)0x87d7bcc3fb16e776ULL,1,(long long)0xd655e05d8999da0bULL,81,(long long)0xd4ccb2eb1b36fba4ULL,173,(long long)0xc069aca499560a47ULL,240,(long long)0x86b2da4e5e9d1957ULL,145,-64,(long long)0xcf5a42b8a1e5fb9cULL,(long long)0x55a532dcd2cea32bULL,(long long)0xf9756a40ef567d0dULL,-199,-164,(long long)0x4038d986a5745074ULL,(long long)0x84efd0a3c25624fcULL,-103,(long long)0x875dd4bf1512bceeULL,(long long)0xd7b0fee94c97ce46ULL,(long long)0x6f346f74359ad291ULL,(long long)0x166c48475701a5b1ULL,(long long)0x70f9285d34c7f176ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_mul_u64(v3, v3);
  v0 = ap_sub_u4(v3, v0);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_xnor_u32(v0, v3);
  v1 = ap_xor_u4(v2, v0);
  v2 = ap_or_i64(v3, v3);
  v0 = ap_add_i8(v1, v2);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v8 = ap_nand_u8(v6, v3);
  v2 = ap_cmov_ne_u32(v2, v9, v6);
  for (int i2 = 0; i2 < nlim; i2++) {
    v6 = ap_cmov_ne_u16(v1, v5, v5);
    v1 = ap_shl_i4(v2, (v0) & 7);
    v8 = v5 ^ ap_set(3, 18480);
    v5 = ap_add_u16(v7, v5);
    v3 = ap_addi_i16(v8, 65535);
    v7 = ap_cmov_gt_u8(v7, v9, v1);
    v7 = ap_div_i64(v4, ((v6) & 7) | 1);
  }
  for (int i9 = 0; i9 < 12; i9++) {
    v1 = ap_slice(v1, 25, 0);
    ap_st_i32((char *)G + ((v5 & 3) * 8 + 4), v8);
    { long long ix = 88; v1 = ap_xor_i64(v9, ap_ldpi_u32((char *)G, &ix, -3)); v7 = ap_add_i64(v1, ix); }
    v7 = ap_addi_u16(v6, 0);
    v6 = ap_ld_u64((char *)G + ((v5 & 3) * 8 + 0));
    ap_st_u8((char *)G + ((v1 & 15) * 8 + 0), v6);
    v2 = ap_vreduce_mul_vu32(v8);
  }
  { long long ix = 0; for (int j = 0; j < 20; j++) { v1 = ap_mul_i64(v3, ap_ldpi_i32((char *)G, &ix, 1)); v9 = ap_xor_i64(v0, j); } }
  for (int i17 = 0; i17 < nloop; i17++) {
    v1 = ap_slice(v0, 19, 5);
    v1 = ap_ld_u32((char *)G + ((v5 & 7) * 8 + 0));
    v7 = ap_div_u64(v0, ((v1) & 7) | 1);
    v1 = ap_nor_u16(v1, v1);
    v9 = ap_div_u64(v0, ((v9) & 7) | 1);
    v5 = ap_shr_u32(v5, (v4) & 7);
    ;
  }
  { long long ix = 120; v6 = ap_xor_i64(v7, ap_ldpi_i8((char *)G, &ix, -2)); v0 = ap_add_i64(v4, ix); }
  v7 = v9 ^ ap_set(7, 32677);
  v7 = ap_vadd_rep_vu16(v0, v6);
  for (int i26 = 0; i26 < nlim; i26++) {
    v2 = h1(v1, v1);
    { ap_u256 w = ap_ld_u256((char *)G + (v4 & 1) * 32); w[2] = v6; ap_st_u256((char *)G + (v8 & 1) * 32, w); v1 = ap_pack_64_16(w); }
    v7 = ap_dot_vu32(v7, v5);
    v5 = (ap_word)((unsigned long long)(v1) * (unsigned long long)(v6) + 128ULL);
    v2 = ap_sub_u4(v2, v5);
    v0 = ap_cmov_ne_u32(v3, v5, v9);
    v9 = ap_and_u8(v0, v9);
  }
  q2 = ap_ld_u128((char *)G + (v7 & 3) * 16);
  for (int i34 = 0; i34 < 12; i34++) {
    v6 = ap_vsub_rep_vi8(v0, v5);
    v7 = ap_ld_be32((char *)G + (((v9 & 7) * 8) + 0));
    v8 = ap_div_i8(v6, ((v5) & 7) | 1);
    v3 = ap_vadd_rep_vi32(v5, v6);
    v5 = ap_cmov_ge_u8(v8, v9, v5);
    v0 = ap_cmov_gt_u32(v4, v7, v7);
    v8 = ap_sub_u32(v0, v2);
  }
  { ap_u256 w = ap_ld_u256((char *)G + (v0 & 1) * 32); w[1] = v4; ap_st_u256((char *)G + (v1 & 1) * 32, w); v2 = ap_pack_64_16(w); }
  v2 = ap_xnor_u8(v0, v3);
  ap_st_i16((char *)G + ((v5 & 7) * 8 + 4), v5);
  for (int i44 = 0; i44 < nlim; i44++) {
    v4 = ap_ld_be32((char *)G + (((v9 & 7) * 8) + 0));
    v4 = ap_vmul_vi32(v2, v7);
    v0 = ap_vreduce_min_vi4(v3);
    v3 = ap_slice(v1, 7, 0);
    v6 = (ap_word)((unsigned long long)(v1) * (unsigned long long)(v4) + 1ULL);
  }
  q2 = ap_ld_u128((char *)G + (v0 & 3) * 16);
  for (int i50 = 0; i50 < 33; i50++) {
    v1 = ap_pack_64_32(v2, v4);
    v3 = ap_nor_i4(v3, v5);
    v9 = ap_vmul_rep_vu8(v8, v4);
    v4 = ap_addi_i64(v5, 100);
    v2 = ap_ld_i32((char *)G + ((v6 & 15) * 8 + 0));
    ;
  }
  { long long ix = 0; for (int j = 0; j < 8; j++) { v7 = ap_add_i64(v9, ap_ldpi_u16((char *)G, &ix, 3)); v8 = ap_xor_i64(v2, j); } }
  q1[1] = v5; v7 = ap_xor_i64(q0[0], v3);
  v4 = ap_vcast_vu32_from_vi32(v8);
  { long long ix = 126; for (int j = 0; j < 12; j++) { v9 = ap_xor_i64(v2, ap_ldpi_u16((char *)G, &ix, -3)); v1 = ap_xor_i64(v4, j); } }
  v1 = ap_ld_u64((char *)G + ((v5 & 7) * 8 + 0));
  v4 = ap_vcast_vi8_from_vu8(v6);
  v0 = ap_ld_i64((char *)G + ((v4 & 3) * 8 + 0));
  for (int i62 = 0; i62 < 12; i62++) {
    v3 = ap_ld_u64((char *)G + ((v4 & 15) * 8 + 0));
    v8 = ap_nor_u16(v6, v8);
    q0 = ap_ld_u128((char *)G + (v4 & 3) * 16);
    v5 = ap_ld_u16((char *)G + ((v1 & 7) * 8 + 6));
    v9 = ap_vsub_vi32(v1, v9);
    v5 = ap_vreduce_min_vi16(v4);
    v4 = ap_ld_i32((char *)G + ((v9 & 3) * 8 + 0));
    q1 = ap_ld_u128((char *)G + (v5 & 3) * 16);
    v0 = ap_vreduce_min_vu32(v8);
    v9 = ap_mul_i8(v2, v6);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9;
  OUT[10] = q0[0] ^ q1[1]; OUT[11] = q2[0] ^ (q3[1] >> 3); return 0; }
