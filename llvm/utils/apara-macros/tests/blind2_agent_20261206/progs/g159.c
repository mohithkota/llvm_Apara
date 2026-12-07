#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[28]; int nloop = 37, nlim = 15;
static const long long INIT[40] = {(long long)0x9f9280753278151aULL,(long long)0xb71491ffc06a416aULL,(long long)0x8efa011e639c51cULL,(long long)0x382b204e629ec2f4ULL,(long long)0x4b13e515a4333862ULL,(long long)0x51269ab74035de32ULL,(long long)0x940e110fa3ee2cc8ULL,109,(long long)0xf2d0a58a2b1f896ULL,(long long)0x2f18740badf96548ULL,(long long)0x8b5426e47fa1f8e2ULL,-90,(long long)0x88aa79ae2ac3f0d8ULL,(long long)0x9818d3d440617cd2ULL,(long long)0x2b4c9eab15e86744ULL,(long long)0x9bc5d9ff2fccb6c8ULL,(long long)0x593c5bd3b9624a0fULL,26,155,(long long)0xfff1a10872a83443ULL,(long long)0x186519f598553afbULL,(long long)0x366d524db33cfd6bULL,200,-34,(long long)0xf03ebec746a170e6ULL,5,(long long)0x27f825ee5fea82ceULL,(long long)0xc5efe8cdfb2aa06cULL,(long long)0xe445d4bf5f0a4d83ULL,-179,(long long)0xe0122f5bee0e4ae9ULL,(long long)0xcfd3ae708eb566dULL,-36,278,123,(long long)0x32102cb4a74eef5cULL,(long long)0xd0811073319873adULL,(long long)0x9e36c4316acaa944ULL,286,(long long)0x2671c1feda79ba12ULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  { long long ix = 124; for (int j = 0; j < 4; j++) { v20 = ap_sub_i64(v22, ap_ldpi_i32((char *)G, &ix, -2)); v19 = ap_add_i32(v8, j); } }
  for (int i1 = 0; i1 < nloop; i1++) {
    v11 = ap_addi_i8(v11, 128);
    v12 = ap_ld_i32((char *)G + ((v20 & 7) * 8 + 0));
    { long long ix = 88; v3 = ap_xor_i64(v11, ap_ldpi_i32((char *)G, &ix, -3)); v2 = ap_add_i64(v23, ix); }
    ap_st_i8((char *)G + ((v14 & 7) * 8 + 5), v16);
    v11 = ap_div_i16(v5, ((v9) & 7) | 1);
    ;
  }
  v12 = ap_sub_u4(v15, v19);
  v2 = ap_cmov_ge_u32(v2, v19, v21);
  v8 = ap_vmul_rep_vi8(v21, v14);
  v11 = ap_and_u16(v4, v13);
  { long long ix = 124; for (int j = 0; j < 13; j++) { v0 = ap_xor_i64(v22, ap_ldpi_u32((char *)G, &ix, -2)); v17 = ap_xor_i64(v21, j); } }
  q1 = ap_ld_u128((char *)G + (v8 & 3) * 16);
  v19 = ap_vsub_vi8(v9, v9);
  v21 = ap_slice(v19, 30, 9);
  v23 = ap_div_i4(v4, ((v21) & 7) | 1);
  for (int i15 = 0; i15 < nloop; i15++) {
    v20 = ap_xnor_u64(v6, v22);
    v10 = ap_vreduce_min_vi16(v5);
    v11 = ap_shl_i8(v12, (v2) & 7);
    v9 = ap_nand_i32(v22, v22);
    v12 = v9 ^ ap_set(6, 25185);
    v22 = ap_vadd_vi8(v7, v21);
    v8 = ap_cmov_lt_u32(v22, v6, v6);
  }
  v7 = ap_addi_i64(v21, 0);
  v5 = ap_vreduce_add_vi16(v18);
  { long long ix = 0; for (int j = 0; j < 8; j++) { v7 = ap_mul_i64(v2, ap_ldpi_i64((char *)G, &ix, 1)); v23 = ap_xor_i64(v7, j); } }
  { long long ix = 124; for (int j = 0; j < 15; j++) { v3 = ap_add_i64(v21, ap_ldpi_i32((char *)G, &ix, -1)); v18 = ap_add_i32(v17, j); } }
  v19 = ap_dot_vu32(v21, v9);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
