#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[28]; int nloop = 28, nlim = 1;
static const long long INIT[40] = {-207,174,(long long)0x29005a4d2ba592ecULL,(long long)0xe395879953cb09dfULL,(long long)0xae666c5869347ccaULL,(long long)0x27e0c6e78b427c76ULL,174,-62,112,(long long)0xec2f3bbcbfe04390ULL,176,(long long)0x6c2fa689a1e63077ULL,(long long)0xfdcd8c6818539f8aULL,-6,(long long)0x7b112960beab4e14ULL,(long long)0x40eb4407fe60ed19ULL,229,(long long)0x897c357717541aa4ULL,(long long)0x533a5f01fbac9f83ULL,(long long)0x883b28c149e9b9aULL,-69,(long long)0xb61a93a3875b5a35ULL,(long long)0x1becd1f4d7ae2cd4ULL,(long long)0x118cb5f4df2adf71ULL,140,(long long)0xcb27ec698ae0b5b2ULL,(long long)0xaa67d022f451aa72ULL,(long long)0x5c74e672ffdf5c6aULL,-67,(long long)0x83a9489a77d039e2ULL,-275,-115,(long long)0x817e10f27bf44244ULL,(long long)0xf2fb35fd9601b48bULL,(long long)0x2b7aa26c4ead6abcULL,(long long)0x42c4fb62c5384cd0ULL,(long long)0x4acfb84ce2b6f41dULL,(long long)0x3d3227060877215fULL,(long long)0x9afa3c6414fb71bbULL,(long long)0x4e2b8c6d8151a4b5ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_or_u4(v1, v3);
  v1 = ap_xor_i16(v0, v0);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_add_u4(v3, v0);
  v1 = ap_xnor_i4(v3, v2);
  v2 = ap_sub_i8(v0, v1);
  v1 = ap_mul_u16(v3, v2);
  v0 = ap_nand_u32(v3, v3);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < nloop; i0++) {
    v1 = ap_cmov_ge_u32(v12, v16, v11);
    v14 = (ap_word)((unsigned long long)(v7) * (unsigned long long)(v0) + 305419896ULL);
    v17 = ap_cmov_le_i32(v17, v21, v12);
    v22 = (ap_word)((unsigned long long)(v9) * (unsigned long long)(v21) + 100ULL);
    v21 = ap_shr_i32(v2, (v16) & 7);
    v6 = ap_cmov_gt_i16(v19, v8, v4);
    v8 = ap_div_i8(v4, ((v3) & 7) | 1);
    ap_st_i32((char *)G + ((v20 & 3) * 8 + 4), v12);
    ;
  }
  for (int i8 = 0; i8 < nlim; i8++) {
    v13 = (ap_word)((unsigned long long)(v1) * (unsigned long long)(v5) + 32767ULL);
    v4 = ap_xor_i64(v16, v9);
    v16 = ap_vadd_vu8(v1, v4);
    v18 = (ap_word)((unsigned long long)(v2) * (unsigned long long)(v20) + 5ULL);
    v12 = ap_addi_u4(v3, -32768);
    ;
  }
  v4 = (ap_word)((unsigned long long)(v4) * (unsigned long long)(v14) + 1ULL);
  v14 = ap_cmov_gt_i64(v2, v5, v1);
  for (int i15 = 0; i15 < nlim; i15++) {
    v22 = ap_vreduce_max_vu32(v5);
    v19 = ap_vreduce_min_vi4(v2);
    v14 = (ap_word)((unsigned long long)(v1) * (unsigned long long)(v3) + 32767ULL);
    v9 = ap_mul_i64(v16, v15);
  }
  for (int i19 = 0; i19 < nlim; i19++) {
    v3 = ap_nor_i32(v20, v22);
    v7 = ap_abs_vu4(v12);
    v16 = ap_cmov_lt_u4(v14, v9, v6);
    v23 = ap_cmov_gt_u32(v7, v3, v17);
    v3 = (ap_word)((unsigned long long)(v15) * (unsigned long long)(v6) + 0ULL);
    v7 = (ap_word)((unsigned long long)(v4) * (unsigned long long)(v19) + 1ULL);
    v9 = ap_nor_i64(v10, v9);
    v11 = ap_addi_i64(v10, -32768);
    v16 = ap_cmov_ne_u16(v9, v4, v16);
    v19 = (ap_word)((unsigned long long)(v4) * (unsigned long long)(v5) + 0ULL);
    ;
  }
  v5 = ap_addi_i32(v12, -100);
  v8 = ap_shl_u8(v17, (v22) & 7);
  v10 = ap_vadd_vi8(v14, v7);
  { long long ix = 0; for (int j = 0; j < 15; j++) { v21 = ap_add_i64(v0, ap_ldpi_u32((char *)G, &ix, 2)); v2 = ap_add_i32(v18, j); } }
  ap_st_i16((char *)G + ((v17 & 15) * 8 + 4), v14);
  v1 = (ap_word)((unsigned long long)(v6) * (unsigned long long)(v3) + 100ULL);
  v16 = ap_cmov_le_i32(v20, v13, v16);
  ap_st_u128((char *)G + (v8 & 3) * 16, q2);
  v17 = ap_vreduce_min_vi4(v21);
  v18 = ap_cmov_ge_i32(v11, v11, v22);
  v6 = ap_vreduce_mul_vu32(v22);
  v11 = v17 ^ ap_set(6, 38308);
  v2 = ap_vreduce_min_vi8(v23);
  v13 = ap_vadd_rep_vi8(v10, v21);
  v22 = ap_xor_u8(v18, v5);
  v12 = ap_xnor_u4(v9, v17);
  for (int i45 = 0; i45 < 12; i45++) {
    v10 = ap_cmov_ne_i32(v12, v15, v18);
    q3[1] = v20; v17 = ap_xor_i64(q2[0], v0);
    v16 = ap_cmov_eq_i4(v18, v6, v7);
    v13 = ap_cmov_lt_i32(v13, v5, v1);
  }
  v5 = ap_vadd_rep_vi8(v23, v19);
  v11 = ap_cmov_le_i32(v0, v15, v8);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
