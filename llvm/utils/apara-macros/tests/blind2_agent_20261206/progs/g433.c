#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[28]; int nloop = 40, nlim = 4;
static const long long INIT[40] = {(long long)0x596c38059e58391aULL,-180,(long long)0x310587f8959f4df5ULL,(long long)0x50e136a225ab4e07ULL,-257,(long long)0xf6b65491f14b532aULL,(long long)0x9b8cd0750147957dULL,273,-89,(long long)0x42a5b8849596b319ULL,(long long)0xed88c7e4771394e1ULL,(long long)0xfd88b41ae72ad43ULL,-198,49,(long long)0x3ff6fceab06c8012ULL,(long long)0x3aa7cf81b8faae82ULL,76,(long long)0x8767522ee3a04119ULL,44,-161,(long long)0x6ba1ba5973eaf8f4ULL,(long long)0xc042b682568ae548ULL,(long long)0xf50520927003de14ULL,(long long)0xb302f3125736014fULL,(long long)0x1dfdaba98eadb38fULL,-61,(long long)0x2ae540bc6f0acbfcULL,(long long)0xd12ecc17ae601abaULL,-188,(long long)0xd74113fb5c3889aULL,-250,(long long)0x64a4666454dca66cULL,(long long)0x8a3acdc4011f399fULL,(long long)0x638b07675a042e9fULL,(long long)0x500e8d181d70d30aULL,(long long)0x9e5821b3e4915fb1ULL,(long long)0xe58013af25cdf7b7ULL,(long long)0xe8e5f8d9ef3e7bb6ULL,137,(long long)0xeb175981555d79faULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_xor_i4(v0, v2);
  v1 = ap_xnor_i64(v2, v3);
  v2 = ap_nor_i16(v3, v1);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_or_i32(v3, v1);
  v0 = ap_sub_i8(v1, v0);
  v1 = ap_and_i64(v1, v0);
  v0 = ap_nand_i4(v1, v0);
  v0 = ap_or_i4(v3, v2);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v17 = ap_shl_u4(v0, (v15) & 7);
  v9 = ap_shr_i8(v17, (v11) & 7);
  v22 = ap_vreduce_add_vi8(v18);
  for (int i3 = 0; i3 < nloop; i3++) {
    v16 = ap_cmov_eq_u16(v4, v11, v19);
    v11 = (ap_word)((unsigned long long)(v22) * (unsigned long long)(v16) + 100ULL);
    v19 = ap_vreduce_min_vi32(v16);
    v13 = ap_addi_u4(v3, -32768);
    v2 = (ap_word)((unsigned long long)(v3) * (unsigned long long)(v5) + 100ULL);
    v17 = ap_addi_i64(v18, -100);
    ;
  }
  v22 = (ap_word)((unsigned long long)(v4) * (unsigned long long)(v1) + 1ULL);
  v16 = ap_dot_vu8(v6, v5);
  for (int i11 = 0; i11 < 12; i11++) {
    v7 = ap_vsub_rep_vu16(v11, v18);
    v5 = ap_cmov_eq_i32(v18, v3, v23);
    v22 = ap_add_i64(v9, v4);
    v17 = ap_vadd_rep_vi32(v2, v20);
    v3 = (ap_word)((unsigned long long)(v4) * (unsigned long long)(v15) + 1ULL);
    v0 = ap_mul_i4(v23, v11);
    ;
  }
  v22 = ap_cmov_lt_u32(v19, v4, v13);
  for (int i18 = 0; i18 < nlim; i18++) {
    v17 = ap_slice(v17, 16, 2);
    v22 = ap_mul_u4(v6, v3);
    v5 = ap_ld_be32((char *)G + (((v2 & 7) * 8) + 0));
    v14 = ap_add_u4(v17, v0);
    v13 = (ap_word)((unsigned long long)(v17) * (unsigned long long)(v5) + 32767ULL);
    v3 = (ap_word)((unsigned long long)(v15) * (unsigned long long)(v21) + 305419896ULL);
    ;
  }
  v16 = (ap_word)((unsigned long long)(v19) * (unsigned long long)(v1) + 305419896ULL);
  ap_st_u128((char *)G + (v0 & 3) * 16, q1);
  v12 = ap_pack_64_32(v4, v1);
  v4 = (ap_word)((unsigned long long)(v4) * (unsigned long long)(v19) + 65535ULL);
  v2 = ap_xnor_u64(v22, v16);
  v14 = ap_cmov_le_i8(v1, v1, v20);
  v12 = (ap_word)((unsigned long long)(v2) * (unsigned long long)(v22) + 128ULL);
  v11 = ap_slice(v12, 4, 2);
  v10 = ap_nor_u64(v20, v11);
  v14 = ap_xnor_i16(v12, v18);
  for (int i34 = 0; i34 < 16; i34++) {
    v7 = ap_vadd_vu8(v16, v11);
    v21 = ap_vmul_rep_vu32(v0, v5);
    v1 = ap_cmov_gt_u4(v4, v11, v19);
    v16 = ap_addi_u16(v17, 1);
    v13 = ap_addi_u16(v18, 127);
    v3 = ap_vreduce_max_vi32(v4);
    v5 = ap_div_i8(v22, ((v15) & 7) | 1);
  }
  for (int i41 = 0; i41 < nlim; i41++) {
    q3 = ap_ld_u128((char *)G + (v4 & 3) * 16);
    v18 = ap_nor_u8(v17, v3);
    v15 = (ap_word)((unsigned long long)(v20) * (unsigned long long)(v11) + 127ULL);
    v8 = ap_vmul_rep_vi8(v13, v15);
    ;
  }
  { long long ix = 0; for (int j = 0; j < 7; j++) { v18 = ap_xor_i64(v13, ap_ldpi_i8((char *)G, &ix, 3)); v7 = ap_xor_i64(v11, j); } }
  v12 = ap_nand_u32(v22, v8);
  q0 = ap_ld_u128((char *)G + (v19 & 3) * 16);
  v7 = (ap_word)((unsigned long long)(v23) * (unsigned long long)(v1) + 255ULL);
  v16 = ap_vadd_rep_vu32(v5, v14);
  for (int i50 = 0; i50 < nloop; i50++) {
    v0 = (ap_word)((unsigned long long)(v2) * (unsigned long long)(v22) + 305419896ULL);
    v14 = ap_vreduce_max_vi32(v12);
    v21 = ap_vreduce_min_vi4(v15);
    v6 = ap_cmov_ne_i32(v12, v13, v15);
    v1 = ap_xor_i32(v12, v12);
    v22 = ap_vreduce_max_vi8(v10);
    v15 = (ap_word)((unsigned long long)(v19) * (unsigned long long)(v12) + 305419896ULL);
    v3 = ap_slice(v21, 52, 47);
    v21 = ap_mul_i16(v19, v10);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
