#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[14]; int nloop = 24, nlim = 29;
static const long long INIT[26] = {(long long)0x6a13fa0366ea2e5fULL,(long long)0x537dea91b5bde290ULL,(long long)0x29f648bfe59cdf78ULL,(long long)0x971ab5d462b2c9ecULL,(long long)0xdd07253495a3f8b5ULL,-89,(long long)0x87112f01af680a0aULL,(long long)0x5143cf5e01d55c56ULL,(long long)0xc493dbafdc790e3fULL,(long long)0xb7c03d2504e6fae7ULL,31,32,(long long)0xd7078fc7956926a1ULL,241,(long long)0x1a81d1750753af67ULL,-233,106,201,(long long)0xa2b07a8e6e29b01bULL,(long long)0xc2166f3fa629b719ULL,-214,(long long)0x99575cc68451a302ULL,(long long)0x83e19a188555c88bULL,103,(long long)0x103a800cee7fa22eULL,12};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_add_i32(v2, v0);
  v1 = ap_and_i32(v1, v3);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_mul_i64(v2, v2);
  v3 = ap_and_i32(v2, v3);
  v1 = ap_add_i32(v2, v0);
  v1 = ap_nand_i16(v2, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  { long long ix = 120; for (int j = 0; j < 11; j++) { v8 = ap_mul_i64(v5, ap_ldpi_i64((char *)G, &ix, -1)); v7 = ap_xor_i64(v6, j); } }
  { long long ix = 126; for (int j = 0; j < 16; j++) { v2 = ap_mul_i64(v1, ap_ldpi_u16((char *)G, &ix, -3)); v4 = ap_add_i32(v5, j); } }
  v3 = ap_nand_u32(v0, v6);
  v9 = ap_shr_u32(v3, (v2) & 7);
  { long long ix = 127; for (int j = 0; j < 14; j++) { v2 = ap_xor_i64(v2, ap_ldpi_i8((char *)G, &ix, -1)); v5 = ap_add_i32(v0, j); } }
  q3 = ap_ld_u128((char *)G + (v9 & 3) * 16);
  for (int i6 = 0; i6 < 16; i6++) {
    v1 = ap_div_i64(v0, ((v5) & 7) | 1);
    v4 = ap_div_i32(v0, ((v1) & 7) | 1);
    v6 = ap_nand_i64(v2, v8);
    v5 = ap_add_u8(v7, v7);
  }
  v5 = ap_slice(v5, 14, 8);
  ap_st_u64((char *)G + ((v3 & 7) * 8 + 0), v3);
  v7 = ap_shl_i16(v8, (v7) & 7);
  v8 = ap_sub_u32(v4, v1);
  v1 = ap_vadd_rep_vu8(v3, v7);
  v3 = ap_dot_vu32(v7, v2);
  { long long ix = 120; for (int j = 0; j < 7; j++) { v7 = ap_sub_i64(v3, ap_ldpi_i64((char *)G, &ix, -2)); v9 = ap_xor_i64(v9, j); } }
  v1 = ap_and_u64(v3, v8);
  q2 = ap_ld_u128((char *)G + (v7 & 3) * 16);
  v3 = ap_addi_u8(v6, -305419896);
  v5 = ap_addi_i32(v9, 305419896);
  v1 = ap_ld_u16((char *)G + ((v0 & 7) * 8 + 0));
  v2 = ap_slice(v0, 63, 18);
  v4 = ap_dot_acc_vu8(v8, v9, v6);
  ap_st_u64((char *)G + ((v7 & 7) * 8 + 0), v3);
  for (int i25 = 0; i25 < nlim; i25++) {
    v4 = ap_vreduce_min_vi16(v0);
    v4 = ap_pack_64_32(v9, v6);
    v4 = ap_ld_u8((char *)G + ((v8 & 3) * 8 + 0));
    q3[0] = v4; v4 = ap_xor_i64(q1[1], v0);
    if ((v7 & 15) == 0) { v5 = ap_add_i64(v5, v9); } else { v9 = ap_xor_i64(v0, v2); }
    v8 = ap_vreduce_min_vi32(v8);
    v4 = ap_nor_i64(v6, v1);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9;
  OUT[10] = q0[0] ^ q1[1]; OUT[11] = q2[0] ^ (q3[1] >> 3); return 0; }
