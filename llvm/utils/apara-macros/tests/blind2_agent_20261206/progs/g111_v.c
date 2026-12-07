#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[14]; int nloop = 40, nlim = 12;
static volatile const long long INIT[26] = {(long long)0xcfc98abd9dfe8107ULL,(long long)0xb2aa626a3190912eULL,(long long)0x2eed738a3acde9dbULL,126,-16,(long long)0xb7585115ce696a85ULL,58,(long long)0x50299879087aa4abULL,-56,162,(long long)0x6cd3e44fdef4789cULL,-190,(long long)0x75c5438756bd9ac3ULL,48,(long long)0x8012bdf4f37c87ffULL,-283,130,8,194,255,(long long)0xc4ca8e80aeaebecfULL,-141,-288,(long long)0xa7ca1715f7d1c3d8ULL,166,(long long)0xf951c1a7f07eb1d3ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_xor_i32(v3, v1);
  v2 = ap_nand_i4(v1, v1);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  { long long ix = 0; for (int j = 0; j < 5; j++) { v1 = ap_mul_i64(v5, ap_ldpi_i32((char *)G, &ix, 3)); v3 = ap_add_i32(v9, j); } }
  if ((v1 & 15) != 0) { v1 = ap_add_i64(v4, v4); } else { v1 = ap_xor_i64(v6, v2); }
  { long long ix = 127; for (int j = 0; j < 11; j++) { v3 = ap_xor_i64(v6, ap_ldpi_u8((char *)G, &ix, -2)); v9 = ap_add_i32(v0, j); } }
  for (int i3 = 0; i3 < nloop; i3++) {
    v4 = ap_ld_u8((char *)G + ((v2 & 7) * 8 + 5));
    v8 = ap_cmov_ge_i16(v9, v5, v9);
    v8 = ap_vmul_rep_vu8(v3, v9);
    v4 = ap_ld_be32((char *)G + (((v0 & 7) * 8) + 0));
    v7 = ap_vcast_vi32_from_vu32(v1);
    v9 = ap_pack_64_32(v5, v4);
    v5 = ap_dot_acc_vi32(v1, v0, v4);
    v8 = ap_or_u64(v1, v9);
    v5 = ap_cmov_ge_i4(v6, v4, v5);
    ;
  }
  { long long ix = 124; for (int j = 0; j < 10; j++) { v7 = ap_sub_i64(v9, ap_ldpi_i32((char *)G, &ix, -3)); v3 = ap_xor_i64(v7, j); } }
  { long long ix = 0; for (int j = 0; j < 3; j++) { v3 = ap_xor_i64(v4, ap_ldpi_u16((char *)G, &ix, 3)); v3 = ap_xor_i64(v8, j); } }
  v5 = (ap_word)((unsigned long long)(v6) * (unsigned long long)(v0) + 32768ULL);
  v6 = (ap_word)((unsigned long long)(v7) * (unsigned long long)(v2) + 305419896ULL);
  v6 = ap_vadd_rep_vu8(v3, v3);
  v8 = ap_vreduce_min_vu32(v3);
  v4 = ap_div_u64(v6, ((v7) & 7) | 1);
  v9 = (ap_word)((unsigned long long)(v3) * (unsigned long long)(v2) + 100ULL);
  { long long ix = 126; for (int j = 0; j < 20; j++) { v9 = ap_sub_i64(v8, ap_ldpi_i16((char *)G, &ix, -3)); v8 = ap_add_i32(v6, j); } }
  v1 = ap_add_i8(v3, v0);
  for (int i22 = 0; i22 < nloop; i22++) {
    v7 = ap_slice(v8, 19, 15);
    v0 = ap_ld_u64((char *)G + ((v7 & 7) * 8 + 0));
    v4 = ap_dot_acc_vi16(v3, v9, v6);
    v1 = ap_add_i32(v6, v3);
    v3 = ap_dot_vu4(v8, v3);
    v0 = ap_pack_64_32(v7, v4);
    v7 = ap_add_i4(v2, v9);
    v6 = ap_vadd_rep_vu8(v2, v4);
    v9 = ap_div_u64(v9, ((v4) & 7) | 1);
  }
  v9 = ap_dot_vi16(v1, v7);
  v9 = ap_add_i32(v1, v6);
  for (int i33 = 0; i33 < nlim; i33++) {
    ap_st_u8((char *)G + ((v9 & 7) * 8 + 0), v0);
    v1 = ap_vsub_rep_vu8(v2, v6);
    v8 = ap_cmov_eq_i8(v3, v4, v2);
    v9 = ap_sub_i32(v5, v3);
  }
  v1 = ap_mul_i16(v1, v1);
  ap_st_u32((char *)G + ((v9 & 3) * 8 + 4), v8);
  for (int i39 = 0; i39 < 16; i39++) {
    v3 = ap_vreduce_min_vi8(v7);
    v5 = ap_vcast_vi8_from_vu8(v4);
    v9 = ap_nor_i64(v4, v0);
    v9 = ap_vcast_vu8_from_vi8(v1);
    v4 = ap_slice(v1, 23, 8);
    q0 = ap_ld_u128((char *)G + (v0 & 3) * 16);
    ;
  }
  { long long ix = 0; for (int j = 0; j < 12; j++) { v1 = ap_xor_i64(v0, ap_ldpi_u16((char *)G, &ix, 1)); v9 = ap_xor_i64(v7, j); } }
  v8 = ap_ld_u64((char *)G + ((v6 & 7) * 8 + 0));
  v8 = ap_abs_vu4(v5);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9;
  OUT[10] = q0[0] ^ q1[1]; OUT[11] = q2[0] ^ (q3[1] >> 3); return 0; }
