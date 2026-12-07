#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[10]; int nloop = 32, nlim = 6;
static const long long INIT[22] = {5,-156,(long long)0x12064aa22d2c87feULL,(long long)0x2195912ed1a8624aULL,(long long)0xc50e5d869f25d3e6ULL,(long long)0x501a0c8fadbb0f73ULL,(long long)0xd14120264ad9726fULL,-140,(long long)0x5428493fb40e5445ULL,173,(long long)0xedf11acc5cb423eaULL,-74,(long long)0x182f718e9b5bdd6cULL,(long long)0xa792e7f37fe89cd4ULL,283,(long long)0x79a5dfe04c97f91eULL,(long long)0x65acede1802bcfd3ULL,(long long)0xc8f96694c9b8bd13ULL,(long long)0xd824a137522db64cULL,(long long)0x208106ac1dba3d87ULL,-52,(long long)0x75fb80f4b439efb9ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_or_u64(v1, v2);
  v0 = ap_or_u16(v2, v2);
  v1 = ap_sub_i16(v3, v2);
  v2 = ap_add_u4(v2, v0);
  v2 = ap_and_u16(v0, v1);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  { long long ix = 0; for (int j = 0; j < 20; j++) { v0 = ap_xor_i64(v5, ap_ldpi_i16((char *)G, &ix, 3)); v2 = ap_xor_i64(v2, j); } }
  v1 = ap_ld_be32((char *)G + (((v5 & 7) * 8) + 0));
  v3 = (ap_word)((unsigned long long)(v1) * (unsigned long long)(v5) + 65535ULL);
  v3 = ap_mul_u4(v3, v5);
  for (int i4 = 0; i4 < 33; i4++) {
    v3 = h0(v3, v3);
    v4 = ap_mul_i8(v2, v2);
    q2 = ap_ld_u128((char *)G + (v2 & 3) * 16);
    v1 = ap_and_i16(v1, v1);
    v0 = ap_vcast_vu32_from_vi32(v4);
    v4 = ap_sub_u64(v5, v1);
    v1 = ap_cmov_le_i32(v4, v1, v3);
    v1 = ap_vcast_vu16_from_vi16(v5);
    v1 = ap_ld_u32((char *)G + ((v5 & 15) * 8 + 0));
  }
  v1 = ap_ld_u64((char *)G + ((v0 & 7) * 8 + 0));
  v0 = ap_vcast_vi32_from_vu32(v2);
  for (int i15 = 0; i15 < nloop; i15++) {
    v1 = ap_sub_i4(v4, v3);
    v2 = ap_ld_u64((char *)G + ((v2 & 7) * 8 + 0));
    v4 = ap_add_i64(v3, v5);
    v4 = ap_vadd_vu16(v4, v1);
    ;
  }
  v0 = ap_vcast_vi32_from_vu32(v2);
  for (int i20 = 0; i20 < nlim; i20++) {
    v5 = ap_addi_i64(v4, 255);
    v1 = ap_ld_be32((char *)G + (((v5 & 7) * 8) + 0));
    v1 = ap_cmov_le_u16(v0, v5, v1);
    v2 = ap_vcast_vi16_from_vu16(v0);
    v4 = ap_xor_i64(v2, H[(v4 & 31)]);
  }
  { long long ix = 126; for (int j = 0; j < 13; j++) { v0 = ap_add_i64(v3, ap_ldpi_i16((char *)G, &ix, -2)); v3 = ap_add_i32(v1, j); } }
  v0 = ap_vreduce_min_vi4(v1);
  for (int i27 = 0; i27 < nlim; i27++) {
    v3 = ap_cmov_eq_u8(v4, v5, v1);
    v4 = ap_ld_i64((char *)G + ((v4 & 15) * 8 + 0));
    v3 = ap_nand_i4(v2, v1);
    v1 = ap_slice(v1, 52, 11);
    v2 = v4 ^ ap_set(4, 41995);
    v0 = ap_ld_u32((char *)G + ((v2 & 15) * 8 + 0));
    v0 = v2 ^ ap_set(2, 17583);
    q0 = ap_ld_u128((char *)G + (v4 & 3) * 16);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5;
  OUT[6] = q0[0] ^ q1[1]; OUT[7] = q2[0] ^ (q3[1] >> 3); return 0; }
