#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[14]; int nloop = 20, nlim = 39;
static const long long INIT[26] = {(long long)0xdafc01a3bc22ff03ULL,(long long)0xeb59ab59df84f468ULL,(long long)0x8f8a1d1185cf28fdULL,-20,(long long)0x22c88b33718e982aULL,(long long)0x8e0618aa781e3c3fULL,134,(long long)0x9e9f6520aaf93f2bULL,-251,(long long)0xe0e6c53f9c8290ceULL,-124,-117,(long long)0x9ac023249c88a9e5ULL,(long long)0x783e67ac2a3a9755ULL,80,61,(long long)0x2c73841bf48b62deULL,(long long)0xf1832ebaa807f83fULL,(long long)0x677efabe0021dfccULL,(long long)0x53b23755bc42aa17ULL,85,(long long)0xaf7b39ced9e5f051ULL,(long long)0xcdace2e1f38ad690ULL,(long long)0xa0cfdd19338ad4bfULL,(long long)0x5d2d30293c3d3111ULL,(long long)0x55b8ea22e831878fULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_xnor_i4(v0, v0);
  v3 = ap_nor_i4(v3, v2);
  v1 = ap_or_u64(v2, v3);
  v2 = ap_mul_i4(v1, v1);
  v3 = ap_nand_u16(v1, v1);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_xor_i4(v0, v1);
  v2 = ap_or_i8(v2, v0);
  v1 = ap_xor_i64(v3, v3);
  v1 = ap_mul_u32(v1, v2);
  v0 = ap_or_i64(v2, v1);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v8 = ap_shl_u16(v6, (v5) & 7);
  v2 = ap_nand_i16(v3, v6);
  for (int i2 = 0; i2 < nloop; i2++) {
    v9 = ap_ld_be32((char *)G + (((v2 & 7) * 8) + 0));
    v2 = ap_xor_i4(v2, v3);
    v5 = ap_shr_i4(v5, (v8) & 7);
    v3 = ap_sub_i16(v7, v4);
    v7 = ap_nor_i4(v7, v8);
    v8 = ap_shr_u8(v4, (v4) & 7);
    v0 = ap_pack_64_32(v4, v6);
  }
  v3 = ap_xor_u16(v2, v1);
  v0 = ap_ld_i64((char *)G + ((v6 & 7) * 8 + 0));
  v7 = (ap_word)((unsigned long long)(v4) * (unsigned long long)(v0) + 0ULL);
  for (int i12 = 0; i12 < 12; i12++) {
    v2 = ap_vreduce_add_vu8(v0);
    v3 = v4 ^ ap_set(0, 1033);
    v9 = ap_sub_i8(v1, v8);
    v9 = ap_addi_u16(v1, 100);
    v7 = ap_addi_i8(v1, 100);
    v2 = v7 ^ ap_set(6, 9511);
    v4 = ap_xnor_u16(v0, v5);
    v4 = ap_addi_u4(v4, 255);
    v7 = ap_div_u4(v9, ((v3) & 7) | 1);
    v6 = ap_sub_u8(v7, v7);
    ;
  }
  v0 = ap_addi_u64(v3, 0);
  v2 = ap_slice(v7, 16, 15);
  v4 = v8 ^ ap_set(0, 27841);
  v8 = ap_shl_i4(v0, (v0) & 7);
  for (int i26 = 0; i26 < 12; i26++) {
    v0 = v3 ^ ap_set(6, 10435);
    v6 = ap_vcast_vi8_from_vu8(v2);
    v7 = ap_ld_be32((char *)G + (((v4 & 7) * 8) + 0));
    v1 = (ap_word)((unsigned long long)(v6) * (unsigned long long)(v6) + 100ULL);
    v0 = ap_slice(v3, 30, 21);
    v0 = v5 ^ ap_set(6, 4609);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9;
  OUT[10] = q0[0] ^ q1[1]; OUT[11] = q2[0] ^ (q3[1] >> 3); return 0; }
