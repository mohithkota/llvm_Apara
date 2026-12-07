#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[10]; int nloop = 25, nlim = 7;
static const long long INIT[22] = {(long long)0x81cb5dbff3ab5550ULL,-265,-14,(long long)0x130bb8befadaec56ULL,(long long)0xbc07ba619f304626ULL,(long long)0xca772196f1ab2f5bULL,(long long)0xe49d6ce43dcf7caULL,137,229,-290,(long long)0x404c73a9af3eb926ULL,(long long)0x74ac898dcd249724ULL,(long long)0x243c94737e3aa5fdULL,248,(long long)0x6c6f1fb33f404c82ULL,-136,-163,151,(long long)0xd21b5d3250ce1c3bULL,(long long)0xb4b978fb096001bcULL,(long long)0xb894d7526166f009ULL,185};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_sub_u8(v3, v0);
  v0 = ap_or_u8(v1, v0);
  v1 = ap_nand_i64(v2, v1);
  v1 = ap_add_u8(v2, v1);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v5 = v3 ^ ap_set(5, 58532);
  v3 = ap_addi_i64(v4, 100);
  v5 = ap_ld_i8((char *)G + ((v2 & 3) * 8 + 0));
  v5 = ap_nor_i64(v1, v4);
  v3 = v0 ^ ap_set(2, 7963);
  v4 = ap_ld_u32((char *)G + ((v5 & 3) * 8 + 4));
  v5 = ap_xnor_u8(v0, v1);
  { long long ix = 127; for (int j = 0; j < 22; j++) { v0 = ap_add_i64(v4, ap_ldpi_i8((char *)G, &ix, -3)); v5 = ap_add_i32(v0, j); } }
  v1 = ap_vcast_vu8_from_vi8(v1);
  { long long ix = 126; for (int j = 0; j < 5; j++) { v0 = ap_mul_i64(v4, ap_ldpi_u16((char *)G, &ix, -2)); v4 = ap_add_i32(v1, j); } }
  v4 = ap_sub_i64(v1, v4);
  v2 = v0 ^ ap_set(1, 64172);
  for (int i12 = 0; i12 < nlim; i12++) {
    v5 = ap_slice(v2, 44, 30);
    v1 = ap_slice(v0, 7, 3);
    v1 = ap_abs_vi4(v5);
    v0 = (ap_word)((unsigned long long)(v5) * (unsigned long long)(v5) + 0ULL);
    v3 = ap_slice(v5, 50, 44);
    v2 = ap_vcast_vi16_from_vu16(v2);
    v5 = ap_slice(v0, 61, 4);
    ;
  }
  { long long ix = 0; for (int j = 0; j < 17; j++) { v1 = ap_xor_i64(v2, ap_ldpi_i8((char *)G, &ix, 3)); v3 = ap_add_i32(v3, j); } }
  v3 = ap_or_u4(v4, v1);
  v0 = (ap_word)((unsigned long long)(v4) * (unsigned long long)(v1) + 65535ULL);
  v0 = ap_cmov_ge_i4(v2, v4, v1);
  for (int i23 = 0; i23 < nlim; i23++) {
    { ap_u256 w = ap_ld_u256((char *)G + (v2 & 1) * 32); w[3] = v1; ap_st_u256((char *)G + (v3 & 1) * 32, w); v5 = ap_pack_64_16(w); }
    v3 = (ap_word)((unsigned long long)(v3) * (unsigned long long)(v0) + 32768ULL);
    q3[1] = v0; v5 = ap_xor_i64(q2[0], v5);
    v0 = ap_div_u8(v1, ((v5) & 7) | 1);
    v5 = v4 ^ ap_set(0, 30103);
  }
  v3 = ap_mul_u8(v2, v2);
  for (int i29 = 0; i29 < 12; i29++) {
    v1 = ap_shl_u32(v0, (v1) & 7);
    v2 = ap_and_i32(v1, v3);
    v2 = ap_xnor_i16(v3, v5);
    v0 = ap_sub_u4(v2, v2);
    v5 = ap_div_i32(v5, ((v5) & 7) | 1);
    q1 = ap_ld_u128((char *)G + (v3 & 3) * 16);
    q1[1] = v1; v4 = ap_xor_i64(q0[1], v4);
    v1 = ap_xnor_u8(v3, v3);
    v1 = ap_shr_u64(v0, (v3) & 7);
    v5 = ap_div_i4(v0, ((v3) & 7) | 1);
  }
  v5 = ap_vreduce_max_vi4(v1);
  v0 = ap_dot_vi16(v2, v2);
  v0 = ap_addi_i4(v5, 0);
  for (int i42 = 0; i42 < nloop; i42++) {
    v0 = ap_addi_u8(v3, 1);
    v5 = ap_vreduce_max_vi8(v5);
    v2 = ap_slice(v3, 25, 7);
    v3 = ap_addi_u32(v4, 5);
    ap_st_i32((char *)G + ((v2 & 15) * 8 + 4), v4);
    ;
  }
  { long long ix = 0; for (int j = 0; j < 3; j++) { v3 = ap_sub_i64(v3, ap_ldpi_u32((char *)G, &ix, 3)); v3 = ap_add_i32(v2, j); } }
  for (int i48 = 0; i48 < nlim; i48++) {
    v5 = ap_dot_acc_vu8(v4, v5, v2);
    v1 = (ap_word)((unsigned long long)(v3) * (unsigned long long)(v3) + 5ULL);
    v4 = ap_and_i32(v0, v4);
    { int c = 0; while (c < 6 && ap_and_u8(v2, v0) != 0) { v3 = ap_shr_u8(v0, 1); v4 = ap_add_i64(v4, c); c++; } }
    v0 = ap_cmov_ge_i16(v5, v4, v5);
    v3 = ap_ld_be32((char *)G + (((v2 & 7) * 8) + 0));
    v3 = ap_addi_i64(v4, 305419896);
    v1 = ap_dot_vi32(v2, v5);
  }
  { ap_u256 w = ap_ld_u256((char *)G + (v0 & 1) * 32); w[2] = v4; ap_st_u256((char *)G + (v1 & 1) * 32, w); v1 = ap_pack_64_16(w); }
  for (int i57 = 0; i57 < nlim; i57++) {
    v2 = ap_vmul_vi16(v1, v0);
    v0 = ap_nor_i32(v0, v2);
    v3 = ap_or_i32(v3, v1);
    v2 = ap_ld_i16((char *)G + ((v4 & 15) * 8 + 0));
    v5 = ap_slice(v3, 36, 23);
    ap_st_i64((char *)G + ((v1 & 3) * 8 + 0), v1);
    v0 = ap_vcast_vu32_from_vi32(v4);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5;
  OUT[6] = q0[0] ^ q1[1]; OUT[7] = q2[0] ^ (q3[1] >> 3); return 0; }
