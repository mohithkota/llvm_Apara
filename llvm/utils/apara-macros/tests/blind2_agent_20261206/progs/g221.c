#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[14]; int nloop = 14, nlim = 31;
static const long long INIT[26] = {(long long)0xc4283a1bd25a823fULL,(long long)0xe3ecaf7bc3590e78ULL,(long long)0xa302d48b73914548ULL,-234,(long long)0xa0b3f28a45b19903ULL,(long long)0x2dfcf807a0258499ULL,(long long)0xcf6c46d4ac805594ULL,(long long)0x167c37e0e3fac506ULL,-193,(long long)0xaf42ce6c108654aULL,239,-189,128,-30,(long long)0xc07217281776a9f7ULL,(long long)0x266a8e1a45069d81ULL,-84,(long long)0xe410628a7efc1e15ULL,-236,(long long)0xfd21074a2ed04148ULL,(long long)0xd1bf8d63c4a6d0cfULL,-227,-273,89,-246,(long long)0x2f7e08e5dd092872ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_nor_i8(v1, v1);
  v0 = ap_nand_i32(v0, v2);
  v3 = ap_or_u8(v0, v1);
  v3 = ap_and_i16(v2, v3);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  { long long ix = 0; for (int j = 0; j < 24; j++) { v7 = ap_add_i64(v6, ap_ldpi_i16((char *)G, &ix, 2)); v1 = ap_xor_i64(v5, j); } }
  for (int i1 = 0; i1 < nloop; i1++) {
    v9 = ap_nand_i32(v0, v5);
    v5 = ap_addi_u64(v6, 128);
    v2 = ap_mul_u64(v7, v9);
    v9 = ap_nor_u64(v2, v7);
    v5 = ap_xor_i64(v3, v0);
    { ap_u256 w = ap_ld_u256((char *)G + (v3 & 1) * 32); w[1] = v4; ap_st_u256((char *)G + (v4 & 1) * 32, w); v7 = ap_pack_64_16(w); }
    v1 = ap_div_u32(v4, ((v6) & 7) | 1);
    v6 = ap_cmov_lt_u8(v8, v4, v5);
    q0[0] = v5; v1 = ap_xor_i64(q3[1], v2);
    ;
  }
  v7 = ap_abs_vu4(v9);
  ap_st_u32((char *)G + ((v2 & 7) * 8 + 4), v8);
  { long long ix = 127; for (int j = 0; j < 14; j++) { v7 = ap_add_i64(v7, ap_ldpi_u8((char *)G, &ix, -3)); v9 = ap_add_i32(v3, j); } }
  v3 = ap_cmov_ne_i16(v9, v9, v8);
  { long long ix = 127; for (int j = 0; j < 28; j++) { v5 = ap_sub_i64(v8, ap_ldpi_u8((char *)G, &ix, -3)); v7 = ap_add_i32(v1, j); } }
  v4 = ap_slice(v8, 38, 34);
  { long long ix = 127; for (int j = 0; j < 8; j++) { v1 = ap_add_i64(v6, ap_ldpi_u8((char *)G, &ix, -1)); v9 = ap_xor_i64(v7, j); } }
  for (int i17 = 0; i17 < nloop; i17++) {
    v4 = ap_vreduce_min_vi8(v9);
    v3 = ap_shl_i4(v4, (v3) & 7);
    v7 = ap_or_i32(v8, v1);
    v5 = ap_slice(v3, 55, 43);
  }
  v2 = ap_ld_u16((char *)G + ((v5 & 7) * 8 + 2));
  for (int i22 = 0; i22 < 33; i22++) {
    v1 = ap_vreduce_add_vi4(v9);
    v1 = ap_div_u16(v4, ((v2) & 7) | 1);
    v6 = ap_mul_u4(v6, v7);
    v7 = ap_nor_u32(v1, v9);
    ap_st_u64((char *)G + ((v0 & 3) * 8 + 0), v5);
    v1 = ap_div_u16(v3, ((v0) & 7) | 1);
  }
  v2 = ap_dot_vi32(v9, v2);
  v0 = ap_div_i64(v4, ((v5) & 7) | 1);
  v6 = ap_dot_vi4(v4, v1);
  { long long ix = 124; for (int j = 0; j < 8; j++) { v7 = ap_xor_i64(v9, ap_ldpi_i32((char *)G, &ix, -2)); v7 = ap_xor_i64(v0, j); } }
  { long long ix = 0; for (int j = 0; j < 18; j++) { v1 = ap_xor_i64(v3, ap_ldpi_i16((char *)G, &ix, 2)); v8 = ap_xor_i64(v4, j); } }
  { ap_u256 w = ap_ld_u256((char *)G + (v1 & 1) * 32); w[0] = v0; ap_st_u256((char *)G + (v8 & 1) * 32, w); v3 = ap_pack_64_16(w); }
  v4 = ap_dot_acc_vi32(v2, v2, v3);
  v1 = ap_cmov_lt_i64(v9, v4, v8);
  for (int i36 = 0; i36 < nloop; i36++) {
    v2 = v2 ^ ap_set(4, 63439);
    v0 = ap_add_u8(v3, v4);
    v8 = ap_ld_u8((char *)G + ((v2 & 7) * 8 + 0));
    v7 = ap_dot_vu32(v6, v1);
    if ((v1 & 3) != 0) { v5 = ap_add_i64(v8, v8); } else { v0 = ap_xor_i64(v9, v6); }
    v2 = ap_div_u16(v4, ((v9) & 7) | 1);
    ap_st_u128((char *)G + (v7 & 3) * 16, q2);
    v8 = ap_nor_u64(v9, v9);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9;
  OUT[10] = q0[0] ^ q1[1]; OUT[11] = q2[0] ^ (q3[1] >> 3); return 0; }
