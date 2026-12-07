#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[28]; int nloop = 31, nlim = 21;
static const long long INIT[40] = {81,(long long)0xab2e09d3e9d1f8c6ULL,(long long)0x13f311b419edc082ULL,122,(long long)0xa34c33b46ba97366ULL,-186,62,-209,(long long)0x9cea30fc248e2d3fULL,182,(long long)0x7a0ba635d65fb649ULL,(long long)0xcc58e98b0abb5f39ULL,(long long)0x64dee273259ad19bULL,(long long)0xec77b954fa360321ULL,-165,173,(long long)0x3102954d8b1b32b5ULL,-30,-198,295,(long long)0x462781dad00bea28ULL,-158,(long long)0xa853ad5e9b4aeaffULL,-223,(long long)0xd534e239dafcdbe6ULL,-41,(long long)0x79cf142d706b8891ULL,(long long)0x244bb8059cdfc48bULL,(long long)0xbd84e4fc10890995ULL,290,(long long)0x5a640f4ee185b5f7ULL,-1,(long long)0xe7e6789386f5903eULL,(long long)0x8925acc46e7ff745ULL,(long long)0xef11ab596b4581f9ULL,166,(long long)0xa737c7ec13a12aacULL,(long long)0xd2876b662d8a26b4ULL,265,(long long)0x9213ab6496240caaULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_mul_i4(v2, v2);
  v1 = ap_nor_u8(v3, v3);
  v3 = ap_mul_u4(v2, v2);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_xor_u16(v0, v1);
  v0 = ap_add_i16(v1, v1);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v0 = ap_dot_vi32(v9, v23);
  v9 = ap_addi_i8(v17, 32767);
  v10 = ap_sub_u32(v1, v6);
  for (int i3 = 0; i3 < 16; i3++) {
    v4 = ap_mul_i4(v22, v19);
    v3 = ap_ld_u32((char *)G + ((v16 & 3) * 8 + 0));
    ap_st_u128((char *)G + (v10 & 3) * 16, q0);
    v19 = ap_dot_acc_vu16(v23, v19, v14);
    v13 = ap_shr_i4(v5, (v4) & 7);
    v17 = ap_dot_acc_vi16(v14, v5, v18);
    v22 = ap_cmov_ne_u16(v18, v13, v15);
    v20 = ap_shl_i4(v7, (v4) & 7);
    v17 = ap_or_u64(v1, v0);
    ;
  }
  q3[1] = v21; v2 = ap_xor_i64(q3[1], v18);
  v16 = ap_vreduce_add_vi16(v7);
  v12 = ap_vmul_rep_vu16(v3, v21);
  q0[0] = v4; v6 = ap_xor_i64(q0[1], v21);
  { long long ix = 0; for (int j = 0; j < 10; j++) { v6 = ap_xor_i64(v19, ap_ldpi_u32((char *)G, &ix, 3)); v12 = ap_add_i32(v3, j); } }
  { ap_u256 w = ap_ld_u256((char *)G + (v8 & 1) * 32); w[1] = v13; ap_st_u256((char *)G + (v17 & 1) * 32, w); v12 = ap_pack_64_16(w); }
  { long long ix = 124; for (int j = 0; j < 15; j++) { v15 = ap_mul_i64(v11, ap_ldpi_u32((char *)G, &ix, -2)); v10 = ap_xor_i64(v2, j); } }
  v8 = ap_dot_acc_vu4(v12, v11, v2);
  { long long ix = 0; for (int j = 0; j < 12; j++) { v9 = ap_mul_i64(v19, ap_ldpi_u8((char *)G, &ix, 1)); v17 = ap_xor_i64(v21, j); } }
  for (int i21 = 0; i21 < 8; i21++) {
    v23 = ap_ld_be32((char *)G + (((v0 & 7) * 8) + 0));
    v7 = ap_nor_i8(v8, v10);
    v4 = ap_ld_u16((char *)G + ((v1 & 15) * 8 + 2));
    { ap_u256 w = ap_ld_u256((char *)G + (v6 & 1) * 32); w[3] = v13; ap_st_u256((char *)G + (v18 & 1) * 32, w); v0 = ap_pack_64_16(w); }
    H[(v15 & 31)] = (unsigned char)(v22);
    ap_st_u128((char *)G + (v0 & 3) * 16, q3);
    v16 = ap_mul_i8(v16, v0);
    v20 = ap_vadd_rep_vi8(v21, v22);
    v10 = ap_ld_i64((char *)G + ((v0 & 7) * 8 + 0));
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
