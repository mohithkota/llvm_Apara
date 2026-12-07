#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[10]; int nloop = 15, nlim = 1;
static volatile const long long INIT[22] = {(long long)0x33f9aaa7f0ac05f8ULL,(long long)0xacbcebbf4c97f28bULL,17,(long long)0x500e6e460feb15c1ULL,(long long)0xb4bf861088ae7b2dULL,87,(long long)0xbc36daff170356f4ULL,(long long)0x597ee2b0f9e32ba9ULL,(long long)0x2d4d5f9df3717393ULL,81,-11,(long long)0x416870e11f2eeb5dULL,-43,(long long)0x42c268e40f4d2743ULL,-91,(long long)0x6e041c98bfe807acULL,(long long)0xd5e6fc06a92943a8ULL,(long long)0x40a37350d9203279ULL,(long long)0xecf2e8efe606d030ULL,-51,151,(long long)0xd1c67b3bf38ce089ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_sub_u16(v1, v0);
  v0 = ap_nor_u64(v3, v0);
  v2 = ap_nand_i8(v1, v0);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_and_i8(v3, v1);
  v2 = ap_nor_u64(v2, v2);
  v0 = ap_nor_u32(v3, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  { long long ix = 127; for (int j = 0; j < 8; j++) { v1 = ap_add_i64(v5, ap_ldpi_i8((char *)G, &ix, -1)); v2 = ap_xor_i64(v5, j); } }
  { long long ix = 120; for (int j = 0; j < 3; j++) { v4 = ap_mul_i64(v2, ap_ldpi_i64((char *)G, &ix, -1)); v0 = ap_xor_i64(v2, j); } }
  v3 = ap_addi_i64(v4, 305419896);
  v1 = ap_and_i64(v0, v4);
  v5 = ap_vcast_vu32_from_vi32(v2);
  v2 = ap_div_u8(v1, ((v2) & 7) | 1);
  { long long ix = 0; for (int j = 0; j < 30; j++) { v5 = ap_add_i64(v4, ap_ldpi_u8((char *)G, &ix, 2)); v2 = ap_xor_i64(v5, j); } }
  for (int i7 = 0; i7 < nlim; i7++) {
    v0 = ap_ld_be64((char *)G + (((v1 & 7) * 8) + 0));
    q2 = ap_ld_u128((char *)G + (v2 & 3) * 16);
    v3 = ap_mul_u8(v5, v4);
    if ((v2 & 1) != 1) { v3 = ap_add_i64(v2, v0); } else { v2 = ap_xor_i64(v3, v5); }
  }
  v2 = h0(v0, v2);
  for (int i12 = 0; i12 < nlim; i12++) {
    v5 = ap_vreduce_max_vu8(v1);
    v4 = ap_xnor_u8(v1, v5);
    v1 = ap_xnor_u16(v2, v2);
    v3 = ap_pack_64_32(v5, v0);
    v2 = ap_add_u8(v3, v5);
    v4 = ap_xor_u32(v0, v4);
    v4 = ap_vmul_rep_vi32(v2, v4);
  }
  v1 = ap_div_i4(v0, ((v0) & 7) | 1);
  v2 = ap_addi_i8(v0, 32767);
  v2 = ap_add_u4(v1, v1);
  for (int i22 = 0; i22 < 12; i22++) {
    v3 = ap_div_u8(v4, ((v5) & 7) | 1);
    v2 = ap_and_i8(v5, v1);
    v5 = (ap_word)((unsigned long long)(v0) * (unsigned long long)(v2) + 100ULL);
    v2 = ap_vreduce_max_vi4(v4);
    v3 = ap_slice(v4, 5, 1);
    v0 = ap_vreduce_add_vi32(v5);
    v3 = ap_mul_i64(v5, v3);
    v2 = ap_xnor_i4(v4, v5);
    ap_st_i32((char *)G + ((v1 & 15) * 8 + 4), v3);
  }
  { long long ix = 0; for (int j = 0; j < 18; j++) { v3 = ap_xor_i64(v0, ap_ldpi_i16((char *)G, &ix, 2)); v4 = ap_add_i32(v3, j); } }
  for (int i32 = 0; i32 < 16; i32++) {
    q1[1] = v4; v1 = ap_xor_i64(q0[0], v5);
    v1 = (ap_word)((unsigned long long)(v5) * (unsigned long long)(v1) + 32767ULL);
    if ((v1 & 3) != 0) { v4 = ap_add_i64(v2, v4); } else { v0 = ap_xor_i64(v2, v3); }
    v2 = h1(v4, v0);
    v0 = ap_add_u8(v3, v4);
    v0 = ap_add_i64(v3, v1);
    v0 = ap_ld_u64((char *)G + ((v5 & 15) * 8 + 0));
    v3 = ap_nand_i4(v3, v4);
    v0 = ap_or_i16(v5, v1);
    v4 = ap_ld_u32((char *)G + ((v0 & 15) * 8 + 0));
    ;
  }
  for (int i42 = 0; i42 < nlim; i42++) {
    v0 = ap_vmul_rep_vi16(v3, v2);
    v1 = ap_ld_i64((char *)G + ((v4 & 15) * 8 + 0));
    v5 = ap_nor_i64(v2, v4);
    v2 = ap_vsub_rep_vi16(v0, v1);
    v2 = ap_sub_i8(v1, v5);
    v1 = ap_vadd_vi8(v4, v2);
    v5 = ap_dot_vu32(v4, v0);
    v4 = ap_shr_u8(v0, (v3) & 7);
  }
  q2 = ap_ld_u128((char *)G + (v1 & 3) * 16);
  for (int i51 = 0; i51 < nlim; i51++) {
    v5 = ap_addi_u16(v0, 255);
    v2 = ap_ld_i64((char *)G + ((v0 & 3) * 8 + 0));
    v1 = ap_vcast_vi16_from_vu16(v4);
    ap_st_u128((char *)G + (v4 & 3) * 16, q2);
    v1 = ap_xnor_i16(v3, v0);
    v5 = ap_vreduce_max_vi4(v5);
    v0 = ap_vmul_vu8(v2, v4);
    v0 = ap_div_u8(v2, ((v4) & 7) | 1);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5;
  OUT[6] = q0[0] ^ q1[1]; OUT[7] = q2[0] ^ (q3[1] >> 3); return 0; }
