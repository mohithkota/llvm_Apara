#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[14]; int nloop = 12, nlim = 26;
static const long long INIT[26] = {(long long)0x545aeed9f2db90f8ULL,173,-235,-295,(long long)0xe81bed80c03e39aULL,(long long)0xa77098729a88b311ULL,245,(long long)0xa189aa2a34b53dd9ULL,180,-211,(long long)0xcb6284ad8b9f38d3ULL,-133,(long long)0xb076bb55f1a6bd9cULL,(long long)0xf2a85ef397b0c979ULL,-194,234,(long long)0x8dca1b9c55ed9fb9ULL,17,(long long)0xb17fff1d407389a3ULL,11,(long long)0xac7bed13b4722991ULL,(long long)0xcd4eaa01ae4dab71ULL,(long long)0xceaefb0bd9ed1afULL,(long long)0x54372fe2300c42ffULL,(long long)0x9ac213b232f6ff48ULL,(long long)0xf977982711c1c00ULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  { long long ix = 124; for (int j = 0; j < 29; j++) { v4 = ap_mul_i64(v6, ap_ldpi_i32((char *)G, &ix, -1)); v8 = ap_add_i32(v0, j); } }
  { long long ix = 0; for (int j = 0; j < 21; j++) { v5 = ap_xor_i64(v1, ap_ldpi_i8((char *)G, &ix, 2)); v4 = ap_add_i32(v7, j); } }
  v6 = ap_nor_u8(v3, v7);
  v3 = ap_xor_i8(v3, v5);
  v4 = ap_shr_u32(v1, (v6) & 7);
  ap_st_u128((char *)G + (v0 & 3) * 16, q1);
  v6 = ap_ld_u32((char *)G + ((v9 & 3) * 8 + 0));
  q3[1] = v2; v3 = ap_xor_i64(q3[0], v5);
  v3 = ap_dot_vi8(v2, v0);
  v1 = ap_div_u32(v6, ((v5) & 7) | 1);
  for (int i10 = 0; i10 < 8; i10++) {
    ap_st_i8((char *)G + ((v9 & 7) * 8 + 6), v3);
    v0 = ap_shl_i32(v4, (v5) & 7);
    v9 = ap_nor_i4(v0, v9);
    v5 = ap_and_i8(v8, v4);
    v1 = ap_shr_i32(v3, (v4) & 7);
    v1 = ap_abs_vu32(v5);
    v3 = ap_vcast_vi16_from_vu16(v7);
    v8 = ap_ld_be64((char *)G + (((v0 & 7) * 8) + 0));
    v6 = ap_dot_acc_vi32(v2, v2, v2);
    ;
  }
  v9 = ap_vreduce_add_vu4(v5);
  v4 = ap_dot_acc_vu4(v0, v3, v2);
  v3 = ap_shl_u32(v4, (v2) & 7);
  for (int i22 = 0; i22 < nlim; i22++) {
    v4 = ap_add_i8(v0, v4);
    v7 = ap_slice(v3, 38, 11);
    v5 = ap_cmov_eq_i64(v7, v7, v9);
    v7 = ap_xnor_i64(v3, v0);
    ap_st_u16((char *)G + ((v5 & 3) * 8 + 2), v4);
    v5 = ap_vmul_rep_vu16(v2, v2);
    q0 = ap_ld_u128((char *)G + (v2 & 3) * 16);
    ;
  }
  { long long ix = 120; for (int j = 0; j < 5; j++) { v3 = ap_mul_i64(v7, ap_ldpi_i64((char *)G, &ix, -3)); v0 = ap_add_i32(v3, j); } }
  v5 = ap_shr_u8(v4, (v6) & 7);
  if ((v2 & 15) == 1) { v5 = ap_add_i64(v0, v6); } else { v5 = ap_xor_i64(v8, v5); }
  { long long ix = 124; for (int j = 0; j < 15; j++) { v2 = ap_xor_i64(v1, ap_ldpi_u32((char *)G, &ix, -2)); v5 = ap_xor_i64(v6, j); } }
  for (int i33 = 0; i33 < nloop; i33++) {
    v4 = ap_ld_i16((char *)G + ((v8 & 7) * 8 + 2));
    v9 = ap_vadd_rep_vu8(v2, v9);
    v5 = ap_xor_u64(v8, v4);
    v2 = ap_vmul_vi16(v1, v3);
  }
  for (int i37 = 0; i37 < nloop; i37++) {
    v8 = ap_and_i64(v3, v4);
    v0 = (ap_word)((unsigned long long)(v0) * (unsigned long long)(v1) + 65535ULL);
    { long long ix = 112; v3 = ap_xor_i64(v2, ap_ldpi_u16((char *)G, &ix, -3)); v7 = ap_add_i64(v9, ix); }
    v1 = ap_vreduce_add_vi4(v1);
    v4 = ap_cmov_lt_i16(v0, v0, v3);
    v1 = ap_slice(v9, 63, 1);
    v1 = ap_vreduce_add_vi16(v8);
    v9 = ap_mul_u16(v7, v4);
    v9 = ap_vadd_rep_vu32(v9, v5);
    v2 = ap_addi_i64(v1, 100);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9;
  OUT[10] = q0[0] ^ q1[1]; OUT[11] = q2[0] ^ (q3[1] >> 3); return 0; }
