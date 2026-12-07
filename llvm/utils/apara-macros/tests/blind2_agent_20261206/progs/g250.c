#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[28]; int nloop = 19, nlim = 35;
static const long long INIT[40] = {-260,(long long)0x2a8e66fdef1dd421ULL,118,(long long)0x760b2c7a6c028066ULL,286,(long long)0x938abedce49d060eULL,-138,-122,(long long)0xedb3867d3090dd3cULL,(long long)0xd0149b2036b3d642ULL,(long long)0xbcdfef28d769a185ULL,(long long)0xbdf5128474daff0dULL,94,187,(long long)0x31e94ecc372704afULL,169,36,66,-83,(long long)0x1840f2f5d3720f5eULL,-254,(long long)0x62b032ffdbd114deULL,-58,(long long)0x92096b774f064e07ULL,(long long)0xca9e615ac7f16613ULL,(long long)0x850a4ab9a78277a0ULL,283,(long long)0xc1a02ac6bfb3d821ULL,(long long)0xbdc18198aa5f6dc8ULL,(long long)0x1f7486b7fe0e7795ULL,-32,216,-180,(long long)0xb2aefd4da3527530ULL,(long long)0xe8c0aeecaafba8f9ULL,(long long)0x6c3ed37cf2da46cULL,(long long)0x4e7a3969a3a87c4aULL,239,(long long)0x741e501b0b080d39ULL,-163};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_mul_u8(v2, v1);
  v2 = ap_xor_u8(v0, v0);
  v0 = ap_add_i32(v2, v2);
  v2 = ap_or_u32(v3, v3);
  v2 = ap_xnor_u8(v0, v3);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v22 = ap_vadd_vu8(v15, v4);
  v21 = ap_sub_u16(v11, v9);
  v2 = ap_vreduce_max_vi8(v7);
  v23 = ap_nor_u64(v10, v2);
  { long long ix = 0; for (int j = 0; j < 12; j++) { v5 = ap_add_i64(v23, ap_ldpi_i32((char *)G, &ix, 2)); v0 = ap_xor_i64(v4, j); } }
  v8 = ap_nor_i32(v10, v1);
  v6 = ap_ld_i64((char *)G + ((v9 & 7) * 8 + 0));
  for (int i7 = 0; i7 < nloop; i7++) {
    v18 = ap_add_i32(v11, v3);
    ap_st_u32((char *)G + ((v22 & 7) * 8 + 0), v7);
    v17 = ap_or_u8(v20, v20);
    v0 = ap_cmov_ne_u32(v15, v7, v11);
    v2 = ap_vcast_vu32_from_vi32(v2);
    v18 = ap_vsub_vu8(v14, v23);
    v0 = ap_nor_u32(v0, v15);
    v7 = ap_div_u64(v5, ((v6) & 7) | 1);
  }
  ap_st_i32((char *)G + ((v20 & 3) * 8 + 0), v3);
  v21 = ap_addi_i32(v4, -1);
  ap_st_i8((char *)G + ((v14 & 7) * 8 + 5), v20);
  v15 = ap_ld_be32((char *)G + (((v16 & 7) * 8) + 0));
  { long long ix = 0; for (int j = 0; j < 6; j++) { v14 = ap_mul_i64(v20, ap_ldpi_u8((char *)G, &ix, 2)); v1 = ap_xor_i64(v1, j); } }
  v13 = ap_nor_i4(v7, v5);
  ap_st_i16((char *)G + ((v15 & 3) * 8 + 0), v7);
  v14 = ap_abs_vi4(v20);
  v17 = ap_and_i16(v9, v6);
  { long long ix = 124; for (int j = 0; j < 4; j++) { v15 = ap_add_i64(v23, ap_ldpi_i32((char *)G, &ix, -3)); v14 = ap_xor_i64(v1, j); } }
  v13 = ap_xnor_u4(v22, v13);
  v3 = ap_dot_vu32(v14, v21);
  { long long ix = 126; for (int j = 0; j < 22; j++) { v22 = ap_sub_i64(v11, ap_ldpi_i16((char *)G, &ix, -1)); v9 = ap_xor_i64(v22, j); } }
  v7 = ap_shr_i8(v4, (v22) & 7);
  v12 = ap_slice(v19, 16, 14);
  v18 = ap_xor_u4(v15, v12);
  v14 = ap_or_i32(v16, v13);
  for (int i32 = 0; i32 < nloop; i32++) {
    v23 = ap_div_u8(v13, ((v14) & 7) | 1);
    v7 = ap_or_u16(v14, v19);
    v8 = ap_slice(v20, 52, 49);
    v19 = ap_shl_i64(v5, (v20) & 7);
    v15 = ap_cmov_le_i4(v10, v4, v10);
    v2 = ap_dot_vi32(v1, v19);
    v7 = ap_add_i32(v19, v16);
    H[(v12 & 31)] = (unsigned char)(v21);
    ;
  }
  v3 = ap_shr_i16(v11, (v7) & 7);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
