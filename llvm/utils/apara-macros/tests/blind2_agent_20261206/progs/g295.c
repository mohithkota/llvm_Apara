#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[20]; int nloop = 39, nlim = 20;
static const long long INIT[32] = {188,(long long)0x4216cb04ff3abad3ULL,(long long)0xcc9faf3ee92e8a41ULL,(long long)0x38a252d0ce15f830ULL,-40,(long long)0xcd14b5761047c7f6ULL,110,(long long)0x98c48b5f2f955ca3ULL,(long long)0x876f38060cfb342eULL,31,-22,(long long)0xeeaa31b51f1f4472ULL,-201,-206,(long long)0x47a277f677cd7b72ULL,(long long)0x34b88c825cb17c3ULL,(long long)0x3410229223443812ULL,-285,(long long)0xbaf24d10fa0ba65bULL,-55,(long long)0x2e08e3554d21ae6cULL,-295,(long long)0xc6eaaa43c0abbb59ULL,-224,(long long)0x10ac5c8752e68a92ULL,(long long)0x2830488986f4bac8ULL,(long long)0xd6c74a274d5401c0ULL,(long long)0x72d024f7d61f374ULL,-90,250,(long long)0x93b747fabca4752bULL,(long long)0xd75c5d479ceec12fULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_or_u4(v0, v1);
  v1 = ap_xnor_i32(v3, v0);
  v2 = ap_or_u32(v3, v0);
  v2 = ap_nand_i64(v1, v3);
  v1 = ap_xnor_u32(v2, v2);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_xor_i8(v0, v0);
  v1 = ap_mul_u16(v3, v3);
  v1 = ap_xnor_i4(v0, v1);
  v2 = ap_xnor_i64(v2, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v8 = ap_addi_i4(v3, 255);
  { long long ix = 127; for (int j = 0; j < 15; j++) { v7 = ap_add_i64(v0, ap_ldpi_i8((char *)G, &ix, -2)); v13 = ap_xor_i64(v10, j); } }
  for (int i2 = 0; i2 < nlim; i2++) {
    v8 = ap_cmov_le_u8(v5, v6, v0);
    v2 = ap_vcast_vi16_from_vu16(v7);
    v14 = ap_div_u16(v5, ((v14) & 7) | 1);
    v6 = ap_div_i8(v9, ((v4) & 7) | 1);
    v12 = ap_shr_i32(v3, (v1) & 7);
    v6 = ap_addi_i32(v6, -1);
    v2 = ap_vreduce_max_vu8(v12);
    v14 = ap_vcast_vu8_from_vi8(v6);
  }
  for (int i10 = 0; i10 < 16; i10++) {
    v11 = ap_ld_u16((char *)G + ((v0 & 7) * 8 + 6));
    v12 = ap_nor_i4(v11, v5);
    v11 = ap_ld_i64((char *)G + ((v6 & 15) * 8 + 0));
    v6 = ap_cmov_le_i16(v10, v8, v9);
    v11 = ap_ld_i16((char *)G + ((v15 & 3) * 8 + 6));
    v5 = ap_add_u16(v2, v13);
  }
  { long long ix = 0; for (int j = 0; j < 16; j++) { v15 = ap_sub_i64(v2, ap_ldpi_u16((char *)G, &ix, 2)); v1 = ap_add_i32(v6, j); } }
  for (int i17 = 0; i17 < 12; i17++) {
    v12 = ap_shr_u4(v5, (v3) & 7);
    ap_st_u128((char *)G + (v4 & 3) * 16, q2);
    v7 = ap_shr_i64(v2, (v3) & 7);
    if ((v9 & 7) == 0) { v3 = ap_add_i64(v11, v13); } else { v7 = ap_xor_i64(v8, v4); }
    ;
  }
  v4 = ap_sub_u16(v4, v8);
  for (int i22 = 0; i22 < nlim; i22++) {
    ap_st_u128((char *)G + (v5 & 3) * 16, q1);
    v14 = ap_and_i64(v8, v15);
    q3[0] = v7; v14 = ap_xor_i64(q3[0], v7);
    if ((v6 & 15) == 1) { v5 = ap_add_i64(v9, v3); } else { v8 = ap_xor_i64(v8, v6); }
    v5 = ap_cmov_gt_u32(v6, v15, v3);
    v13 = ap_xnor_u8(v9, v9);
    q3 = ap_ld_u128((char *)G + (v7 & 3) * 16);
    v9 = ap_vreduce_min_vi16(v6);
    v0 = ap_mul_u16(v11, v2);
  }
  for (int i31 = 0; i31 < nloop; i31++) {
    v0 = ap_nor_i32(v12, v4);
    v5 = ap_cmov_le_i8(v13, v7, v6);
    v13 = ap_cmov_ne_i4(v6, v6, v5);
    v8 = ap_xor_u32(v13, v9);
    v6 = ap_vadd_vi16(v15, v4);
    v4 = ap_dot_acc_vi4(v1, v11, v10);
    v13 = ap_cmov_ne_i32(v9, v0, v4);
  }
  ap_st_u128((char *)G + (v12 & 3) * 16, q0);
  v1 = ap_pack_64_32(v9, v1);
  { long long ix = 0; for (int j = 0; j < 19; j++) { v3 = ap_xor_i64(v1, ap_ldpi_u16((char *)G, &ix, 3)); v15 = ap_xor_i64(v15, j); } }
  v14 = ap_abs_vu4(v6);
  v6 = ap_pack_64_32(v11, v7);
  v4 = ap_vcast_vi16_from_vu16(v1);
  v9 = ap_vmul_vu8(v15, v5);
  v14 = ap_vcast_vu32_from_vi32(v4);
  v13 = ap_ld_i16((char *)G + ((v4 & 15) * 8 + 0));
  v4 = ap_addi_i8(v1, -100);
  v4 = ap_add_i4(v9, v2);
  v2 = ap_cmov_gt_u4(v12, v14, v7);
  v15 = ap_vsub_vu32(v8, v2);
  v6 = ap_xnor_i8(v6, v15);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15;
  OUT[16] = q0[0] ^ q1[1]; OUT[17] = q2[0] ^ (q3[1] >> 3); return 0; }
