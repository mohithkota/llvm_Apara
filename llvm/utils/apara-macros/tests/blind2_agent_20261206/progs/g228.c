#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[14]; int nloop = 23, nlim = 14;
static const long long INIT[26] = {(long long)0x9a78e47eee5fa6f3ULL,166,-150,-221,-167,118,71,(long long)0x6710ae8bba43566cULL,(long long)0x91d6afa9f5b1231dULL,-210,(long long)0xa25558ab8661928dULL,(long long)0x13878399d0713945ULL,49,121,108,(long long)0x55cd734544f8a02aULL,(long long)0x490989b8168e79ccULL,(long long)0xd43514d08711baf3ULL,5,81,(long long)0x7adf2b29161b6666ULL,(long long)0x6419884e9a247766ULL,-45,(long long)0x4fb775d1fd800334ULL,(long long)0x22fa09611a355732ULL,(long long)0x418c1d68b22f6021ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_mul_i64(v0, v3);
  v2 = ap_xor_i64(v2, v0);
  v1 = ap_and_u32(v2, v1);
  v1 = ap_and_u16(v3, v1);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_add_u16(v3, v3);
  v1 = ap_xor_u16(v0, v2);
  v2 = ap_sub_i32(v0, v1);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v9 = ap_div_i64(v6, ((v5) & 7) | 1);
  for (int i1 = 0; i1 < nloop; i1++) {
    v7 = ap_vsub_vi8(v7, v9);
    v6 = ap_vcast_vi16_from_vu16(v7);
    q1 = ap_ld_u128((char *)G + (v7 & 3) * 16);
    v7 = ap_slice(v9, 5, 5);
    v5 = ap_slice(v0, 61, 19);
    v1 = ap_and_u8(v7, v2);
  }
  v6 = ap_ld_u16((char *)G + ((v0 & 7) * 8 + 0));
  v3 = ap_xor_i32(v3, v1);
  v0 = ap_vcast_vi16_from_vu16(v3);
  for (int i10 = 0; i10 < nlim; i10++) {
    { ap_u256 w = ap_ld_u256((char *)G + (v6 & 1) * 32); w[2] = v9; ap_st_u256((char *)G + (v1 & 1) * 32, w); v9 = ap_pack_64_16(w); }
    v0 = ap_ld_u32((char *)G + ((v6 & 15) * 8 + 4));
    v6 = ap_dot_vi16(v5, v4);
    v6 = ap_pack_64_32(v3, v1);
    H[(v5 & 31)] = (unsigned char)(v1);
    v0 = ap_vreduce_min_vu16(v2);
    v3 = ap_vsub_vu16(v3, v3);
    v5 = ap_vsub_rep_vu32(v1, v5);
  }
  v9 = ap_ld_u64((char *)G + ((v9 & 15) * 8 + 0));
  for (int i19 = 0; i19 < nlim; i19++) {
    v7 = h1(v8, v6);
    v9 = ap_vadd_rep_vi8(v5, v6);
    v7 = ap_mul_i16(v3, v4);
    q2[0] = v9; v4 = ap_xor_i64(q3[1], v9);
    v3 = ap_slice(v1, 46, 4);
    q1 = ap_ld_u128((char *)G + (v6 & 3) * 16);
    v9 = ap_addi_u4(v9, -1);
    v3 = ap_nor_i64(v7, v7);
    ;
  }
  v4 = ap_vreduce_max_vi16(v7);
  v6 = ap_vreduce_max_vi16(v9);
  v7 = ap_dot_vi16(v4, v5);
  v5 = (ap_word)((unsigned long long)(v9) * (unsigned long long)(v5) + 1ULL);
  { long long ix = 0; for (int j = 0; j < 18; j++) { v7 = ap_mul_i64(v9, ap_ldpi_i8((char *)G, &ix, 3)); v1 = ap_xor_i64(v7, j); } }
  v1 = ap_div_i8(v5, ((v1) & 7) | 1);
  q0[1] = v5; v5 = ap_xor_i64(q0[0], v2);
  v0 = ap_vcast_vu16_from_vi16(v6);
  v3 = ap_ld_be64((char *)G + (((v4 & 7) * 8) + 0));
  H[(v9 & 31)] = (unsigned char)(v2);
  ap_st_i64((char *)G + ((v1 & 15) * 8 + 0), v7);
  q2[0] = v4; v3 = ap_xor_i64(q2[0], v4);
  for (int i39 = 0; i39 < 33; i39++) {
    v3 = ap_ld_i32((char *)G + ((v2 & 3) * 8 + 4));
    v7 = ap_vreduce_min_vu32(v0);
    v4 = ap_ld_i64((char *)G + ((v3 & 7) * 8 + 0));
    v7 = ap_vreduce_min_vi8(v2);
    ap_st_u8((char *)G + ((v2 & 3) * 8 + 5), v5);
    v0 = ap_xor_i32(v8, v5);
    v1 = ap_sub_u16(v3, v1);
    v6 = ap_abs_vu4(v2);
    v7 = ap_slice(v6, 18, 10);
    ;
  }
  v2 = ap_cmov_ne_i16(v5, v4, v8);
  for (int i49 = 0; i49 < nlim; i49++) {
    v7 = v1 ^ ap_set(2, 61342);
    v4 = ap_shr_u4(v3, (v0) & 7);
    v5 = ap_vadd_vu8(v2, v9);
    ap_st_i64((char *)G + ((v7 & 15) * 8 + 0), v8);
    v1 = ap_slice(v7, 18, 10);
    v6 = ap_shl_u8(v5, (v1) & 7);
    v8 = ap_sub_i8(v1, v4);
    v0 = ap_abs_vi8(v4);
    v3 = ap_mul_i16(v6, v1);
    ;
  }
  q0[0] = v2; v5 = ap_xor_i64(q2[1], v1);
  for (int i59 = 0; i59 < nlim; i59++) {
    v3 = ap_vreduce_min_vu4(v8);
    v2 = ap_vcast_vi16_from_vu16(v9);
    v6 = ap_addi_i16(v0, 5);
    v9 = ap_vcast_vi8_from_vu8(v2);
    v5 = ap_vcast_vi32_from_vu32(v2);
    v7 = ap_div_i8(v2, ((v5) & 7) | 1);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9;
  OUT[10] = q0[0] ^ q1[1]; OUT[11] = q2[0] ^ (q3[1] >> 3); return 0; }
