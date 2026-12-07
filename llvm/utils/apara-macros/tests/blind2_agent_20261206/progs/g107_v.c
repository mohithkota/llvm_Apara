#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[14]; int nloop = 36, nlim = 30;
static volatile const long long INIT[26] = {-159,(long long)0xc11bc1bf8b4260e7ULL,(long long)0x982a72f94bad4216ULL,(long long)0xe822a8eea8d8437bULL,20,(long long)0x96fb25c7e82edc3fULL,(long long)0xbc0a02bd273f492aULL,(long long)0x5f414f3f3e818206ULL,(long long)0x2932147ff4bbd3e7ULL,(long long)0x2742be66300bc319ULL,(long long)0x3e3d03ae16a0378dULL,(long long)0xdb107a986f2de596ULL,-227,109,5,-253,5,(long long)0x911492fd3827630fULL,(long long)0xc8e8d14dfff6758aULL,(long long)0xcc3cc3c7359b37aeULL,-77,191,(long long)0x8c0663c0cc4b9240ULL,224,(long long)0x618b770701d79185ULL,279};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_nand_u8(v0, v2);
  v3 = ap_and_u8(v2, v2);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_xnor_i32(v3, v3);
  v2 = ap_nor_u16(v3, v3);
  v3 = ap_mul_i16(v0, v1);
  v0 = ap_and_i64(v2, v1);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  q2 = ap_ld_u128((char *)G + (v3 & 3) * 16);
  v2 = ap_div_i8(v2, ((v7) & 7) | 1);
  v1 = ap_and_i4(v1, v4);
  v0 = ap_nand_u8(v2, v3);
  ap_st_u8((char *)G + ((v5 & 15) * 8 + 4), v0);
  for (int i5 = 0; i5 < nloop; i5++) {
    v8 = ap_mul_i32(v6, v1);
    v8 = ap_slice(v9, 16, 1);
    v7 = v9 ^ ap_set(5, 48062);
    v3 = ap_shl_i32(v6, (v6) & 7);
    v6 = ap_addi_u8(v9, 1);
    q0 = ap_ld_u128((char *)G + (v1 & 3) * 16);
    v4 = ap_cmov_ne_i32(v3, v1, v4);
    v4 = ap_nand_i64(v1, v7);
    v3 = ap_vsub_vi16(v6, v2);
    v7 = ap_shl_u4(v2, (v4) & 7);
    ;
  }
  if ((v6 & 15) == 0) { v6 = ap_add_i64(v7, v7); } else { v6 = ap_xor_i64(v8, v6); }
  v4 = ap_cmov_lt_i32(v1, v0, v1);
  for (int i17 = 0; i17 < nlim; i17++) {
    v0 = ap_xor_u64(v3, v6);
    v2 = ap_abs_vi16(v6);
    v1 = ap_shr_i64(v7, (v8) & 7);
    if ((v6 & 15) == 0) { v6 = ap_add_i64(v2, v5); } else { v7 = ap_xor_i64(v7, v6); }
    { long long ix = 8; v0 = ap_xor_i64(v2, ap_ldpi_u8((char *)G, &ix, 1)); v2 = ap_add_i64(v0, ix); }
    v6 = ap_or_u4(v8, v8);
    v4 = ap_ld_be64((char *)G + (((v1 & 7) * 8) + 0));
    if ((v9 & 15) != 1) { v9 = ap_add_i64(v6, v1); } else { v7 = ap_xor_i64(v4, v4); }
    v5 = ap_nand_i32(v6, v2);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9;
  OUT[10] = q0[0] ^ q1[1]; OUT[11] = q2[0] ^ (q3[1] >> 3); return 0; }
