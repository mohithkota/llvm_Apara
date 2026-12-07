#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[20]; int nloop = 36, nlim = 40;
static const long long INIT[32] = {(long long)0xcf54ea69254e8c02ULL,-130,(long long)0x9163d7c18ee7ef84ULL,(long long)0x2b4f2fbe15e81867ULL,(long long)0x4d69cf068703669ULL,-1,-36,-51,(long long)0x69c2cf223de5e2c8ULL,-125,296,-209,(long long)0x1f635ed91dee883aULL,200,-41,(long long)0xa1b760ced7b7e74fULL,(long long)0x467e985d750f3049ULL,(long long)0x2a684202d2960a4dULL,113,(long long)0xef7a06c27a1b1192ULL,-245,(long long)0x49b39d346fc0cd71ULL,(long long)0x1acd81e8bbe5b7ULL,-133,(long long)0x669879662ab30912ULL,219,48,(long long)0xe09a9fc2e8d43bf2ULL,(long long)0x5ff8470edff6edfULL,(long long)0x3b2bfa6ff5052c1cULL,(long long)0x6cabe21553ca596bULL,(long long)0x40f98e2528424b44ULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v8 = ap_cmov_gt_i4(v11, v1, v7);
  for (int i1 = 0; i1 < nlim; i1++) {
    ap_st_u64((char *)G + ((v5 & 3) * 8 + 0), v15);
    { ap_u256 w = ap_ld_u256((char *)G + (v13 & 1) * 32); w[1] = v12; ap_st_u256((char *)G + (v7 & 1) * 32, w); v13 = ap_pack_64_16(w); }
    q3[0] = v9; v4 = ap_xor_i64(q2[0], v7);
    v10 = (ap_word)((unsigned long long)(v3) * (unsigned long long)(v7) + 100ULL);
  }
  v3 = ap_nand_i8(v1, v14);
  for (int i6 = 0; i6 < 8; i6++) {
    v12 = ap_ld_u16((char *)G + ((v13 & 3) * 8 + 0));
    v13 = ap_slice(v1, 46, 46);
    { long long ix = 40; v12 = ap_xor_i64(v5, ap_ldpi_i16((char *)G, &ix, 2)); v2 = ap_add_i64(v3, ix); }
    v5 = ap_vreduce_min_vi4(v3);
  }
  v10 = ap_sub_i4(v2, v9);
  v15 = ap_ld_u8((char *)G + ((v12 & 15) * 8 + 0));
  for (int i12 = 0; i12 < nlim; i12++) {
    ap_st_i8((char *)G + ((v3 & 15) * 8 + 7), v14);
    v1 = ap_div_u32(v8, ((v8) & 7) | 1);
    v12 = ap_ld_be32((char *)G + (((v8 & 7) * 8) + 0));
    v15 = ap_vmul_vu32(v11, v12);
    v12 = ap_dot_acc_vi16(v9, v15, v1);
    { ap_u256 w = ap_ld_u256((char *)G + (v14 & 1) * 32); w[0] = v0; ap_st_u256((char *)G + (v8 & 1) * 32, w); v2 = ap_pack_64_16(w); }
    v12 = ap_shl_i32(v4, (v9) & 7);
    v6 = ap_mul_i4(v0, v9);
    ;
  }
  v8 = ap_xor_u16(v9, v7);
  v4 = ap_and_u8(v10, v9);
  for (int i22 = 0; i22 < nloop; i22++) {
    v0 = ap_xor_i64(v8, H[(v13 & 31)]);
    v15 = ap_dot_acc_vu16(v11, v15, v5);
    q2 = ap_ld_u128((char *)G + (v0 & 3) * 16);
    v11 = ap_addi_i16(v3, 255);
    v8 = ap_ld_u8((char *)G + ((v13 & 15) * 8 + 0));
    v10 = ap_mul_u4(v9, v12);
    q2[0] = v14; v1 = ap_xor_i64(q3[0], v5);
    v1 = ap_pack_64_32(v8, v10);
    v9 = ap_add_u4(v9, v15);
  }
  ap_st_u8((char *)G + ((v4 & 3) * 8 + 1), v13);
  for (int i32 = 0; i32 < nlim; i32++) {
    v12 = ap_ld_i32((char *)G + ((v2 & 3) * 8 + 4));
    v15 = ap_vreduce_add_vi4(v8);
    v0 = ap_dot_vi16(v9, v9);
    v4 = ap_dot_acc_vi32(v11, v13, v8);
    v15 = ap_add_u64(v1, v4);
    v8 = ap_abs_vi4(v13);
    v14 = ap_pack_64_32(v7, v14);
    v3 = ap_dot_acc_vu16(v8, v11, v5);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15;
  OUT[16] = q0[0] ^ q1[1]; OUT[17] = q2[0] ^ (q3[1] >> 3); return 0; }
