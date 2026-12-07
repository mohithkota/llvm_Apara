#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[28]; int nloop = 38, nlim = 4;
static const long long INIT[40] = {(long long)0xbace7c1efccce0ceULL,(long long)0x46531c7d542b144dULL,-18,-165,(long long)0x6df1aa3cf7c20a2fULL,(long long)0x291111b5921b920ULL,(long long)0xe93312bc7da4d8e9ULL,(long long)0x75cf2e6b1d8bc62fULL,(long long)0x64a18f6d13b61752ULL,273,219,-48,(long long)0x56eb074fdd7f5de7ULL,(long long)0xfb84014274382902ULL,-149,39,88,(long long)0x89b8a09f7ad624aULL,-25,(long long)0x121bf513359b964cULL,(long long)0x2fe725fb08af1e9bULL,(long long)0x1620ebc2856236dcULL,(long long)0x8401b1494210924aULL,106,(long long)0xe07889e9bf327273ULL,(long long)0x9fd52a83035ea50bULL,(long long)0xcf1bd95c9246082aULL,(long long)0xf52e9e3fade82071ULL,(long long)0x4b45c247595e0859ULL,-3,82,(long long)0x9eacfc2f1c683b7ULL,(long long)0x780b09fc5173e1faULL,(long long)0xea08ad63a0927fa0ULL,155,(long long)0xe3a26f02a70ab0e9ULL,(long long)0x98cb2acc2f9bee0dULL,(long long)0xea5d1f0b9328a8a1ULL,-246,(long long)0x3b73271d8983f754ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_add_i4(v2, v1);
  v1 = ap_xnor_u32(v0, v1);
  v3 = ap_mul_u16(v2, v0);
  v1 = ap_mul_u8(v0, v1);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v16 = ap_vmul_vi32(v8, v12);
  v17 = ap_add_u64(v11, v0);
  v0 = ap_ld_be32((char *)G + (((v3 & 7) * 8) + 0));
  { long long ix = 0; for (int j = 0; j < 10; j++) { v6 = ap_mul_i64(v7, ap_ldpi_u32((char *)G, &ix, 3)); v13 = ap_add_i32(v19, j); } }
  ap_st_u128((char *)G + (v7 & 3) * 16, q1);
  v23 = ap_nor_u16(v9, v11);
  q3 = ap_ld_u128((char *)G + (v16 & 3) * 16);
  for (int i7 = 0; i7 < nloop; i7++) {
    v9 = ap_xnor_u8(v5, v12);
    v8 = ap_vcast_vu16_from_vi16(v8);
    v18 = (ap_word)((unsigned long long)(v8) * (unsigned long long)(v12) + 128ULL);
    v2 = ap_vmul_rep_vi8(v3, v5);
    v1 = ap_slice(v17, 51, 44);
    v4 = ap_ld_be64((char *)G + (((v16 & 7) * 8) + 0));
    ;
  }
  for (int i13 = 0; i13 < 33; i13++) {
    v16 = ap_shr_u4(v9, (v22) & 7);
    v4 = ap_vreduce_add_vi8(v0);
    if ((v8 & 3) != 1) { v22 = ap_add_i64(v16, v2); } else { v17 = ap_xor_i64(v20, v4); }
    v21 = ap_div_i16(v9, ((v2) & 7) | 1);
    v19 = ap_cmov_eq_u8(v17, v21, v18);
    ;
  }
  { long long ix = 124; for (int j = 0; j < 15; j++) { v0 = ap_add_i64(v13, ap_ldpi_i32((char *)G, &ix, -2)); v19 = ap_add_i32(v1, j); } }
  v17 = ap_shl_u32(v15, (v17) & 7);
  v5 = ap_sub_u16(v23, v11);
  if ((v8 & 7) != 1) { v8 = ap_add_i64(v22, v17); } else { v18 = ap_xor_i64(v17, v10); }
  for (int i22 = 0; i22 < nlim; i22++) {
    v17 = ap_dot_acc_vu8(v4, v18, v10);
    v14 = ap_addi_i32(v4, 127);
    v16 = ap_shl_u16(v5, (v21) & 7);
    v20 = ap_addi_u8(v15, 65535);
    v15 = v14 ^ ap_set(2, 54820);
    { int c = 0; while (c < 6 && ap_and_u8(v14, v15) != 0) { v3 = ap_shr_u8(v4, 1); v9 = ap_add_i64(v14, c); c++; } }
  }
  v8 = ap_vsub_rep_vu8(v23, v17);
  v20 = ap_cmov_gt_i32(v13, v0, v15);
  { long long ix = 0; for (int j = 0; j < 12; j++) { v0 = ap_sub_i64(v12, ap_ldpi_u8((char *)G, &ix, 3)); v13 = ap_add_i32(v9, j); } }
  v22 = ap_vreduce_max_vu4(v18);
  v6 = ap_xor_u64(v22, v16);
  for (int i33 = 0; i33 < nloop; i33++) {
    v20 = ap_ld_i16(H + ((v14 & 7) * 4 / 2) * 2);
    v23 = ap_xnor_u64(v1, v4);
    ap_st_u128((char *)G + (v3 & 3) * 16, q1);
    v19 = ap_sub_i16(v18, v2);
    v16 = ap_shr_u8(v17, (v11) & 7);
    v7 = ap_shr_u32(v21, (v6) & 7);
    v12 = ap_or_u32(v17, v18);
    ;
  }
  for (int i40 = 0; i40 < 33; i40++) {
    q1[0] = v7; v6 = ap_xor_i64(q1[1], v3);
    v14 = (ap_word)((unsigned long long)(v11) * (unsigned long long)(v7) + 65535ULL);
    v19 = ap_shr_i4(v17, (v7) & 7);
    { ap_u256 w = ap_ld_u256((char *)G + (v12 & 1) * 32); w[0] = v4; ap_st_u256((char *)G + (v12 & 1) * 32, w); v11 = ap_pack_64_16(w); }
    v14 = ap_ld_u32((char *)G + ((v13 & 15) * 8 + 0));
  }
  v14 = ap_vadd_vi8(v19, v3);
  v20 = ap_vcast_vu32_from_vi32(v13);
  v9 = ap_vsub_rep_vu8(v17, v8);
  v22 = ap_cmov_ne_i8(v4, v5, v19);
  v7 = ap_or_u64(v2, v23);
  { long long ix = 126; for (int j = 0; j < 10; j++) { v0 = ap_xor_i64(v23, ap_ldpi_u16((char *)G, &ix, -2)); v3 = ap_add_i32(v10, j); } }
  q0[1] = v18; v6 = ap_xor_i64(q2[1], v3);
  v9 = ap_shl_i32(v16, (v4) & 7);
  ap_st_u64((char *)G + ((v20 & 3) * 8 + 0), v0);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
