#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[28]; int nloop = 29, nlim = 12;
static const long long INIT[40] = {-61,186,(long long)0xd629d44035a1d006ULL,(long long)0xf7f910a1ece87632ULL,237,-77,(long long)0x9b458f5a5e1bde07ULL,(long long)0xb425f5b9d7654c2dULL,(long long)0x9634491e5170d28fULL,(long long)0xcd253cc13f07e877ULL,136,(long long)0x23ed99af8c0f8c6bULL,(long long)0xb60e6dad19873c79ULL,234,(long long)0x415bcc299c536649ULL,(long long)0x547d217cecec46f7ULL,(long long)0xa27fe6315ae289b0ULL,-171,183,(long long)0xe3d884eab7e37427ULL,(long long)0xd1983d23ec475abfULL,(long long)0x381d42e3fcaa0c67ULL,(long long)0x3ece844d0164c052ULL,274,102,(long long)0xc1e2616faaec1b0eULL,(long long)0x935dbb5f50fde01ULL,97,(long long)0x197c222aead5067cULL,(long long)0x12f06f75369574c8ULL,(long long)0xf6a9b3e5913d2e6bULL,(long long)0x890dee1c25d11a62ULL,(long long)0x7f7e14452478f8eaULL,181,(long long)0xd0ba4ed53f53bda6ULL,(long long)0x6a13a7185c009cb5ULL,(long long)0x2a73b86d1f39e202ULL,(long long)0x2996a6a73cfede5ULL,(long long)0xc714ff5ec3973954ULL,(long long)0xbc60abafd0de7354ULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v9 = ap_div_u8(v9, ((v12) & 7) | 1);
  v6 = ap_div_u8(v5, ((v12) & 7) | 1);
  v19 = ap_cmov_ge_u32(v4, v13, v0);
  v19 = (ap_word)((unsigned long long)(v4) * (unsigned long long)(v20) + 128ULL);
  v23 = ap_cmov_eq_u8(v13, v16, v9);
  v23 = ap_or_i32(v11, v5);
  for (int i6 = 0; i6 < 16; i6++) {
    v15 = ap_abs_vi16(v14);
    v2 = (ap_word)((unsigned long long)(v13) * (unsigned long long)(v13) + 128ULL);
    v20 = ap_shl_u16(v16, (v17) & 7);
    v11 = ap_shl_i64(v16, (v21) & 7);
    v2 = ap_cmov_ge_i4(v23, v12, v13);
    v2 = ap_vreduce_add_vi16(v17);
  }
  v9 = ap_cmov_ge_u4(v8, v20, v21);
  v17 = ap_vadd_rep_vu32(v11, v3);
  v9 = (ap_word)((unsigned long long)(v21) * (unsigned long long)(v22) + 100ULL);
  for (int i15 = 0; i15 < nlim; i15++) {
    v13 = ap_nand_u64(v21, v15);
    v23 = ap_and_u4(v21, v7);
    v17 = ap_dot_vu4(v1, v6);
    v13 = ap_mul_i8(v13, v17);
    v16 = ap_vreduce_max_vu8(v20);
    v11 = ap_ld_u8((char *)G + ((v0 & 3) * 8 + 2));
    v8 = (ap_word)((unsigned long long)(v13) * (unsigned long long)(v16) + 305419896ULL);
    v15 = ap_cmov_eq_u16(v22, v3, v11);
    v5 = ap_cmov_lt_u8(v13, v9, v16);
    v6 = ap_cmov_le_u4(v17, v1, v2);
    ;
  }
  v7 = ap_vsub_rep_vi16(v16, v3);
  { long long ix = 0; for (int j = 0; j < 6; j++) { v3 = ap_mul_i64(v14, ap_ldpi_i8((char *)G, &ix, 1)); v12 = ap_add_i32(v10, j); } }
  v18 = ap_cmov_lt_i16(v5, v1, v17);
  for (int i28 = 0; i28 < nlim; i28++) {
    v3 = ap_vadd_rep_vu8(v18, v9);
    v17 = (ap_word)((unsigned long long)(v2) * (unsigned long long)(v11) + 0ULL);
    v14 = ap_nor_i64(v16, v23);
    v3 = ap_shr_u32(v10, (v6) & 7);
    v12 = (ap_word)((unsigned long long)(v23) * (unsigned long long)(v1) + 255ULL);
  }
  v17 = ap_addi_u16(v20, 128);
  v18 = ap_nand_u4(v5, v15);
  v9 = ap_or_i16(v16, v4);
  v12 = ap_shl_i4(v10, (v23) & 7);
  v3 = ap_abs_vu16(v4);
  v10 = ap_cmov_lt_u16(v8, v13, v18);
  v1 = ap_cmov_le_i4(v0, v11, v18);
  v23 = ap_ld_i32((char *)G + ((v9 & 3) * 8 + 0));
  v17 = ap_nand_u16(v9, v0);
  for (int i42 = 0; i42 < 33; i42++) {
    v22 = (ap_word)((unsigned long long)(v1) * (unsigned long long)(v8) + 0ULL);
    v4 = (ap_word)((unsigned long long)(v0) * (unsigned long long)(v7) + 100ULL);
    v18 = ap_vreduce_max_vu4(v20);
    v15 = ap_or_i8(v17, v15);
    ;
  }
  { long long ix = 0; for (int j = 0; j < 20; j++) { v17 = ap_sub_i64(v1, ap_ldpi_i16((char *)G, &ix, 3)); v18 = ap_add_i32(v17, j); } }
  v1 = (ap_word)((unsigned long long)(v3) * (unsigned long long)(v10) + 305419896ULL);
  for (int i48 = 0; i48 < nlim; i48++) {
    v15 = ap_xnor_i4(v11, v21);
    v1 = ap_abs_vu32(v7);
    v14 = (ap_word)((unsigned long long)(v1) * (unsigned long long)(v23) + 305419896ULL);
    v7 = ap_vreduce_max_vu16(v17);
    v9 = ap_cmov_ne_i4(v17, v2, v9);
    v16 = ap_ld_i32((char *)G + ((v23 & 15) * 8 + 0));
    v8 = ap_vsub_vu16(v5, v10);
    v12 = ap_mul_u4(v15, v17);
    { long long ix = 16; v20 = ap_xor_i64(v5, ap_ldpi_u32((char *)G, &ix, 2)); v1 = ap_add_i64(v11, ix); }
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
