#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[28]; int nloop = 39, nlim = 26;
static const long long INIT[40] = {-100,-243,(long long)0x7387da67d9d2ef5dULL,(long long)0x53743a2d871cfc69ULL,(long long)0xa137a5d27e8837d2ULL,235,(long long)0x53a7cfa066fb1d88ULL,(long long)0x7706c40f6cfb9af5ULL,-263,(long long)0x411cbcbbc0b9d65aULL,(long long)0xdc988149dfb993b1ULL,(long long)0xbbf2005f7cbf929ULL,-119,-198,(long long)0x2f9978142bdf0f1ULL,(long long)0x33a0aee0ea3c6e08ULL,(long long)0xe0e5a9c220a388d5ULL,(long long)0xa7787457ca7e41faULL,(long long)0x3cdfcf0bfbbe8450ULL,(long long)0x59c7d356a66bb81eULL,(long long)0x561ff1fd4ac429f6ULL,-52,-242,93,(long long)0x92a4c42ac331a933ULL,(long long)0x2875d27868cc270cULL,(long long)0x595298a3e0e1f364ULL,-187,32,(long long)0xaa79393af50342f4ULL,99,(long long)0x1ae3a33e51b30180ULL,(long long)0x2b3af1c5bccdde0eULL,(long long)0xad69a0f8983700d0ULL,(long long)0x4d624890b601197eULL,-169,(long long)0x8e9b7b72aa03fb01ULL,(long long)0xdf649587090ea5fULL,-124,(long long)0x71bef250a663cb39ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_mul_i4(v3, v0);
  v0 = ap_add_i4(v0, v3);
  v3 = ap_xor_i32(v0, v1);
  v1 = ap_add_u32(v2, v3);
  v3 = ap_and_u16(v1, v0);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_and_i8(v1, v0);
  v2 = ap_add_u4(v3, v3);
  v3 = ap_or_i16(v1, v1);
  v2 = ap_nand_u8(v0, v2);
  v2 = ap_nand_u32(v0, v2);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v10 = ap_vreduce_max_vi4(v10);
  v6 = ap_vcast_vi32_from_vu32(v7);
  for (int i2 = 0; i2 < 16; i2++) {
    v0 = ap_ld_u8((char *)G + ((v5 & 7) * 8 + 0));
    v10 = ap_vcast_vu32_from_vi32(v9);
    v23 = ap_shl_i16(v12, (v0) & 7);
    v10 = ap_or_u8(v4, v18);
    v14 = ap_add_u64(v11, v21);
  }
  v10 = ap_addi_u8(v5, 65535);
  for (int i8 = 0; i8 < nlim; i8++) {
    v14 = ap_vcast_vi16_from_vu16(v20);
    v9 = (ap_word)((unsigned long long)(v6) * (unsigned long long)(v0) + 32768ULL);
    v6 = ap_dot_acc_vu32(v17, v0, v11);
    v16 = ap_shl_i8(v21, (v22) & 7);
    ap_st_i64((char *)G + ((v10 & 7) * 8 + 0), v11);
    v18 = ap_slice(v12, 21, 14);
    v8 = ap_vsub_rep_vu8(v17, v17);
    v7 = ap_sub_u4(v22, v22);
    v5 = ap_ld_i64((char *)G + ((v21 & 15) * 8 + 0));
  }
  v7 = ap_vadd_rep_vi32(v0, v2);
  v22 = ap_sub_i4(v10, v12);
  v0 = ap_div_i64(v23, ((v11) & 7) | 1);
  v1 = ap_vcast_vu8_from_vi8(v6);
  v16 = ap_vsub_vu16(v10, v4);
  for (int i22 = 0; i22 < nloop; i22++) {
    v19 = ap_sub_i16(v7, v13);
    v8 = ap_ld_u8((char *)G + ((v9 & 15) * 8 + 7));
    v18 = ap_xor_u4(v6, v11);
    v16 = ap_abs_vi4(v18);
    v13 = ap_ld_be64((char *)G + (((v15 & 7) * 8) + 0));
    v12 = ap_and_i16(v8, v4);
    v1 = ap_dot_acc_vu8(v19, v2, v8);
    v5 = ap_vmul_vi8(v5, v7);
  }
  v0 = ap_xor_u32(v2, v2);
  v16 = ap_slice(v6, 37, 26);
  v0 = ap_or_i4(v17, v13);
  { long long ix = 120; for (int j = 0; j < 5; j++) { v10 = ap_mul_i64(v5, ap_ldpi_i64((char *)G, &ix, -3)); v1 = ap_xor_i64(v12, j); } }
  v9 = ap_slice(v5, 31, 22);
  v3 = ap_or_u32(v6, v18);
  v18 = h1(v6, v3);
  { long long ix = 0; for (int j = 0; j < 30; j++) { v14 = ap_add_i64(v14, ap_ldpi_i8((char *)G, &ix, 2)); v17 = ap_xor_i64(v23, j); } }
  for (int i38 = 0; i38 < 16; i38++) {
    v4 = ap_nor_u64(v9, v15);
    v15 = ap_div_u64(v13, ((v19) & 7) | 1);
    v3 = ap_dot_vu32(v4, v8);
    v12 = ap_nor_u16(v10, v18);
  }
  v10 = ap_nor_i4(v22, v20);
  for (int i43 = 0; i43 < 8; i43++) {
    if ((v9 & 15) == 0) { v1 = ap_add_i64(v20, v6); } else { v11 = ap_xor_i64(v12, v18); }
    v5 = ap_slice(v5, 51, 6);
    v19 = ap_cmov_le_i32(v5, v22, v19);
    v16 = ap_cmov_gt_u8(v13, v15, v12);
    v15 = ap_add_i64(v21, v17);
    v0 = ap_nor_i64(v16, v18);
    v12 = ap_pack_64_32(v9, v2);
    q3 = ap_ld_u128((char *)G + (v22 & 3) * 16);
  }
  v19 = ap_cmov_ne_u32(v23, v13, v19);
  v14 = ap_xnor_u64(v5, v14);
  v13 = ap_nand_i8(v1, v7);
  v10 = ap_div_u64(v20, ((v10) & 7) | 1);
  v8 = ap_addi_i32(v6, 5);
  q3[0] = v20; v2 = ap_xor_i64(q1[1], v2);
  v3 = ap_vadd_rep_vi16(v3, v11);
  v5 = ap_vcast_vi16_from_vu16(v16);
  v18 = ap_or_u64(v7, v19);
  ap_st_i8((char *)G + ((v10 & 15) * 8 + 2), v22);
  { long long ix = 120; for (int j = 0; j < 3; j++) { v2 = ap_mul_i64(v17, ap_ldpi_i64((char *)G, &ix, -2)); v15 = ap_add_i32(v1, j); } }
  v8 = (ap_word)((unsigned long long)(v19) * (unsigned long long)(v18) + 1ULL);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
