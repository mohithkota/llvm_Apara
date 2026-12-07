#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[28]; int nloop = 14, nlim = 24;
static const long long INIT[40] = {258,(long long)0x93af3e61bc9269c6ULL,(long long)0x3423918dcac46535ULL,(long long)0xd645b0a2f28a9a7fULL,-32,(long long)0x2c1e9dd41bdca773ULL,-78,(long long)0xfb5df763b98fb5f2ULL,(long long)0x7316c0dff0117e88ULL,(long long)0x29941cf6337be2c2ULL,-24,-297,246,-114,(long long)0x50ab7caa6da8cdf6ULL,-286,243,(long long)0xcf9ffafd230a60ceULL,(long long)0xd8da33e274171bdfULL,-207,-95,(long long)0xc343f1ff646199fULL,155,(long long)0xf0c8fda7fb0617f4ULL,(long long)0x691dd0602e376eadULL,(long long)0xd74329cffa6756aeULL,285,(long long)0xa3114e49edefbfc3ULL,62,(long long)0x1f31651cf4b0df3dULL,(long long)0xe857713ed1554b4bULL,159,207,(long long)0x10606b37f12dbfa8ULL,(long long)0xa7367383fac72890ULL,288,(long long)0xe83ef2ec5ce3818ULL,(long long)0x506183e6700ff858ULL,(long long)0x648253edd6225924ULL,-226};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_sub_u32(v1, v0);
  v1 = ap_sub_i8(v1, v2);
  v3 = ap_or_i32(v0, v1);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_xor_i4(v2, v0);
  v1 = ap_sub_u16(v2, v2);
  v3 = ap_add_i16(v3, v2);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < nlim; i0++) {
    q0 = ap_ld_u128((char *)G + (v19 & 3) * 16);
    v21 = ap_slice(v4, 2, 1);
    v1 = ap_vreduce_add_vu8(v4);
    v0 = ap_vcast_vi8_from_vu8(v20);
    v0 = ap_cmov_le_i64(v8, v9, v22);
    v14 = ap_or_i16(v18, v3);
    v7 = ap_slice(v5, 13, 10);
    ;
  }
  for (int i7 = 0; i7 < nlim; i7++) {
    v0 = ap_pack_64_32(v10, v20);
    v14 = ap_ld_i32((char *)G + ((v16 & 7) * 8 + 4));
    v20 = ap_shr_u8(v21, (v7) & 7);
    v11 = ap_cmov_ne_u8(v23, v19, v10);
    v7 = ap_xor_i32(v8, v3);
    H[(v5 & 31)] = (unsigned char)(v4);
    v10 = ap_xor_i4(v5, v5);
    v20 = ap_vreduce_add_vu4(v5);
    v14 = h1(v5, v6);
    v4 = ap_slice(v14, 24, 17);
  }
  v9 = ap_slice(v16, 35, 16);
  for (int i18 = 0; i18 < 12; i18++) {
    v0 = ap_vadd_vu32(v18, v17);
    v20 = ap_vreduce_max_vu8(v8);
    v13 = ap_cmov_lt_i8(v4, v6, v6);
    ap_st_i32((char *)G + ((v18 & 7) * 8 + 0), v1);
  }
  for (int i22 = 0; i22 < 33; i22++) {
    if ((v2 & 1) == 0) { v13 = ap_add_i64(v1, v3); } else { v16 = ap_xor_i64(v10, v23); }
    v7 = ap_dot_vu32(v22, v2);
    v1 = ap_vcast_vi8_from_vu8(v10);
    v23 = ap_slice(v21, 27, 10);
    v1 = ap_xnor_i64(v1, v20);
    ap_st_i64((char *)G + ((v13 & 3) * 8 + 0), v4);
    v0 = ap_nor_u4(v17, v14);
    v22 = ap_vmul_vi8(v5, v9);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
