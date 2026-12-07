#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[20]; int nloop = 25, nlim = 26;
static const long long INIT[32] = {-78,(long long)0xb53f787a80135771ULL,195,-123,(long long)0x107fdca5d6192a98ULL,(long long)0xd8db21053e25cc2cULL,-3,(long long)0xce27901e579bde6eULL,(long long)0x10c5a9008308ab1ULL,(long long)0x1d74b82f65e8607bULL,78,(long long)0x58e8b0333c51e4dbULL,(long long)0x2922e7db71c08d0bULL,-114,(long long)0x982f92bf866e2793ULL,(long long)0x7a5b0389ec4358fcULL,104,(long long)0x13f0ff6b2321bc3ULL,91,(long long)0xcde4d533eb1dedf5ULL,183,(long long)0x2c41def6d2ad68a8ULL,(long long)0xb496b446c0884a5cULL,-204,(long long)0x223b7c59f63b81faULL,274,-150,(long long)0x819f450380d6d572ULL,(long long)0xff1c9626b8f19de7ULL,-288,34,-295};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_or_u64(v0, v1);
  v3 = ap_sub_u16(v1, v0);
  v2 = ap_xor_i16(v3, v2);
  v1 = ap_mul_i4(v1, v2);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_nor_u16(v0, v0);
  v0 = ap_xnor_u4(v2, v3);
  v1 = ap_xor_i64(v0, v3);
  v0 = ap_xnor_u16(v2, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  { long long ix = 126; for (int j = 0; j < 28; j++) { v5 = ap_mul_i64(v3, ap_ldpi_i16((char *)G, &ix, -2)); v2 = ap_xor_i64(v4, j); } }
  ap_st_u16((char *)G + ((v14 & 3) * 8 + 0), v12);
  v8 = h1(v2, v14);
  v13 = ap_dot_vu4(v15, v3);
  v10 = ap_addi_u32(v12, 255);
  for (int i5 = 0; i5 < nlim; i5++) {
    v6 = ap_dot_vi32(v2, v4);
    v15 = ap_cmov_lt_i32(v5, v2, v4);
    v2 = ap_vmul_vi16(v3, v3);
    v13 = ap_vmul_vu32(v13, v13);
    v11 = ap_sub_i8(v8, v9);
    v6 = ap_addi_i32(v7, 100);
  }
  for (int i11 = 0; i11 < 33; i11++) {
    ap_st_u64((char *)G + ((v12 & 3) * 8 + 0), v6);
    v14 = ap_addi_i64(v12, 128);
    v9 = ap_addi_u32(v12, 127);
    ap_st_u32((char *)G + ((v6 & 3) * 8 + 4), v13);
    v15 = ap_addi_u64(v7, -100);
    ;
  }
  v8 = ap_cmov_le_u4(v13, v13, v15);
  v13 = ap_slice(v10, 11, 2);
  v11 = ap_addi_u16(v6, -100);
  v14 = ap_add_u8(v3, v10);
  v14 = ap_xor_i64(v2, v8);
  v9 = ap_and_u8(v10, v14);
  v12 = ap_pack_64_32(v5, v14);
  v4 = (ap_word)((unsigned long long)(v8) * (unsigned long long)(v8) + 305419896ULL);
  { long long ix = 0; for (int j = 0; j < 30; j++) { v11 = ap_sub_i64(v15, ap_ldpi_u8((char *)G, &ix, 1)); v12 = ap_xor_i64(v13, j); } }
  v4 = ap_nor_u8(v10, v10);
  { long long ix = 0; for (int j = 0; j < 6; j++) { v6 = ap_xor_i64(v0, ap_ldpi_u32((char *)G, &ix, 1)); v4 = ap_xor_i64(v2, j); } }
  for (int i27 = 0; i27 < nlim; i27++) {
    v6 = ap_or_u16(v5, v10);
    v4 = ap_slice(v13, 16, 10);
    v10 = ap_cmov_ge_i32(v5, v15, v12);
    v4 = ap_xor_u4(v13, v3);
    v0 = (ap_word)((unsigned long long)(v4) * (unsigned long long)(v6) + 5ULL);
    v15 = ap_xor_i8(v9, v13);
    v2 = ap_or_u16(v13, v13);
    if ((v3 & 1) == 1) { v2 = ap_add_i64(v14, v9); } else { v7 = ap_xor_i64(v1, v10); }
    ;
  }
  v1 = ap_nand_u32(v10, v6);
  v10 = h1(v1, v10);
  { long long ix = 0; for (int j = 0; j < 22; j++) { v13 = ap_mul_i64(v0, ap_ldpi_i8((char *)G, &ix, 3)); v8 = ap_xor_i64(v15, j); } }
  v0 = ap_and_i8(v4, v4);
  for (int i39 = 0; i39 < nlim; i39++) {
    q3[0] = v5; v1 = ap_xor_i64(q3[1], v3);
    v11 = ap_slice(v11, 41, 25);
    v3 = ap_dot_vu4(v11, v8);
    v9 = ap_shl_i4(v8, (v11) & 7);
    v2 = ap_shl_i64(v4, (v11) & 7);
    ap_st_u128((char *)G + (v10 & 3) * 16, q2);
    ;
  }
  for (int i45 = 0; i45 < 33; i45++) {
    v4 = ap_vreduce_add_vu8(v14);
    H[(v10 & 31)] = (unsigned char)(v2);
    v10 = ap_vreduce_mul_vi32(v9);
    v0 = ap_vreduce_add_vi16(v7);
    v5 = (ap_word)((unsigned long long)(v14) * (unsigned long long)(v2) + 1ULL);
    { ap_u256 w = ap_ld_u256((char *)G + (v4 & 1) * 32); w[2] = v2; ap_st_u256((char *)G + (v7 & 1) * 32, w); v4 = ap_pack_64_16(w); }
    v12 = ap_vreduce_add_vi32(v7);
    v11 = ap_vsub_rep_vu32(v6, v12);
    v10 = ap_cmov_ge_u32(v10, v1, v1);
  }
  q3 = ap_ld_u128((char *)G + (v10 & 3) * 16);
  for (int i55 = 0; i55 < nloop; i55++) {
    v14 = v15 ^ ap_set(6, 53433);
    v2 = ap_ld_be64((char *)G + (((v15 & 7) * 8) + 0));
    v4 = ap_or_u16(v11, v15);
    { ap_u256 w = ap_ld_u256((char *)G + (v13 & 1) * 32); w[1] = v12; ap_st_u256((char *)G + (v9 & 1) * 32, w); v2 = ap_pack_64_16(w); }
    v5 = ap_ld_i8((char *)G + ((v10 & 15) * 8 + 0));
    v2 = ap_shr_u64(v3, (v4) & 7);
    ap_st_u8((char *)G + ((v6 & 7) * 8 + 6), v1);
  }
  v8 = ap_xor_i32(v14, v7);
  v15 = ap_or_i32(v8, v15);
  for (int i64 = 0; i64 < nloop; i64++) {
    { ap_u256 w = ap_ld_u256((char *)G + (v12 & 1) * 32); w[3] = v10; ap_st_u256((char *)G + (v5 & 1) * 32, w); v5 = ap_pack_64_16(w); }
    v4 = ap_sub_u4(v4, v1);
    v0 = v2 ^ ap_set(2, 29573);
    q3 = ap_ld_u128((char *)G + (v1 & 3) * 16);
    v6 = ap_vreduce_min_vu8(v10);
    ap_st_u16((char *)G + ((v4 & 3) * 8 + 6), v2);
    v8 = ap_pack_64_32(v1, v11);
    v2 = ap_or_u4(v2, v12);
    v13 = ap_sub_i32(v10, v10);
    v9 = ap_add_u64(v11, v3);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15;
  OUT[16] = q0[0] ^ q1[1]; OUT[17] = q2[0] ^ (q3[1] >> 3); return 0; }
