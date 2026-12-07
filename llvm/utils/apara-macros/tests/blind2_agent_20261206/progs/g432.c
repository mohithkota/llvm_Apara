#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[40]; int nloop = 40, nlim = 4;
static const long long INIT[52] = {95,(long long)0x2eb058e8e5352f24ULL,(long long)0xa280753f8426d3e5ULL,(long long)0x8319420b7c7ab883ULL,-299,(long long)0xc30f9a7f56a598c9ULL,(long long)0x77913fa4b743cc32ULL,(long long)0xc0bf2de7a9c9c4f5ULL,170,(long long)0x1aa74d854df25320ULL,21,-68,87,-183,-182,51,7,(long long)0xae8283876494a46bULL,11,(long long)0xca265ccd874defebULL,143,(long long)0xb0adc90e6d835b53ULL,-251,(long long)0x95f2f243d9c40f0eULL,(long long)0x22c20538069194f3ULL,5,(long long)0x4a0d16a4c9e58ef8ULL,(long long)0xbdd4c81180bc0e14ULL,-39,(long long)0xdc2392b9c21993ecULL,(long long)0x746d358396da597bULL,-62,(long long)0x14eb252e8d6c68d5ULL,(long long)0x636de36e48bd69ccULL,(long long)0xcb938878d3532fc7ULL,-211,(long long)0x5e0b633e440cc4deULL,(long long)0x812de720c0a06dd3ULL,(long long)0xc00f1c376422ecd9ULL,(long long)0x37837312da7dc3baULL,(long long)0x2df692b55543e1a2ULL,(long long)0x540f4e685b177198ULL,(long long)0xf4900300ccf34ed1ULL,86,(long long)0x45c024d503288866ULL,171,-18,66,116,(long long)0x9b0b9581aea349f0ULL,279,(long long)0xcf082f3e2212dcfaULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_xor_u64(v2, v2);
  v3 = ap_and_i64(v2, v2);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_and_i4(v1, v3);
  v1 = ap_sub_i4(v0, v2);
  v1 = ap_nor_u4(v1, v1);
  v0 = ap_sub_i4(v3, v3);
  v3 = ap_sub_u64(v2, v3);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29], v30 = INIT[30], v31 = INIT[31], v32 = INIT[32], v33 = INIT[33], v34 = INIT[34], v35 = INIT[35];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < nloop; i0++) {
    ap_st_i8((char *)G + ((v33 & 3) * 8 + 5), v6);
    v26 = ap_vsub_rep_vi8(v14, v28);
    v15 = ap_vreduce_add_vi32(v29);
    v35 = ap_cmov_eq_u16(v23, v12, v34);
    v24 = ap_sub_u16(v28, v27);
    v30 = (ap_word)((unsigned long long)(v0) * (unsigned long long)(v1) + 5ULL);
    v15 = ap_cmov_eq_i8(v25, v11, v12);
    v26 = ap_slice(v26, 6, 6);
    v14 = ap_vadd_vi32(v20, v25);
    ;
  }
  v14 = ap_mul_i4(v3, v15);
  v0 = ap_cmov_ne_i4(v21, v25, v2);
  v7 = ap_nor_u16(v5, v16);
  v2 = ap_vsub_rep_vu32(v5, v15);
  v13 = ap_vreduce_min_vu32(v32);
  v31 = ap_or_i64(v23, v29);
  v27 = ap_addi_u16(v24, 127);
  v28 = (ap_word)((unsigned long long)(v5) * (unsigned long long)(v15) + 32768ULL);
  v19 = ap_vmul_rep_vi8(v0, v1);
  { long long ix = 126; for (int j = 0; j < 26; j++) { v8 = ap_mul_i64(v18, ap_ldpi_u16((char *)G, &ix, -1)); v35 = ap_xor_i64(v21, j); } }
  v35 = ap_div_i64(v25, ((v19) & 7) | 1);
  v13 = (ap_word)((unsigned long long)(v21) * (unsigned long long)(v12) + 1ULL);
  { long long ix = 0; for (int j = 0; j < 16; j++) { v29 = ap_xor_i64(v33, ap_ldpi_u16((char *)G, &ix, 2)); v32 = ap_add_i32(v15, j); } }
  v35 = ap_abs_vu16(v28);
  v12 = ap_div_i16(v10, ((v1) & 7) | 1);
  v10 = ap_or_u16(v20, v7);
  v7 = ap_vmul_vi16(v20, v9);
  v2 = ap_add_u32(v7, v18);
  { long long ix = 0; for (int j = 0; j < 30; j++) { v30 = ap_sub_i64(v35, ap_ldpi_u16((char *)G, &ix, 1)); v35 = ap_add_i32(v32, j); } }
  for (int i28 = 0; i28 < 8; i28++) {
    v20 = (ap_word)((unsigned long long)(v22) * (unsigned long long)(v7) + 128ULL);
    v33 = ap_add_u64(v19, v7);
    v5 = ap_pack_64_32(v9, v30);
    v11 = ap_add_u4(v29, v16);
    v19 = ap_cmov_lt_i64(v3, v31, v28);
    v6 = ap_cmov_gt_i8(v8, v5, v17);
    v34 = (ap_word)((unsigned long long)(v31) * (unsigned long long)(v13) + 1ULL);
    v13 = (ap_word)((unsigned long long)(v33) * (unsigned long long)(v32) + 100ULL);
    v21 = ap_abs_vu32(v6);
  }
  v0 = ap_cmov_ge_i4(v24, v29, v19);
  v0 = ap_add_i64(v32, v24);
  v34 = ap_vsub_vu32(v35, v5);
  for (int i40 = 0; i40 < 12; i40++) {
    v10 = ap_vreduce_min_vu8(v1);
    v23 = ap_vreduce_min_vi16(v30);
    v18 = ap_vreduce_add_vi4(v3);
    v7 = (ap_word)((unsigned long long)(v8) * (unsigned long long)(v22) + 5ULL);
  }
  v1 = ap_vreduce_min_vu4(v24);
  v8 = ap_shl_i16(v35, (v30) & 7);
  v22 = ap_vreduce_max_vi16(v21);
  v6 = ap_vadd_vi8(v10, v1);
  v29 = ap_cmov_lt_i64(v32, v15, v27);
  q3[1] = v12; v13 = ap_xor_i64(q0[0], v2);
  v28 = ap_nor_i4(v14, v31);
  v21 = ap_cmov_eq_u16(v34, v26, v3);
  { long long ix = 0; for (int j = 0; j < 6; j++) { v25 = ap_add_i64(v10, ap_ldpi_i32((char *)G, &ix, 2)); v15 = ap_add_i32(v35, j); } }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29; OUT[30] = v30; OUT[31] = v31; OUT[32] = v32; OUT[33] = v33; OUT[34] = v34; OUT[35] = v35;
  OUT[36] = q0[0] ^ q1[1]; OUT[37] = q2[0] ^ (q3[1] >> 3); return 0; }
