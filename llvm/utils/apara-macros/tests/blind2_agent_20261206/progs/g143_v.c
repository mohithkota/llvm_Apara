#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[14]; int nloop = 10, nlim = 14;
static volatile const long long INIT[26] = {(long long)0xbbabea96154b958cULL,(long long)0x9270ed54238703deULL,(long long)0x9624051016d85385ULL,(long long)0x199433ca6eb81694ULL,(long long)0xf573b4257e4503edULL,(long long)0x1d093d1f9278e2bcULL,-10,-3,(long long)0x6d566d1c2811509cULL,(long long)0x9be86e633f182844ULL,-100,(long long)0xd90b5dd27bc90a1dULL,(long long)0xc638a125af39e1feULL,(long long)0x82b3387c093bf99fULL,(long long)0xc6da7c16c7b7d772ULL,(long long)0x5ac2b713c6a548f4ULL,(long long)0xee824010a078c827ULL,(long long)0x5817a8a26172c60aULL,256,(long long)0xf5b5b0ec1301e350ULL,(long long)0xe4dadcab707cd620ULL,(long long)0x728c0cc5d4be5510ULL,(long long)0xe2777387f1d597c9ULL,(long long)0x4ada411e04fefe20ULL,-261,166};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < nloop; i0++) {
    v7 = ap_mul_u32(v7, v0);
    v4 = ap_vcast_vi8_from_vu8(v3);
    v3 = ap_vreduce_min_vi16(v8);
    if ((v6 & 3) == 1) { v8 = ap_add_i64(v1, v9); } else { v4 = ap_xor_i64(v3, v2); }
    v5 = ap_vcast_vu32_from_vi32(v5);
    v8 = ap_xor_i64(v0, v2);
    q2[0] = v4; v2 = ap_xor_i64(q3[1], v4);
    ;
  }
  { long long ix = 0; for (int j = 0; j < 27; j++) { v2 = ap_add_i64(v1, ap_ldpi_u8((char *)G, &ix, 3)); v8 = ap_add_i32(v9, j); } }
  v5 = ap_slice(v1, 61, 12);
  { long long ix = 0; for (int j = 0; j < 10; j++) { v5 = ap_xor_i64(v9, ap_ldpi_i16((char *)G, &ix, 2)); v5 = ap_xor_i64(v7, j); } }
  v5 = ap_vreduce_add_vu16(v1);
  { long long ix = 127; for (int j = 0; j < 19; j++) { v1 = ap_xor_i64(v9, ap_ldpi_u8((char *)G, &ix, -1)); v6 = ap_xor_i64(v8, j); } }
  if ((v9 & 3) != 0) { v2 = ap_add_i64(v9, v7); } else { v2 = ap_xor_i64(v3, v6); }
  v1 = ap_cmov_gt_u32(v2, v6, v6);
  v0 = ap_vcast_vu32_from_vi32(v4);
  { long long ix = 0; for (int j = 0; j < 22; j++) { v2 = ap_xor_i64(v9, ap_ldpi_u32((char *)G, &ix, 1)); v9 = ap_xor_i64(v9, j); } }
  v8 = ap_nand_u4(v1, v3);
  { long long ix = 0; for (int j = 0; j < 16; j++) { v5 = ap_xor_i64(v4, ap_ldpi_u8((char *)G, &ix, 1)); v2 = ap_xor_i64(v4, j); } }
  v9 = ap_ld_be64((char *)G + (((v1 & 7) * 8) + 0));
  v0 = ap_ld_be32((char *)G + (((v2 & 7) * 8) + 0));
  v6 = v1 ^ ap_set(4, 34937);
  v6 = ap_div_i8(v5, ((v9) & 7) | 1);
  v1 = ap_cmov_ne_i64(v7, v8, v6);
  for (int i23 = 0; i23 < nlim; i23++) {
    v6 = ap_dot_acc_vu16(v8, v8, v2);
    v9 = ap_or_u4(v1, v1);
    v6 = ap_vmul_rep_vu32(v5, v6);
    v2 = ap_nor_i64(v5, v3);
    v6 = ap_vreduce_max_vi8(v9);
    v0 = ap_and_i64(v2, v6);
    v4 = ap_vadd_rep_vu16(v1, v8);
    v8 = ap_vcast_vu8_from_vi8(v9);
  }
  v9 = ap_vcast_vu32_from_vi32(v7);
  for (int i32 = 0; i32 < 33; i32++) {
    v6 = ap_or_u16(v7, v5);
    v3 = ap_shr_u16(v4, (v5) & 7);
    v8 = ap_ld_i64((char *)G + ((v8 & 7) * 8 + 0));
    v3 = ap_cmov_lt_u32(v2, v6, v9);
    v6 = ap_sub_u32(v7, v6);
    v3 = ap_xnor_u8(v1, v6);
    if ((v9 & 1) == 0) { v5 = ap_add_i64(v2, v7); } else { v0 = ap_xor_i64(v1, v5); }
    v1 = ap_add_u4(v5, v5);
  }
  for (int i40 = 0; i40 < nloop; i40++) {
    v3 = ap_nand_i4(v9, v6);
    v4 = ap_shr_u4(v7, (v0) & 7);
    v9 = (ap_word)((unsigned long long)(v5) * (unsigned long long)(v4) + 0ULL);
    v2 = ap_addi_u32(v2, 5);
    v0 = ap_vmul_vu8(v0, v7);
    v3 = ap_cmov_ne_i64(v7, v2, v4);
    v6 = ap_abs_vi8(v9);
    v5 = ap_ld_i32((char *)G + ((v5 & 15) * 8 + 0));
    ;
  }
  v8 = ap_dot_vi32(v6, v0);
  { long long ix = 120; for (int j = 0; j < 15; j++) { v7 = ap_add_i64(v2, ap_ldpi_i64((char *)G, &ix, -1)); v5 = ap_xor_i64(v6, j); } }
  v3 = ap_and_u32(v7, v4);
  { long long ix = 124; for (int j = 0; j < 15; j++) { v7 = ap_mul_i64(v9, ap_ldpi_i32((char *)G, &ix, -2)); v5 = ap_add_i32(v8, j); } }
  v1 = ap_vreduce_max_vu4(v8);
  q2[1] = v9; v9 = ap_xor_i64(q3[0], v5);
  ap_st_u128((char *)G + (v5 & 3) * 16, q0);
  v5 = ap_vadd_vi16(v1, v3);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9;
  OUT[10] = q0[0] ^ q1[1]; OUT[11] = q2[0] ^ (q3[1] >> 3); return 0; }
