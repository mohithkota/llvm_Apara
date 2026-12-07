#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[14]; int nloop = 14, nlim = 24;
static volatile const long long INIT[26] = {87,(long long)0x4ca8480914b6a7d8ULL,(long long)0xb6100e5a33b6f994ULL,-105,(long long)0xed8b333715aba695ULL,(long long)0x1a26e91b6c1c6788ULL,(long long)0xfd165fe2a8a73cf1ULL,-82,-244,277,158,(long long)0xb90500b9cebd2a36ULL,(long long)0xf14d6438a6682744ULL,(long long)0xc2540fb682df1791ULL,-82,-230,(long long)0xc4b18762e6deb162ULL,-186,-110,-60,-290,(long long)0xc6f4168dc8fe11e5ULL,(long long)0x5ce0911999008cb0ULL,(long long)0x3aefbde806eeed6cULL,194,-105};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_xnor_i16(v0, v1);
  v3 = ap_or_i4(v0, v2);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_nand_u8(v2, v2);
  v3 = ap_or_u32(v3, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  { long long ix = 0; for (int j = 0; j < 7; j++) { v0 = ap_sub_i64(v1, ap_ldpi_u32((char *)G, &ix, 3)); v4 = ap_xor_i64(v1, j); } }
  v8 = ap_dot_acc_vi16(v0, v1, v8);
  v5 = ap_dot_acc_vi8(v7, v6, v6);
  v9 = ap_vadd_vi32(v2, v8);
  v6 = ap_nand_i16(v9, v1);
  q0[0] = v7; v3 = ap_xor_i64(q0[1], v6);
  v6 = ap_cmov_eq_u32(v9, v6, v8);
  v1 = ap_ld_u64((char *)G + ((v1 & 3) * 8 + 0));
  v2 = ap_add_u32(v6, v2);
  { long long ix = 0; for (int j = 0; j < 26; j++) { v9 = ap_sub_i64(v6, ap_ldpi_i8((char *)G, &ix, 3)); v0 = ap_add_i32(v7, j); } }
  for (int i10 = 0; i10 < nlim; i10++) {
    v3 = ap_addi_i4(v6, 100);
    ap_st_u32((char *)G + ((v5 & 7) * 8 + 0), v2);
    v2 = ap_cmov_lt_i16(v0, v9, v2);
    v8 = ap_vadd_rep_vu8(v7, v8);
    v5 = ap_vmul_vi32(v1, v2);
  }
  { long long ix = 0; for (int j = 0; j < 10; j++) { v4 = ap_sub_i64(v1, ap_ldpi_i32((char *)G, &ix, 3)); v6 = ap_add_i32(v0, j); } }
  v6 = (ap_word)((unsigned long long)(v9) * (unsigned long long)(v5) + 0ULL);
  v8 = ap_abs_vi16(v6);
  v0 = ap_ld_i16((char *)G + ((v4 & 7) * 8 + 4));
  v9 = ap_vmul_vu32(v9, v7);
  if ((v1 & 1) == 0) { v8 = ap_add_i64(v1, v5); } else { v6 = ap_xor_i64(v3, v1); }
  for (int i21 = 0; i21 < nlim; i21++) {
    v4 = ap_vcast_vi8_from_vu8(v8);
    v4 = ap_cmov_ne_i64(v4, v4, v7);
    v7 = ap_add_u4(v4, v7);
    v6 = ap_ld_i64((char *)G + ((v1 & 3) * 8 + 0));
    v3 = ap_div_i4(v4, ((v4) & 7) | 1);
    v2 = ap_cmov_ne_i8(v7, v3, v2);
    v6 = ap_cmov_ne_u8(v8, v5, v3);
    v7 = ap_shl_i64(v9, (v1) & 7);
    v5 = ap_shl_i16(v0, (v5) & 7);
  }
  v5 = ap_add_u16(v7, v1);
  v2 = ap_nor_i32(v2, v8);
  v5 = ap_addi_i64(v6, -1);
  v8 = ap_dot_acc_vi32(v1, v7, v1);
  { long long ix = 0; for (int j = 0; j < 28; j++) { v5 = ap_sub_i64(v0, ap_ldpi_u8((char *)G, &ix, 1)); v0 = ap_xor_i64(v4, j); } }
  v9 = ap_nor_u64(v8, v9);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9;
  OUT[10] = q0[0] ^ q1[1]; OUT[11] = q2[0] ^ (q3[1] >> 3); return 0; }
