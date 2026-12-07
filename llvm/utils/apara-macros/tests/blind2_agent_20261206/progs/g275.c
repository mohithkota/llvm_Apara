#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[10]; int nloop = 32, nlim = 35;
static const long long INIT[22] = {(long long)0xdee31ce72ddb9452ULL,(long long)0xfbd86520a06d3601ULL,62,(long long)0x92a571dc709730a7ULL,(long long)0x6e8f3e68de4c3bb2ULL,-65,(long long)0xb196d3e3a57ec689ULL,(long long)0x5a6b24f58608d6bbULL,(long long)0xce0aea7038e3ce09ULL,59,(long long)0xa92f8f072a8b0720ULL,192,163,(long long)0x7f884b62dbe9b8fdULL,(long long)0x6f08656a32c8c1a2ULL,129,(long long)0x62848db4cd072d54ULL,(long long)0xcea0183999885c6dULL,(long long)0x2ff99cfc52707169ULL,-70,(long long)0x440740e2187d488dULL,(long long)0x685f60ac93150bb0ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_or_i64(v1, v0);
  v0 = ap_nand_i32(v0, v3);
  v0 = ap_or_u8(v2, v2);
  v3 = ap_mul_u64(v1, v1);
  v3 = ap_nor_u64(v2, v1);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_xnor_i4(v1, v1);
  v3 = ap_and_u32(v2, v2);
  v1 = ap_xor_i4(v2, v3);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  q1[0] = v0; v0 = ap_xor_i64(q0[0], v1);
  for (int i1 = 0; i1 < 33; i1++) {
    v4 = ap_vsub_rep_vi8(v0, v3);
    v1 = ap_vcast_vu16_from_vi16(v0);
    v2 = ap_ld_i32((char *)G + ((v5 & 7) * 8 + 4));
    v2 = ap_shl_i8(v3, (v5) & 7);
    v0 = ap_ld_u16((char *)G + ((v4 & 3) * 8 + 4));
    v3 = ap_ld_i16((char *)G + ((v2 & 3) * 8 + 0));
    v4 = ap_vadd_rep_vi16(v5, v4);
    v2 = ap_ld_u16((char *)G + ((v2 & 15) * 8 + 4));
  }
  for (int i9 = 0; i9 < 16; i9++) {
    v0 = ap_vreduce_max_vu8(v5);
    v4 = ap_slice(v1, 56, 25);
    v4 = ap_shr_i64(v5, (v1) & 7);
    v0 = ap_dot_vi32(v2, v1);
    v0 = ap_xor_i64(v3, v1);
    v3 = ap_or_u4(v3, v4);
    v1 = ap_dot_acc_vu16(v1, v4, v0);
    ;
  }
  v5 = ap_ld_i64((char *)G + ((v1 & 3) * 8 + 0));
  v4 = ap_xnor_u32(v5, v3);
  v2 = ap_slice(v4, 30, 16);
  v1 = ap_nor_i32(v5, v3);
  for (int i20 = 0; i20 < 16; i20++) {
    v3 = v3 ^ ap_set(2, 20704);
    v2 = ap_vsub_vi32(v2, v4);
    v4 = ap_cmov_gt_i16(v3, v1, v0);
    v0 = (ap_word)((unsigned long long)(v2) * (unsigned long long)(v2) + 127ULL);
  }
  v0 = ap_slice(v5, 52, 16);
  v0 = ap_dot_acc_vi8(v2, v3, v3);
  for (int i26 = 0; i26 < nlim; i26++) {
    v2 = ap_vadd_rep_vi8(v3, v2);
    v1 = ap_abs_vi16(v1);
    v2 = ap_and_i16(v1, v4);
    v2 = ap_sub_i8(v2, v3);
    ap_st_i64((char *)G + ((v5 & 3) * 8 + 0), v1);
    v3 = ap_and_u4(v1, v5);
    v3 = ap_cmov_gt_i8(v2, v1, v5);
    v5 = ap_xnor_u4(v3, v2);
    v1 = ap_ld_i8((char *)G + ((v5 & 3) * 8 + 6));
    v4 = ap_slice(v0, 27, 1);
    ;
  }
  { long long ix = 0; for (int j = 0; j < 19; j++) { v0 = ap_xor_i64(v3, ap_ldpi_i16((char *)G, &ix, 3)); v3 = ap_add_i32(v4, j); } }
  v3 = ap_add_u16(v1, v5);
  v1 = ap_shr_u8(v1, (v2) & 7);
  v1 = ap_vcast_vi16_from_vu16(v4);
  for (int i40 = 0; i40 < nloop; i40++) {
    v5 = ap_shr_i4(v2, (v0) & 7);
    v4 = ap_vmul_vi8(v0, v0);
    v1 = ap_vreduce_max_vu16(v4);
    v5 = ap_div_u16(v1, ((v3) & 7) | 1);
    v4 = ap_abs_vu4(v5);
    v5 = ap_mul_i64(v4, v5);
    v5 = ap_vreduce_max_vi4(v1);
    if ((v4 & 3) != 0) { v3 = ap_add_i64(v5, v1); } else { v5 = ap_xor_i64(v4, v0); }
    v0 = ap_and_i4(v5, v1);
    v2 = ap_sub_u64(v5, v1);
    ;
  }
  for (int i50 = 0; i50 < nloop; i50++) {
    v5 = ap_dot_acc_vi8(v2, v1, v4);
    if ((v4 & 7) == 0) { v0 = ap_add_i64(v0, v2); } else { v4 = ap_xor_i64(v4, v5); }
    v0 = ap_ld_i8((char *)G + ((v3 & 3) * 8 + 0));
    v5 = ap_xnor_i64(v5, v0);
    q3 = ap_ld_u128((char *)G + (v4 & 3) * 16);
    v4 = ap_div_i32(v5, ((v3) & 7) | 1);
    ;
  }
  v1 = ap_pack_64_32(v5, v3);
  v2 = ap_abs_vi16(v5);
  v5 = ap_div_u32(v0, ((v1) & 7) | 1);
  v5 = ap_xor_u16(v2, v3);
  v3 = ap_dot_vu4(v3, v5);
  { long long ix = 127; for (int j = 0; j < 14; j++) { v0 = ap_xor_i64(v0, ap_ldpi_u8((char *)G, &ix, -3)); v3 = ap_add_i32(v0, j); } }
  v4 = ap_shr_u8(v0, (v2) & 7);
  v2 = ap_cmov_le_u4(v2, v5, v5);
  v4 = ap_shl_i32(v3, (v4) & 7);
  v0 = ap_cmov_le_u32(v4, v3, v0);
  v0 = ap_vcast_vi16_from_vu16(v5);
  v1 = ap_cmov_eq_u16(v1, v2, v5);
  v4 = ap_sub_i8(v2, v4);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5;
  OUT[6] = q0[0] ^ q1[1]; OUT[7] = q2[0] ^ (q3[1] >> 3); return 0; }
