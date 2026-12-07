#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[10]; int nloop = 33, nlim = 22;
static const long long INIT[22] = {(long long)0x2d2747ee70ceab86ULL,(long long)0xeceeaa1655803317ULL,(long long)0xcdd1b961af65322bULL,-201,52,216,-12,(long long)0xb25b94e17fb85ffULL,-270,(long long)0x199662fab40fbe00ULL,(long long)0xde768c19700e7736ULL,246,(long long)0x78da7f328133d308ULL,-287,(long long)0xf67b6cce91db4c9aULL,(long long)0x27a3e52aeab9dcc6ULL,(long long)0xe36345a125c982a5ULL,(long long)0xde61b79936e6c582ULL,(long long)0x9bc66fc6be50025ULL,(long long)0xdd54b372334624eaULL,(long long)0xb48a78d06f529eacULL,(long long)0x76e3564715739ce7ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_nor_u64(v3, v0);
  v0 = ap_or_u4(v1, v2);
  v2 = ap_xor_u4(v0, v2);
  v3 = ap_sub_u16(v1, v1);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_add_u64(v3, v3);
  v3 = ap_xor_u8(v1, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v0 = ap_addi_u16(v1, 128);
  v4 = ap_ld_i8((char *)G + ((v2 & 7) * 8 + 0));
  { long long ix = 0; for (int j = 0; j < 27; j++) { v2 = ap_sub_i64(v3, ap_ldpi_u16((char *)G, &ix, 1)); v4 = ap_xor_i64(v2, j); } }
  for (int i3 = 0; i3 < nloop; i3++) {
    v4 = (ap_word)((unsigned long long)(v1) * (unsigned long long)(v3) + 0ULL);
    v5 = ap_dot_acc_vu32(v4, v5, v0);
    v5 = ap_or_i32(v5, v1);
    v4 = ap_slice(v0, 51, 35);
    v3 = ap_or_i8(v5, v1);
    v3 = ap_cmov_ge_i64(v0, v3, v4);
    v5 = ap_dot_acc_vu4(v0, v5, v2);
    v3 = ap_ld_u64((char *)G + ((v2 & 3) * 8 + 0));
  }
  for (int i11 = 0; i11 < 12; i11++) {
    { ap_u256 w = ap_ld_u256((char *)G + (v2 & 1) * 32); w[3] = v2; ap_st_u256((char *)G + (v2 & 1) * 32, w); v2 = ap_pack_64_16(w); }
    v4 = ap_cmov_ne_u16(v5, v2, v0);
    v4 = ap_sub_i16(v4, v4);
    v3 = ap_xor_i4(v1, v4);
    v2 = ap_shl_i16(v4, (v2) & 7);
    v3 = ap_addi_u32(v2, -100);
    v0 = ap_and_i64(v1, v3);
    v4 = ap_xor_i8(v2, v5);
    ;
  }
  for (int i19 = 0; i19 < 33; i19++) {
    v3 = ap_and_u32(v3, v5);
    v2 = ap_dot_vu8(v1, v3);
    ap_st_u32((char *)G + ((v3 & 3) * 8 + 0), v2);
    v2 = ap_sub_u8(v2, v3);
    v2 = ap_dot_vi4(v5, v1);
    v4 = ap_ld_u64((char *)G + ((v1 & 7) * 8 + 0));
    ;
  }
  for (int i25 = 0; i25 < nloop; i25++) {
    q2[1] = v1; v1 = ap_xor_i64(q1[0], v1);
    v4 = ap_ld_be32((char *)G + (((v2 & 7) * 8) + 0));
    v1 = ap_vreduce_max_vu32(v4);
    v0 = v2 ^ ap_set(1, 32902);
    ;
  }
  { long long ix = 0; for (int j = 0; j < 5; j++) { v4 = ap_mul_i64(v0, ap_ldpi_i64((char *)G, &ix, 3)); v2 = ap_add_i32(v1, j); } }
  v0 = v4 ^ ap_set(5, 37602);
  v5 = ap_vreduce_mul_vi32(v0);
  v5 = ap_shl_i4(v4, (v3) & 7);
  v3 = ap_shl_i32(v5, (v3) & 7);
  v2 = ap_ld_u64((char *)G + ((v2 & 7) * 8 + 0));
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5;
  OUT[6] = q0[0] ^ q1[1]; OUT[7] = q2[0] ^ (q3[1] >> 3); return 0; }
