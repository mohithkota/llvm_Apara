#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[14]; int nloop = 2, nlim = 3;
static const long long INIT[26] = {-242,(long long)0xc3b072e1f37fe7b9ULL,(long long)0xaef2f88abaec8076ULL,-125,-52,118,-94,-271,-73,(long long)0x98f2ffd2376c1fdfULL,(long long)0xf4e89322c3e8d9dfULL,(long long)0xd3e374b53e5f8d20ULL,(long long)0xf7f003ee07c72592ULL,256,(long long)0xb384ba6826e86eaULL,175,274,(long long)0xd9e44c7a51b62296ULL,142,-95,(long long)0x40239db3f37382ccULL,(long long)0x626207159fcd964aULL,230,(long long)0x132c0c5d1973fe3aULL,(long long)0xb6cebf938c74a05bULL,-252};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_and_u4(v0, v2);
  v2 = ap_add_u8(v3, v0);
  v2 = ap_sub_i32(v0, v1);
  v0 = ap_nor_u4(v3, v3);
  v0 = ap_mul_u64(v0, v0);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_add_i4(v3, v0);
  v0 = ap_mul_i8(v2, v1);
  v3 = ap_add_i4(v3, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v1 = ap_dot_vu16(v3, v7);
  v8 = ap_addi_u64(v6, 127);
  v1 = ap_shl_u32(v2, (v0) & 7);
  for (int i3 = 0; i3 < nloop; i3++) {
    v6 = ap_or_u4(v7, v3);
    v8 = ap_slice(v1, 30, 0);
    v1 = ap_and_i32(v2, v8);
    v9 = ap_vcast_vi8_from_vu8(v8);
    ;
  }
  v7 = ap_dot_vi4(v8, v1);
  v2 = ap_vcast_vi16_from_vu16(v3);
  for (int i9 = 0; i9 < nlim; i9++) {
    v7 = ap_vsub_rep_vu32(v9, v7);
    v4 = ap_shr_i64(v9, (v7) & 7);
    if ((v4 & 15) == 0) { v9 = ap_add_i64(v4, v2); } else { v9 = ap_xor_i64(v4, v3); }
    v9 = h1(v8, v6);
  }
  for (int i13 = 0; i13 < nlim; i13++) {
    v8 = ap_vreduce_add_vi8(v1);
    v1 = ap_ld_i8((char *)G + ((v2 & 7) * 8 + 0));
    v5 = (ap_word)((unsigned long long)(v1) * (unsigned long long)(v7) + 127ULL);
    ;
  }
  ap_st_u32((char *)G + ((v4 & 15) * 8 + 4), v1);
  v3 = ap_vreduce_min_vi8(v4);
  v9 = ap_xnor_i32(v5, v2);
  { ap_u256 w = ap_ld_u256((char *)G + (v9 & 1) * 32); w[3] = v1; ap_st_u256((char *)G + (v7 & 1) * 32, w); v7 = ap_pack_64_16(w); }
  v7 = ap_vcast_vu16_from_vi16(v7);
  v3 = ap_sub_u64(v9, v3);
  v7 = ap_and_u64(v1, v2);
  v8 = ap_cmov_ge_u16(v3, v4, v3);
  q1[1] = v4; v7 = ap_xor_i64(q0[1], v8);
  v9 = ap_or_i16(v5, v7);
  v5 = ap_cmov_ne_i4(v6, v0, v0);
  v5 = ap_vcast_vi16_from_vu16(v3);
  v1 = ap_dot_vu8(v2, v0);
  v7 = ap_vcast_vi32_from_vu32(v7);
  v6 = ap_xnor_i8(v6, v4);
  for (int i31 = 0; i31 < nlim; i31++) {
    v6 = ap_div_u64(v9, ((v3) & 7) | 1);
    v3 = ap_or_i16(v2, v2);
    v5 = ap_vadd_vu16(v8, v7);
    v5 = ap_slice(v5, 20, 11);
    v4 = ap_slice(v6, 62, 17);
    v4 = ap_shr_i64(v8, (v4) & 7);
  }
  v9 = ap_vreduce_min_vu8(v0);
  v2 = ap_vmul_vu16(v3, v9);
  v1 = v1 ^ ap_set(5, 20264);
  v7 = ap_ld_be64((char *)G + (((v0 & 7) * 8) + 0));
  v3 = ap_vcast_vi16_from_vu16(v8);
  v8 = (ap_word)((unsigned long long)(v0) * (unsigned long long)(v6) + 5ULL);
  v6 = ap_ld_i8((char *)G + ((v5 & 3) * 8 + 5));
  v1 = ap_div_i8(v5, ((v5) & 7) | 1);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9;
  OUT[10] = q0[0] ^ q1[1]; OUT[11] = q2[0] ^ (q3[1] >> 3); return 0; }
