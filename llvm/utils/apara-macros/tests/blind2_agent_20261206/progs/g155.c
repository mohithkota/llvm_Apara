#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[34]; int nloop = 27, nlim = 26;
static const long long INIT[46] = {(long long)0xcf6ac17d6a39b517ULL,-19,-237,(long long)0x86fa4c6cdfa86c77ULL,(long long)0x3cd541f82cb512e8ULL,-201,236,(long long)0x972240329ebc1a7aULL,(long long)0xb8af2b5914a3f318ULL,(long long)0x82b7626d0fb1b1f2ULL,(long long)0x1e1dea0637accb27ULL,(long long)0xd7a5d058cd96d445ULL,(long long)0xeb719c461cfe64bbULL,(long long)0xa2d2c5688d712224ULL,(long long)0xd22ab8ada661dc6ULL,(long long)0x7cbebceeef726258ULL,-117,(long long)0x81b7fc53870caf68ULL,-69,-185,(long long)0x5c5ccc3561c25e71ULL,169,-88,(long long)0x74df567f6da7d6e4ULL,12,(long long)0x98e2c653aabc2630ULL,252,(long long)0xb3713f72ac3ea8b1ULL,(long long)0xda6e92a805a9a39bULL,(long long)0x4fe8f46e10b5f674ULL,(long long)0x9dca4b9b989db090ULL,(long long)0x7e632f2103531b17ULL,(long long)0x4cc9f0c2421ee820ULL,(long long)0x4f2fe8e3390adc3fULL,(long long)0x96914899735d4280ULL,(long long)0x8a294267e4356331ULL,(long long)0x122276dfa93d598cULL,(long long)0xd7a0414db604350eULL,(long long)0xba61b034e1caf2bULL,(long long)0xb6b8a6fff47a6031ULL,244,210,250,(long long)0x8dab10391aa3f7dULL,20,(long long)0xf97751a67c1a2078ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_nand_u4(v2, v2);
  v3 = ap_nor_u32(v3, v1);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_and_u4(v0, v2);
  v1 = ap_nor_u4(v1, v0);
  v2 = ap_or_u8(v3, v3);
  v2 = ap_and_i16(v3, v1);
  v0 = ap_sub_u64(v0, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v27 = ap_cmov_lt_i8(v9, v29, v29);
  { long long ix = 0; for (int j = 0; j < 3; j++) { v18 = ap_mul_i64(v0, ap_ldpi_i32((char *)G, &ix, 2)); v26 = ap_xor_i64(v23, j); } }
  v22 = ap_shr_i8(v12, (v13) & 7);
  v23 = ap_div_u32(v25, ((v24) & 7) | 1);
  v2 = ap_nor_i64(v25, v15);
  v5 = ap_pack_64_32(v21, v19);
  v19 = ap_mul_i64(v26, v17);
  v19 = ap_div_i8(v21, ((v15) & 7) | 1);
  for (int i8 = 0; i8 < nlim; i8++) {
    v5 = ap_shr_u4(v5, (v14) & 7);
    v17 = ap_cmov_gt_u4(v13, v14, v13);
    v4 = ap_nor_i64(v17, v25);
    v16 = ap_add_i64(v11, v13);
    v19 = ap_shr_i32(v9, (v22) & 7);
    v22 = ap_addi_u8(v21, 127);
    v20 = ap_slice(v19, 28, 2);
    v27 = ap_mul_u4(v4, v26);
  }
  for (int i16 = 0; i16 < 16; i16++) {
    v19 = ap_shr_i32(v17, (v7) & 7);
    v3 = ap_ld_u8((char *)G + ((v11 & 3) * 8 + 0));
    v7 = ap_nor_u16(v5, v19);
    v11 = ap_xnor_u8(v23, v13);
    if ((v17 & 15) != 0) { v24 = ap_add_i64(v15, v15); } else { v13 = ap_xor_i64(v24, v29); }
    v11 = (ap_word)((unsigned long long)(v14) * (unsigned long long)(v6) + 128ULL);
    v20 = ap_slice(v3, 53, 19);
  }
  v18 = ap_shl_u32(v13, (v12) & 7);
  v28 = ap_vreduce_max_vi32(v6);
  for (int i25 = 0; i25 < 33; i25++) {
    v23 = ap_addi_i4(v25, 128);
    v27 = ap_vreduce_max_vu16(v6);
    v26 = ap_or_u64(v26, v18);
    v26 = ap_nor_u32(v22, v7);
    v5 = ap_ld_u64((char *)G + ((v16 & 15) * 8 + 0));
    v11 = ap_shl_u16(v14, (v22) & 7);
    v13 = ap_vreduce_add_vi8(v11);
  }
  v0 = ap_nor_i4(v27, v10);
  v4 = ap_cmov_gt_i8(v3, v27, v24);
  v6 = ap_and_u32(v23, v0);
  v17 = ap_shr_i8(v7, (v18) & 7);
  v3 = ap_vreduce_mul_vu32(v5);
  v24 = ap_xnor_i64(v6, v5);
  v12 = ap_cmov_eq_u32(v21, v7, v28);
  v21 = ap_xor_u8(v10, v24);
  v13 = ap_slice(v26, 60, 22);
  v6 = ap_dot_acc_vi8(v13, v2, v29);
  v26 = ap_pack_64_32(v18, v3);
  v19 = ap_xor_i32(v17, v16);
  v13 = ap_shl_i32(v11, (v2) & 7);
  v15 = ap_vsub_vu8(v9, v5);
  { long long ix = 126; for (int j = 0; j < 20; j++) { v1 = ap_mul_i64(v1, ap_ldpi_u16((char *)G, &ix, -2)); v27 = ap_add_i32(v18, j); } }
  v7 = (ap_word)((unsigned long long)(v5) * (unsigned long long)(v15) + 32768ULL);
  ap_st_i64((char *)G + ((v25 & 15) * 8 + 0), v16);
  { ap_u256 w = ap_ld_u256((char *)G + (v24 & 1) * 32); w[3] = v16; ap_st_u256((char *)G + (v20 & 1) * 32, w); v14 = ap_pack_64_16(w); }
  for (int i50 = 0; i50 < 33; i50++) {
    v20 = ap_dot_acc_vi4(v16, v20, v0);
    v28 = ap_shl_i32(v13, (v22) & 7);
    v20 = ap_sub_u4(v7, v29);
    v18 = (ap_word)((unsigned long long)(v28) * (unsigned long long)(v26) + 305419896ULL);
    v16 = ap_add_i8(v21, v26);
    v26 = ap_pack_64_32(v2, v0);
    v8 = ap_vsub_vu8(v13, v0);
    v26 = ap_ld_u8((char *)G + ((v12 & 7) * 8 + 7));
    v26 = ap_shl_u32(v11, (v4) & 7);
  }
  v29 = ap_dot_acc_vu8(v22, v8, v24);
  v27 = ap_add_u64(v26, v15);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
