#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[34]; int nloop = 26, nlim = 12;
static const long long INIT[46] = {(long long)0xe67756c78f5293dbULL,-235,-256,-110,(long long)0xc76883361744a11eULL,-35,(long long)0x48960c57293c006fULL,(long long)0xdfb876aa6f9e1cc0ULL,(long long)0x654561d13644323dULL,(long long)0x694eaaddaa6b67feULL,60,(long long)0xc2c4bb9dba28780dULL,(long long)0x10153b683523b6d9ULL,(long long)0xa8f9cdfead6b9b12ULL,-265,-72,32,(long long)0x7ad022a08e9ae6b2ULL,(long long)0xcad633b3c7c747a9ULL,(long long)0x466c6f5facf160d5ULL,-7,-209,-152,(long long)0x9e9f9a5d05b2218eULL,(long long)0xec159c2fd00412adULL,(long long)0x1c67b08452f633a8ULL,(long long)0xc2e011a1e82c74fdULL,(long long)0x9c05d977f8db87ccULL,157,242,-236,(long long)0x740d4fd2053d93f4ULL,-242,-94,(long long)0x3ad0ca301acb8e5eULL,(long long)0xdb81c7b01ede77aaULL,(long long)0xccf11c78ac520318ULL,-296,-151,-105,-228,(long long)0xe564cd11769ea53aULL,(long long)0x599940700b0b4a8eULL,-194,(long long)0xcdafac6b73b312c4ULL,(long long)0xa2c0a127a7ef2737ULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v24 = (ap_word)((unsigned long long)(v23) * (unsigned long long)(v2) + 128ULL);
  v5 = ap_vsub_rep_vi32(v10, v6);
  v15 = ap_vreduce_min_vi8(v10);
  v12 = ap_cmov_gt_i16(v5, v21, v6);
  v17 = ap_cmov_lt_u4(v9, v2, v6);
  v29 = ap_vreduce_min_vu32(v12);
  v21 = ap_vreduce_min_vi16(v4);
  v15 = ap_addi_i8(v21, -1);
  for (int i8 = 0; i8 < nloop; i8++) {
    v9 = (ap_word)((unsigned long long)(v3) * (unsigned long long)(v26) + 1ULL);
    v24 = ap_vreduce_max_vu4(v24);
    ap_st_u64((char *)G + ((v6 & 7) * 8 + 0), v15);
    v15 = (ap_word)((unsigned long long)(v5) * (unsigned long long)(v27) + 1ULL);
    v17 = ap_div_u32(v27, ((v29) & 7) | 1);
    v11 = (ap_word)((unsigned long long)(v4) * (unsigned long long)(v24) + 100ULL);
    v16 = ap_or_i8(v22, v9);
    ;
  }
  { long long ix = 0; for (int j = 0; j < 20; j++) { v26 = ap_xor_i64(v20, ap_ldpi_u16((char *)G, &ix, 3)); v7 = ap_xor_i64(v28, j); } }
  for (int i16 = 0; i16 < nlim; i16++) {
    v2 = ap_add_u8(v7, v7);
    v4 = ap_cmov_ge_i8(v18, v19, v2);
    v27 = (ap_word)((unsigned long long)(v21) * (unsigned long long)(v21) + 65535ULL);
    ap_st_u128((char *)G + (v25 & 3) * 16, q0);
    v2 = ap_vadd_rep_vi32(v16, v29);
    v23 = ap_cmov_ge_i64(v14, v2, v21);
    v16 = ap_addi_u64(v15, 0);
    v23 = ap_mul_u8(v10, v8);
    v26 = ap_mul_i64(v20, v14);
    ;
  }
  v20 = ap_vreduce_max_vi4(v1);
  { long long ix = 127; for (int j = 0; j < 13; j++) { v18 = ap_mul_i64(v14, ap_ldpi_i8((char *)G, &ix, -2)); v26 = ap_add_i32(v28, j); } }
  for (int i27 = 0; i27 < nlim; i27++) {
    v16 = (ap_word)((unsigned long long)(v0) * (unsigned long long)(v21) + 100ULL);
    v19 = ap_mul_i4(v29, v5);
    v13 = ap_nor_i16(v3, v0);
    v24 = (ap_word)((unsigned long long)(v12) * (unsigned long long)(v24) + 128ULL);
    v27 = ap_vadd_vi8(v10, v25);
    v28 = ap_nand_u64(v29, v12);
    v10 = ap_vreduce_max_vi16(v23);
    ;
  }
  for (int i34 = 0; i34 < 33; i34++) {
    v26 = ap_cmov_ne_i32(v0, v20, v5);
    v25 = ap_nor_u4(v9, v11);
    v19 = ap_addi_i64(v4, 65535);
    v22 = (ap_word)((unsigned long long)(v0) * (unsigned long long)(v2) + 255ULL);
    v25 = ap_nand_i64(v3, v3);
    v1 = ap_add_u32(v18, v18);
    ;
  }
  v11 = ap_and_i8(v29, v21);
  v20 = ap_vreduce_add_vu32(v1);
  for (int i42 = 0; i42 < 12; i42++) {
    v19 = ap_ld_i64((char *)G + ((v18 & 15) * 8 + 0));
    v25 = (ap_word)((unsigned long long)(v16) * (unsigned long long)(v1) + 1ULL);
    v11 = ap_cmov_ge_u32(v13, v19, v7);
    v0 = ap_shr_i16(v6, (v14) & 7);
    ;
  }
  v21 = ap_xnor_i16(v12, v18);
  v20 = ap_nor_i64(v15, v4);
  for (int i48 = 0; i48 < 16; i48++) {
    v8 = (ap_word)((unsigned long long)(v29) * (unsigned long long)(v11) + 305419896ULL);
    ap_st_u16((char *)G + ((v17 & 3) * 8 + 2), v11);
    v19 = ap_abs_vu16(v17);
    v15 = ap_vsub_vu16(v27, v12);
    v0 = ap_cmov_le_u16(v6, v27, v19);
  }
  v21 = ap_div_i4(v14, ((v2) & 7) | 1);
  { long long ix = 0; for (int j = 0; j < 10; j++) { v4 = ap_add_i64(v9, ap_ldpi_u32((char *)G, &ix, 3)); v12 = ap_xor_i64(v20, j); } }
  { long long ix = 0; for (int j = 0; j < 7; j++) { v19 = ap_mul_i64(v5, ap_ldpi_u8((char *)G, &ix, 1)); v18 = ap_add_i32(v28, j); } }
  v13 = ap_xnor_i64(v3, v20);
  v19 = (ap_word)((unsigned long long)(v3) * (unsigned long long)(v0) + 1ULL);
  v0 = ap_cmov_ge_u32(v6, v25, v0);
  { int c = 0; while (c < 6 && ap_and_u16(v23, v2) != 0) { v3 = ap_shr_u16(v24, 1); v0 = ap_add_i64(v3, c); c++; } }
  v20 = ap_cmov_ge_u8(v19, v16, v27);
  v19 = ap_cmov_ne_u4(v23, v20, v27);
  v17 = ap_add_u16(v14, v3);
  v27 = (ap_word)((unsigned long long)(v14) * (unsigned long long)(v19) + 127ULL);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
