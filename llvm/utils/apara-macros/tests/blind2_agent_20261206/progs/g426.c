#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[28]; int nloop = 31, nlim = 4;
static const long long INIT[40] = {(long long)0x1fa10507f588ae0bULL,(long long)0x868cd236a91b1528ULL,(long long)0x54616f5fce39ee10ULL,100,19,(long long)0x59cb8d9f593923d2ULL,-24,0,(long long)0x759e034edf3a624ULL,(long long)0xbe70c620f93bea29ULL,(long long)0x8138b0a638e7a411ULL,(long long)0x20940a0d570c8274ULL,(long long)0x17fe5fedf2d19588ULL,-263,-216,291,254,(long long)0x61dcb8e0324e851bULL,275,(long long)0x88741bf8d1eb3f19ULL,(long long)0x6217dcbeee364a6cULL,21,-211,(long long)0xe0f2c972aa75a36cULL,(long long)0x49987fc8c28e9e55ULL,(long long)0x12ae71ecb9f18a81ULL,(long long)0xee5ab16af588ab98ULL,(long long)0xcc4c8b1eccfc0bc2ULL,(long long)0xd8144caa476af275ULL,(long long)0x92f387871b58eab3ULL,-231,(long long)0xcba786c982670a9dULL,(long long)0x6dac08da0bf88c32ULL,(long long)0xb4ebdaee73135864ULL,(long long)0x2d079f7cb3ded489ULL,214,-144,(long long)0xbe879543098df7ddULL,-165,(long long)0x9976d7ee9f466831ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_add_i8(v1, v2);
  v1 = ap_nand_u64(v3, v1);
  v0 = ap_and_u8(v3, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  ap_st_i16((char *)G + ((v6 & 15) * 8 + 2), v2);
  v16 = ap_cmov_gt_u32(v20, v1, v5);
  { long long ix = 0; for (int j = 0; j < 4; j++) { v17 = ap_mul_i64(v19, ap_ldpi_u32((char *)G, &ix, 2)); v15 = ap_xor_i64(v13, j); } }
  for (int i3 = 0; i3 < nlim; i3++) {
    v19 = (ap_word)((unsigned long long)(v0) * (unsigned long long)(v20) + 255ULL);
    v7 = (ap_word)((unsigned long long)(v2) * (unsigned long long)(v0) + 255ULL);
    v7 = ap_div_i16(v12, ((v10) & 7) | 1);
    v13 = (ap_word)((unsigned long long)(v17) * (unsigned long long)(v7) + 1ULL);
    v15 = ap_xor_u64(v8, v12);
    v13 = ap_vreduce_max_vu8(v22);
    v5 = ap_nor_i8(v3, v10);
    v0 = ap_mul_i16(v18, v3);
    ;
  }
  v1 = ap_abs_vu32(v20);
  v2 = ap_vsub_vi32(v9, v2);
  for (int i13 = 0; i13 < nloop; i13++) {
    v4 = ap_div_u32(v20, ((v1) & 7) | 1);
    v17 = (ap_word)((unsigned long long)(v5) * (unsigned long long)(v13) + 32768ULL);
    v0 = ap_div_u64(v14, ((v4) & 7) | 1);
    v2 = ap_addi_u32(v5, 1);
    v10 = ap_vsub_rep_vu32(v16, v11);
    v17 = ap_vreduce_min_vi4(v16);
    v12 = ap_xor_u4(v7, v18);
    v4 = ap_nor_u4(v18, v1);
    v22 = ap_cmov_le_i32(v1, v13, v5);
  }
  for (int i22 = 0; i22 < nlim; i22++) {
    v8 = ap_abs_vi16(v1);
    v22 = ap_vreduce_min_vu16(v21);
    v15 = ap_cmov_eq_u16(v23, v23, v6);
    v11 = (ap_word)((unsigned long long)(v13) * (unsigned long long)(v10) + 100ULL);
    v4 = ap_mul_u64(v11, v22);
    v19 = ap_vreduce_max_vi16(v16);
    v8 = ap_nand_i16(v9, v22);
    v2 = ap_cmov_eq_u16(v20, v8, v19);
    ;
  }
  v15 = ap_vadd_rep_vi8(v6, v11);
  v5 = ap_vreduce_max_vu8(v20);
  v8 = ap_vreduce_add_vu32(v5);
  v10 = ap_cmov_eq_i4(v3, v14, v19);
  for (int i34 = 0; i34 < 12; i34++) {
    v11 = ap_vsub_vu8(v11, v22);
    v1 = ap_vadd_vi8(v17, v21);
    v4 = ap_cmov_le_u16(v20, v19, v5);
    v20 = ap_vsub_vu8(v8, v5);
  }
  v0 = (ap_word)((unsigned long long)(v15) * (unsigned long long)(v22) + 5ULL);
  { long long ix = 127; for (int j = 0; j < 18; j++) { v21 = ap_xor_i64(v7, ap_ldpi_u8((char *)G, &ix, -2)); v12 = ap_add_i32(v19, j); } }
  v22 = (ap_word)((unsigned long long)(v7) * (unsigned long long)(v7) + 255ULL);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
