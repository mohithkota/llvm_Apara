#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[20]; int nloop = 20, nlim = 35;
static const long long INIT[32] = {(long long)0xca4294da87ece182ULL,246,(long long)0x3580613290e274a3ULL,-299,(long long)0xb9661aab2acbb52ULL,(long long)0xc0950e124139c74ULL,-89,(long long)0xbbe03578fe8df49ULL,(long long)0x92cfe0262bcea08bULL,(long long)0x755e729b0ee45d68ULL,205,(long long)0x472ab1fbbc2edef6ULL,(long long)0x693cd1f334a1f94bULL,77,-173,-151,(long long)0x4d12a1fdf819bfc4ULL,12,-15,(long long)0x6b709490c6f2f9ebULL,(long long)0x6b46228a7b0cfe22ULL,(long long)0x91d45e25bae2c1b7ULL,(long long)0x6914e120e9e6dc33ULL,(long long)0xde7689597b651c81ULL,(long long)0x903575481dbe8d1ULL,164,(long long)0x314e6a898503eb9dULL,(long long)0xb96140bad29f7076ULL,-267,(long long)0xcace482cc0dced60ULL,-154,(long long)0x5cfb52df5fdd9368ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_or_u4(v3, v1);
  v2 = ap_add_i64(v3, v0);
  v1 = ap_sub_u64(v2, v3);
  v0 = ap_xor_i16(v2, v2);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_xor_i64(v3, v0);
  v1 = ap_add_i64(v0, v3);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v13 = ap_nor_u16(v2, v12);
  v9 = ap_pack_64_32(v15, v3);
  v11 = ap_shl_u4(v11, (v13) & 7);
  v3 = ap_vcast_vi32_from_vu32(v8);
  v5 = ap_and_u8(v13, v8);
  ap_st_u32((char *)G + ((v14 & 7) * 8 + 0), v3);
  v11 = ap_vsub_rep_vu16(v4, v10);
  v6 = ap_dot_acc_vu4(v5, v12, v9);
  v8 = ap_and_u4(v1, v13);
  v0 = ap_ld_u32((char *)G + ((v13 & 15) * 8 + 0));
  { long long ix = 127; for (int j = 0; j < 4; j++) { v12 = ap_sub_i64(v0, ap_ldpi_u8((char *)G, &ix, -1)); v1 = ap_add_i32(v6, j); } }
  v14 = ap_pack_64_32(v7, v14);
  v8 = ap_vreduce_max_vi4(v4);
  v14 = ap_xnor_u8(v7, v11);
  v2 = ap_nor_u4(v10, v15);
  v10 = ap_xor_i4(v13, v10);
  { ap_u256 w = ap_ld_u256((char *)G + (v10 & 1) * 32); w[0] = v3; ap_st_u256((char *)G + (v15 & 1) * 32, w); v11 = ap_pack_64_16(w); }
  v13 = ap_sub_u4(v8, v4);
  v12 = ap_or_u64(v5, v15);
  v5 = ap_div_i32(v0, ((v15) & 7) | 1);
  v9 = ap_shr_u64(v13, (v12) & 7);
  v11 = ap_cmov_gt_i64(v1, v8, v10);
  for (int i22 = 0; i22 < nloop; i22++) {
    v12 = ap_vadd_vu8(v11, v6);
    v15 = ap_cmov_ge_u16(v4, v3, v7);
    v1 = ap_ld_i32((char *)G + ((v4 & 3) * 8 + 0));
    v8 = h1(v2, v3);
    { ap_u256 w = ap_ld_u256((char *)G + (v7 & 1) * 32); w[2] = v12; ap_st_u256((char *)G + (v14 & 1) * 32, w); v7 = ap_pack_64_16(w); }
    ;
  }
  q0 = ap_ld_u128((char *)G + (v5 & 3) * 16);
  v14 = ap_cmov_eq_i64(v14, v8, v12);
  v9 = ap_div_u4(v0, ((v6) & 7) | 1);
  v4 = ap_cmov_gt_i4(v9, v14, v10);
  q0[0] = v8; v0 = ap_xor_i64(q0[1], v15);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15;
  OUT[16] = q0[0] ^ q1[1]; OUT[17] = q2[0] ^ (q3[1] >> 3); return 0; }
