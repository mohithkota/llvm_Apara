#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[10]; int nloop = 30, nlim = 6;
static const long long INIT[22] = {-57,(long long)0x8b2e8d000a353dd0ULL,(long long)0x7fc4b23aca05aa3ULL,-115,(long long)0x80477aec1ead3a77ULL,143,(long long)0x710d5bb2adee2945ULL,276,(long long)0x21cbaf496911b985ULL,286,(long long)0x3f96da8c538a048bULL,(long long)0x376c4be796d40c3aULL,(long long)0xd3af5b050d001e0ULL,(long long)0x6aea6ca93b39c570ULL,-38,(long long)0x2b0da85e6fae251cULL,71,(long long)0x9822bc87b09da0d0ULL,281,220,54,(long long)0xc67a55d48976d7c8ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_and_u16(v3, v2);
  v2 = ap_xor_i16(v2, v0);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_add_u4(v0, v0);
  v0 = ap_or_u32(v0, v3);
  v1 = ap_nor_u4(v0, v1);
  v3 = ap_and_i8(v1, v1);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < 16; i0++) {
    v2 = ap_addi_i16(v5, 1);
    v5 = ap_ld_i64((char *)G + ((v1 & 15) * 8 + 0));
    v5 = ap_or_u8(v0, v2);
    v5 = ap_vmul_vi16(v0, v4);
    v1 = h1(v1, v0);
  }
  v5 = ap_cmov_gt_i64(v1, v4, v5);
  v3 = ap_or_i4(v0, v3);
  for (int i7 = 0; i7 < 16; i7++) {
    v1 = ap_div_u8(v1, ((v0) & 7) | 1);
    v3 = ap_and_u32(v4, v5);
    v3 = v4 ^ ap_set(2, 9666);
    v0 = ap_cmov_gt_u16(v5, v2, v3);
    v2 = ap_ld_u16((char *)G + ((v3 & 3) * 8 + 0));
  }
  v5 = ap_ld_u16((char *)G + ((v2 & 3) * 8 + 2));
  for (int i13 = 0; i13 < 8; i13++) {
    v5 = ap_cmov_gt_i16(v0, v5, v3);
    v5 = ap_cmov_eq_i64(v4, v4, v3);
    v2 = ap_vadd_vi16(v0, v2);
    q0[0] = v2; v1 = ap_xor_i64(q2[1], v0);
    v4 = v2 ^ ap_set(6, 58414);
    v1 = ap_xor_i8(v0, v1);
    v3 = ap_shr_u64(v4, (v1) & 7);
    v4 = ap_shl_i32(v0, (v5) & 7);
    v3 = ap_mul_i64(v2, v1);
    ;
  }
  { ap_u256 w = ap_ld_u256((char *)G + (v3 & 1) * 32); w[1] = v3; ap_st_u256((char *)G + (v3 & 1) * 32, w); v1 = ap_pack_64_16(w); }
  v5 = ap_vreduce_add_vu8(v3);
  v0 = ap_addi_u8(v2, -305419896);
  v1 = ap_vreduce_add_vu4(v3);
  v5 = ap_xor_i32(v1, v3);
  v2 = ap_cmov_ne_i8(v2, v1, v1);
  v5 = ap_cmov_gt_u32(v1, v4, v3);
  for (int i29 = 0; i29 < 33; i29++) {
    v4 = ap_pack_64_32(v1, v2);
    v0 = ap_pack_64_32(v3, v5);
    ap_st_i16((char *)G + ((v3 & 15) * 8 + 0), v4);
    v1 = ap_vadd_rep_vu32(v3, v5);
    v5 = v4 ^ ap_set(1, 34548);
    v0 = ap_div_i32(v4, ((v0) & 7) | 1);
    v4 = ap_vsub_rep_vi32(v3, v0);
    v2 = ap_slice(v1, 48, 45);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5;
  OUT[6] = q0[0] ^ q1[1]; OUT[7] = q2[0] ^ (q3[1] >> 3); return 0; }
