#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[14]; int nloop = 30, nlim = 27;
static const long long INIT[26] = {(long long)0xc4c9e182dd23a9d9ULL,-215,231,(long long)0x9ce8902c6e538edfULL,-49,(long long)0x1d07b794b54b3703ULL,(long long)0xeb7c56784d766dc8ULL,-244,-8,(long long)0xe60cef7dd96b530eULL,(long long)0x8008672911d1b33fULL,125,(long long)0x620e7f7a2b4f2a7ULL,(long long)0x52c5a803a2e13e2eULL,35,-282,(long long)0xa6ed20d0d31a19ULL,-122,12,-115,288,(long long)0x14d2fe62d8361f07ULL,(long long)0xcb04d5a6058ea803ULL,-202,(long long)0xc1d6e82fecce57edULL,(long long)0x744c2d8e42f1cc39ULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v3 = ap_vadd_vu32(v9, v5);
  v7 = ap_xnor_i32(v5, v3);
  v3 = ap_ld_be32((char *)G + (((v5 & 7) * 8) + 0));
  v3 = ap_cmov_ne_i64(v9, v5, v6);
  v0 = ap_shr_i16(v2, (v7) & 7);
  ap_st_i64((char *)G + ((v9 & 3) * 8 + 0), v6);
  v8 = ap_div_u8(v4, ((v4) & 7) | 1);
  v0 = ap_cmov_gt_i4(v2, v8, v1);
  for (int i8 = 0; i8 < nlim; i8++) {
    v5 = ap_dot_vi4(v9, v3);
    v0 = ap_vmul_rep_vu16(v2, v5);
    v3 = ap_div_i64(v5, ((v0) & 7) | 1);
    q3 = ap_ld_u128((char *)G + (v1 & 3) * 16);
    ;
  }
  { long long ix = 0; for (int j = 0; j < 27; j++) { v7 = ap_add_i64(v4, ap_ldpi_u8((char *)G, &ix, 1)); v8 = ap_xor_i64(v7, j); } }
  v7 = ap_mul_u32(v0, v5);
  { long long ix = 72; v7 = ap_xor_i64(v3, ap_ldpi_i32((char *)G, &ix, -2)); v4 = ap_add_i64(v1, ix); }
  v7 = ap_vmul_vu16(v5, v5);
  v4 = ap_vmul_vu8(v3, v2);
  for (int i17 = 0; i17 < 8; i17++) {
    v5 = ap_ld_be32((char *)G + (((v4 & 7) * 8) + 0));
    v9 = ap_add_i8(v0, v0);
    v5 = ap_shl_u16(v0, (v2) & 7);
    v9 = ap_shr_u32(v8, (v9) & 7);
    v4 = ap_and_i16(v1, v0);
    v6 = ap_xnor_i16(v2, v1);
    v6 = ap_dot_vi8(v9, v6);
    v1 = ap_addi_i32(v3, 128);
    q3 = ap_ld_u128((char *)G + (v3 & 3) * 16);
    v4 = ap_vsub_rep_vi16(v4, v4);
  }
  q3 = ap_ld_u128((char *)G + (v7 & 3) * 16);
  for (int i28 = 0; i28 < nloop; i28++) {
    v7 = ap_nor_u8(v6, v1);
    v2 = ap_xnor_i16(v5, v9);
    if ((v1 & 7) != 1) { v0 = ap_add_i64(v3, v6); } else { v9 = ap_xor_i64(v7, v9); }
    v9 = ap_add_i4(v5, v6);
    v7 = ap_slice(v6, 39, 1);
    { ap_u256 w = ap_ld_u256((char *)G + (v8 & 1) * 32); w[1] = v5; ap_st_u256((char *)G + (v5 & 1) * 32, w); v6 = ap_pack_64_16(w); }
    v1 = ap_ld_be32((char *)G + (((v9 & 7) * 8) + 0));
    ;
  }
  ap_st_i64((char *)G + ((v7 & 7) * 8 + 0), v5);
  { long long ix = 124; for (int j = 0; j < 15; j++) { v9 = ap_mul_i64(v6, ap_ldpi_i32((char *)G, &ix, -2)); v2 = ap_add_i32(v6, j); } }
  v2 = ap_shl_u4(v0, (v7) & 7);
  v8 = ap_slice(v0, 45, 9);
  v6 = ap_or_i32(v4, v5);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9;
  OUT[10] = q0[0] ^ q1[1]; OUT[11] = q2[0] ^ (q3[1] >> 3); return 0; }
