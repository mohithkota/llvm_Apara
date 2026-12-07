#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[14]; int nloop = 1, nlim = 2;
static const long long INIT[26] = {(long long)0x6e82a012b5c5cd1ULL,(long long)0x1333bc1cfe6c2b03ULL,(long long)0x7972a36d51b31a6cULL,160,(long long)0x51209e8f332726d0ULL,43,(long long)0xa0afe35617bcc74dULL,(long long)0x7dfb27e8d775f593ULL,(long long)0x92bde31c34d2ea16ULL,(long long)0x1832c9e233aa3918ULL,(long long)0xb1852ac840e05299ULL,12,-133,-277,(long long)0xdbeece423be4c78bULL,287,(long long)0xcc8fc5260352a9bfULL,7,(long long)0xa5998165b1dd1b80ULL,(long long)0x72880e4ab8a6acd6ULL,-20,(long long)0x281f772f6ed299e4ULL,(long long)0xb4ec0652edc81441ULL,-172,294,(long long)0x1dc903573959999cULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_xnor_i32(v3, v1);
  v3 = ap_sub_i64(v0, v2);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v2 = ap_vcast_vu32_from_vi32(v1);
  v1 = ap_dot_vi4(v1, v5);
  v0 = ap_or_i4(v3, v3);
  v0 = ap_vcast_vu8_from_vi8(v8);
  ap_st_i32((char *)G + ((v6 & 7) * 8 + 0), v6);
  if (v3 < -2) {
    v6 = ap_div_u32(v2, ((v1) & 7) | 1);
  } else {
    v4 = ap_vreduce_max_vi16(v6);
    ap_st_u128((char *)G + (v1 & 3) * 16, q2);
  }
  v0 = ap_slice(v4, 18, 3);
  for (int i9 = 0; i9 < nlim; i9++) {
    v1 = ap_vadd_vu8(v9, v7);
    v1 = ap_add_u32(v8, v9);
    { ap_u256 w = ap_ld_u256((char *)G + (v0 & 1) * 32); w[1] = v4; ap_st_u256((char *)G + (v4 & 1) * 32, w); v9 = ap_pack_64_16(w); }
    v3 = ap_ld_i16((char *)G + ((v0 & 3) * 8 + 0));
  }
  v7 = ap_cmov_lt_u4(v0, v2, v9);
  ap_st_u32((char *)G + ((v6 & 7) * 8 + 0), v7);
  if (v7 == -2) {
    v6 = ap_div_u4(v3, ((v9) & 7) | 1);
  } else {
    v0 = ap_shl_u4(v1, (v7) & 7);
  }
  v5 = ap_add_i16(v5, v8);
  v7 = ap_addi_u32(v3, 127);
  v4 = ap_pack_64_32(v8, v9);
  v9 = ap_nor_i64(v1, v7);
  v3 = ap_vcast_vu16_from_vi16(v7);
  ap_st_u16((char *)G + ((v8 & 3) * 8 + 0), v4);
  v8 = ap_dot_vu8(v8, v4);
  v4 = ap_slice(v0, 17, 4);
  v2 = ap_ld_be64((char *)G + (((v4 & 7) * 8) + 0));
  if ((v5 & 1) == 1) { v4 = ap_add_i64(v1, v2); } else { v4 = ap_xor_i64(v1, v7); }
  for (int i27 = 0; i27 < nlim; i27++) {
    v1 = ap_vmul_rep_vu16(v2, v4);
    v2 = ap_dot_acc_vu16(v7, v7, v8);
    v4 = ap_vreduce_max_vi16(v1);
    v1 = ap_nor_u16(v4, v8);
    v4 = ap_and_i32(v3, v8);
    ;
  }
  v2 = ap_vreduce_max_vu8(v8);
  v2 = ap_ld_i32((char *)G + ((v5 & 7) * 8 + 0));
  v2 = ap_ld_be32((char *)G + (((v2 & 7) * 8) + 0));
  v4 = ap_dot_vi4(v6, v9);
  v0 = ap_dot_vu32(v2, v2);
  v3 = ap_or_i16(v4, v3);
  if (v8 != 1) {
    if ((v8 & 3) == 1) { v1 = ap_add_i64(v8, v0); } else { v4 = ap_xor_i64(v0, v4); }
    v4 = (ap_word)((unsigned long long)(v4) * (unsigned long long)(v8) + 127ULL);
  } else {
    v1 = ap_ld_be64((char *)G + (((v0 & 7) * 8) + 0));
    v3 = ap_mul_i16(v1, v7);
    v9 = ap_vadd_vi8(v3, v6);
  }
  ap_st_u128((char *)G + (v7 & 3) * 16, q0);
  v5 = ap_ld_u64((char *)G + ((v8 & 7) * 8 + 0));
  if (v3 < 4) {
    v2 = ap_add_u4(v3, v2);
    v1 = ap_addi_i4(v0, 5);
    v8 = ap_ld_be64((char *)G + (((v4 & 7) * 8) + 0));
  } else {
    v0 = ap_shl_u4(v0, (v1) & 7);
    v2 = ap_dot_vu32(v3, v8);
    v5 = h0(v2, v4);
  }
  v3 = ap_or_u16(v1, v1);
  q1[1] = v4; v5 = ap_xor_i64(q0[1], v0);
  v7 = ap_shr_u16(v4, (v0) & 7);
  for (int i54 = 0; i54 < nloop; i54++) {
    v7 = ap_dot_vu4(v9, v4);
    v0 = ap_nor_i8(v6, v0);
    ;
  }
  for (int i56 = 0; i56 < 6; i56++) {
    v1 = ap_ld_i8((char *)G + ((v1 & 7) * 8 + 6));
    v1 = ap_shl_i4(v9, (v0) & 7);
    ap_st_i64((char *)G + ((v7 & 3) * 8 + 0), v5);
    v1 = ap_cmov_eq_u32(v3, v4, v9);
    v0 = ap_vreduce_mul_vu32(v7);
    v8 = ap_mul_u64(v9, v3);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9;
  OUT[10] = q0[0] ^ q1[1]; OUT[11] = q2[0] ^ (q3[1] >> 3); return 0; }
