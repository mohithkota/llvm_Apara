#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[10]; int nloop = 5, nlim = 1;
static const long long INIT[22] = {(long long)0x4a800646417a8105ULL,160,(long long)0xdf7142dcaf29e6f8ULL,(long long)0xe8af30f7c70b53bfULL,(long long)0xdeeda8b23927f7d6ULL,66,69,228,(long long)0xaa59c1698d242349ULL,-132,(long long)0x1f7ea79c11e760a5ULL,(long long)0x154d1eb0071d1481ULL,(long long)0xfa5e2d63daa4ed3cULL,(long long)0xfd8cfe3395522f9aULL,-204,-186,(long long)0xa23c1698a32dc482ULL,(long long)0x183c74e2dd66a358ULL,198,(long long)0x45552a83319f69e3ULL,(long long)0x7c17d84637db2982ULL,212};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_sub_i8(v0, v2);
  v3 = ap_add_i16(v3, v0);
  v3 = ap_nand_i16(v3, v3);
  v3 = ap_nand_u8(v3, v0);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_and_u16(v3, v0);
  v3 = ap_or_u64(v3, v0);
  v2 = ap_add_u4(v2, v3);
  v2 = ap_or_u32(v1, v0);
  v2 = ap_sub_u8(v0, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v2 = ap_cmov_le_i64(v2, v0, v0);
  if ((v0 & 3) != 1) { v1 = ap_add_i64(v1, v1); } else { v4 = ap_xor_i64(v5, v2); }
  v2 = (ap_word)((unsigned long long)(v0) * (unsigned long long)(v4) + 32767ULL);
  if ((v1 & 3) != 1) { v3 = ap_add_i64(v1, v3); } else { v4 = ap_xor_i64(v4, v2); }
  q0[0] = v5; v3 = ap_xor_i64(q3[1], v0);
  v5 = ap_and_i4(v1, v1);
  v2 = ap_vreduce_add_vu16(v5);
  v1 = ap_vadd_rep_vi16(v0, v1);
  v5 = ap_add_i32(v5, v2);
  v0 = ap_cmov_ne_u32(v4, v3, v3);
  v5 = ap_vreduce_min_vi8(v5);
  v0 = ap_dot_acc_vi8(v3, v0, v0);
  q0 = ap_ld_u128((char *)G + (v0 & 3) * 16);
  v3 = ap_div_i16(v4, ((v1) & 7) | 1);
  for (int i14 = 0; i14 < nlim; i14++) {
    v2 = ap_vcast_vi8_from_vu8(v0);
    { ap_u256 w = ap_ld_u256((char *)G + (v1 & 1) * 32); w[2] = v5; ap_st_u256((char *)G + (v4 & 1) * 32, w); v5 = ap_pack_64_16(w); }
    v0 = ap_dot_acc_vi32(v2, v0, v0);
    v2 = ap_vmul_vu8(v5, v2);
    v4 = ap_mul_i64(v5, v2);
  }
  v0 = ap_ld_u64((char *)G + ((v0 & 15) * 8 + 0));
  v3 = ap_shr_u64(v2, (v5) & 7);
  v1 = h0(v3, v5);
  v1 = ap_vadd_vu16(v1, v1);
  ap_st_i64((char *)G + ((v0 & 7) * 8 + 0), v0);
  v5 = ap_ld_u8((char *)G + ((v3 & 3) * 8 + 1));
  for (int i25 = 0; i25 < nloop; i25++) {
    v2 = ap_vreduce_mul_vi32(v3);
    v3 = ap_xor_u4(v4, v2);
    v2 = ap_nand_i16(v3, v2);
    v0 = ap_dot_vi16(v5, v2);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5;
  OUT[6] = q0[0] ^ q1[1]; OUT[7] = q2[0] ^ (q3[1] >> 3); return 0; }
