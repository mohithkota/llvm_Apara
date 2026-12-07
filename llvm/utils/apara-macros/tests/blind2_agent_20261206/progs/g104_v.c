#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[10]; int nloop = 23, nlim = 25;
static volatile const long long INIT[22] = {(long long)0x200764cab6bc4b02ULL,-283,-193,-180,(long long)0x5467820bc0e52aedULL,(long long)0xdcbe01110f9489e6ULL,(long long)0x6421e6d341c52ba7ULL,-125,119,(long long)0x894ce5987205e618ULL,(long long)0x2e018eeff621e7e8ULL,-260,(long long)0xc91d1da49907b0d0ULL,-133,(long long)0x5784c5df6a2fea7cULL,58,254,(long long)0x183b1e4dd73ae137ULL,(long long)0x76010545aae65ce7ULL,260,(long long)0xe9ed755a21d358deULL,(long long)0x2de82be426097abdULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < nloop; i0++) {
    v0 = ap_nand_i8(v1, v0);
    v0 = ap_and_i8(v3, v4);
    v4 = ap_cmov_ne_u8(v3, v4, v1);
    v0 = ap_vcast_vi16_from_vu16(v5);
    v5 = ap_nand_u32(v4, v5);
    v0 = ap_vcast_vi32_from_vu32(v2);
    v1 = ap_ld_be64((char *)G + (((v3 & 7) * 8) + 0));
    ;
  }
  { long long ix = 127; for (int j = 0; j < 23; j++) { v4 = ap_xor_i64(v5, ap_ldpi_i8((char *)G, &ix, -3)); v0 = ap_add_i32(v3, j); } }
  v2 = ap_mul_u8(v4, v1);
  { long long ix = 120; for (int j = 0; j < 15; j++) { v5 = ap_add_i64(v5, ap_ldpi_i64((char *)G, &ix, -1)); v1 = ap_add_i32(v3, j); } }
  v1 = ap_addi_u32(v3, 5);
  v0 = ap_or_u64(v3, v1);
  ap_st_u128((char *)G + (v3 & 3) * 16, q0);
  v4 = ap_nor_u64(v3, v2);
  for (int i14 = 0; i14 < nloop; i14++) {
    v0 = ap_cmov_ge_i16(v1, v4, v2);
    v2 = ap_vmul_vi8(v4, v3);
    v1 = ap_mul_i16(v3, v0);
    v5 = ap_div_i4(v2, ((v0) & 7) | 1);
    v1 = ap_xor_i8(v4, v3);
    v2 = ap_and_i8(v0, v2);
    v5 = ap_ld_u64((char *)G + ((v3 & 7) * 8 + 0));
    { ap_u256 w = ap_ld_u256((char *)G + (v5 & 1) * 32); w[1] = v4; ap_st_u256((char *)G + (v5 & 1) * 32, w); v1 = ap_pack_64_16(w); }
    v0 = ap_xor_i16(v4, v2);
    v4 = ap_nor_i64(v1, v1);
  }
  v4 = ap_xnor_u4(v1, v1);
  { long long ix = 0; for (int j = 0; j < 9; j++) { v0 = ap_sub_i64(v5, ap_ldpi_i32((char *)G, &ix, 1)); v4 = ap_xor_i64(v1, j); } }
  for (int i26 = 0; i26 < nloop; i26++) {
    q2 = ap_ld_u128((char *)G + (v4 & 3) * 16);
    v0 = ap_cmov_ge_i16(v4, v4, v1);
    v5 = ap_xor_i32(v5, v1);
    v5 = ap_dot_acc_vi8(v2, v3, v2);
    ;
  }
  v4 = ap_abs_vi4(v5);
  if ((v3 & 7) == 1) { v0 = ap_add_i64(v2, v2); } else { v5 = ap_xor_i64(v4, v5); }
  v3 = ap_slice(v0, 39, 0);
  v0 = ap_or_u64(v0, v2);
  { long long ix = 0; for (int j = 0; j < 24; j++) { v3 = ap_xor_i64(v1, ap_ldpi_i8((char *)G, &ix, 2)); v2 = ap_xor_i64(v4, j); } }
  for (int i35 = 0; i35 < nloop; i35++) {
    v0 = ap_addi_i4(v0, 128);
    v4 = ap_addi_u8(v4, 0);
    v4 = ap_mul_u64(v0, v1);
    v0 = ap_dot_acc_vu8(v1, v1, v4);
    v3 = ap_add_i16(v4, v5);
  }
  v5 = ap_addi_u64(v0, -100);
  v3 = ap_mul_u16(v0, v0);
  for (int i42 = 0; i42 < 16; i42++) {
    v1 = ap_ld_be64((char *)G + (((v4 & 7) * 8) + 0));
    v5 = (ap_word)((unsigned long long)(v5) * (unsigned long long)(v0) + 32767ULL);
    v1 = ap_vsub_rep_vu32(v0, v1);
    ap_st_u16((char *)G + ((v1 & 3) * 8 + 0), v4);
    v3 = ap_and_i32(v4, v5);
    v4 = ap_vreduce_add_vu16(v4);
    v5 = ap_nand_i8(v1, v0);
    v2 = ap_div_i4(v3, ((v1) & 7) | 1);
    v2 = v4 ^ ap_set(7, 37146);
    v0 = ap_vcast_vi16_from_vu16(v0);
  }
  v5 = ap_vadd_rep_vi8(v2, v0);
  for (int i53 = 0; i53 < nlim; i53++) {
    v3 = ap_sub_u32(v3, v3);
    v3 = ap_cmov_lt_i64(v2, v0, v1);
    if ((v1 & 1) != 0) { v4 = ap_add_i64(v4, v0); } else { v3 = ap_xor_i64(v2, v3); }
    v0 = ap_shl_i32(v5, (v5) & 7);
    q1 = ap_ld_u128((char *)G + (v3 & 3) * 16);
    v4 = ap_cmov_ge_i64(v0, v0, v1);
    if ((v2 & 1) != 1) { v4 = ap_add_i64(v4, v0); } else { v1 = ap_xor_i64(v0, v3); }
    v4 = ap_cmov_le_i8(v2, v1, v1);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5;
  OUT[6] = q0[0] ^ q1[1]; OUT[7] = q2[0] ^ (q3[1] >> 3); return 0; }
