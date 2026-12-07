#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[34]; int nloop = 16, nlim = 19;
static const long long INIT[46] = {(long long)0x82e7beefae8a9952ULL,(long long)0xf97a0e58c8188b08ULL,(long long)0x52f738966059dc52ULL,-85,(long long)0x4ab719acea176e52ULL,256,(long long)0x172087814fb736c5ULL,(long long)0xeea085ff77180187ULL,(long long)0xa04cbea6682b0b4dULL,(long long)0x270518004d250999ULL,(long long)0xcaab58c6b2113e47ULL,-28,-53,104,147,(long long)0xf5c4943171bccc98ULL,(long long)0x346ad7c126ce1fedULL,(long long)0x3fc071cd135d500cULL,287,-244,(long long)0x9923e70d47219c2eULL,(long long)0x188e83d12b96508cULL,-167,(long long)0x4949ca569d53b75aULL,(long long)0x8e8c5b3469d6f122ULL,(long long)0x5e6b40ae5f53ad63ULL,(long long)0x65826f51d44b3e11ULL,(long long)0xc8432bdc96873a8fULL,(long long)0xbf317a643b8a8314ULL,269,(long long)0xe635a5faafeffac4ULL,-203,(long long)0x644d5493d772028cULL,244,24,-298,(long long)0x5a721eda3d9829e4ULL,(long long)0x5694d8d909d5fbe5ULL,(long long)0x882b5ffa82478be6ULL,(long long)0x53179a1b4fc914a3ULL,(long long)0x61503a01893181e7ULL,(long long)0x554424b462d461e4ULL,-296,(long long)0x52dea5b549fcedadULL,(long long)0xd8b45b23a76c858fULL,-280};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_and_i64(v0, v0);
  v0 = ap_nor_i32(v3, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v28 = ap_cmov_ge_u32(v11, v21, v20);
  for (int i1 = 0; i1 < 12; i1++) {
    v25 = ap_cmov_eq_u4(v22, v4, v19);
    v5 = ap_nand_u16(v6, v11);
    v8 = ap_vreduce_max_vi4(v29);
    v14 = ap_cmov_ne_u32(v8, v19, v11);
    v18 = ap_ld_be64((char *)G + (((v2 & 7) * 8) + 0));
    v21 = ap_cmov_lt_u4(v23, v6, v16);
    v29 = ap_vadd_vu8(v26, v16);
    ;
  }
  { long long ix = 126; for (int j = 0; j < 20; j++) { v5 = ap_mul_i64(v7, ap_ldpi_i16((char *)G, &ix, -3)); v10 = ap_add_i32(v24, j); } }
  for (int i9 = 0; i9 < nlim; i9++) {
    v9 = ap_cmov_lt_u16(v14, v5, v22);
    v3 = ap_vmul_vi32(v7, v1);
    v18 = (ap_word)((unsigned long long)(v27) * (unsigned long long)(v10) + 100ULL);
    v0 = ap_sub_i8(v23, v19);
    v11 = ap_vmul_rep_vi32(v23, v5);
    v5 = ap_vadd_rep_vi16(v21, v26);
    v19 = ap_nor_u32(v23, v16);
    v29 = ap_ld_i16((char *)G + ((v14 & 3) * 8 + 6));
    v23 = ap_cmov_le_i4(v27, v5, v0);
    v4 = ap_div_i32(v18, ((v24) & 7) | 1);
    ;
  }
  for (int i19 = 0; i19 < nlim; i19++) {
    v2 = ap_cmov_eq_i64(v5, v10, v8);
    v6 = ap_abs_vu16(v29);
    v5 = ap_ld_be32((char *)G + (((v19 & 7) * 8) + 0));
    v23 = ap_vsub_vi8(v0, v2);
    v23 = ap_nand_u8(v11, v15);
    v23 = ap_cmov_gt_i16(v12, v2, v10);
    v10 = (ap_word)((unsigned long long)(v21) * (unsigned long long)(v8) + 1ULL);
    v5 = ap_cmov_ne_i4(v8, v14, v23);
    v25 = ap_vadd_vu16(v10, v7);
  }
  v5 = ap_cmov_gt_i8(v8, v12, v1);
  v17 = ap_vreduce_add_vi8(v18);
  { long long ix = 0; for (int j = 0; j < 11; j++) { v12 = ap_add_i64(v9, ap_ldpi_u8((char *)G, &ix, 2)); v27 = ap_xor_i64(v26, j); } }
  { long long ix = 127; for (int j = 0; j < 9; j++) { v19 = ap_add_i64(v27, ap_ldpi_u8((char *)G, &ix, -3)); v23 = ap_xor_i64(v22, j); } }
  { long long ix = 126; for (int j = 0; j < 15; j++) { v19 = ap_sub_i64(v20, ap_ldpi_i16((char *)G, &ix, -2)); v8 = ap_xor_i64(v20, j); } }
  v15 = ap_shl_u16(v9, (v2) & 7);
  v20 = v4 ^ ap_set(1, 30575);
  v27 = ap_vreduce_min_vu4(v5);
  v4 = ap_vmul_rep_vu32(v12, v14);
  v26 = ap_ld_u64((char *)G + ((v27 & 3) * 8 + 0));
  v29 = ap_or_u32(v24, v3);
  v13 = ap_xnor_u16(v25, v2);
  v18 = ap_xnor_i8(v21, v9);
  for (int i41 = 0; i41 < nloop; i41++) {
    v27 = (ap_word)((unsigned long long)(v6) * (unsigned long long)(v20) + 100ULL);
    v28 = (ap_word)((unsigned long long)(v25) * (unsigned long long)(v25) + 305419896ULL);
    v16 = ap_nand_u8(v2, v19);
    v14 = ap_nand_u4(v24, v15);
    v17 = ap_cmov_lt_i64(v29, v13, v8);
    v12 = ap_pack_64_32(v4, v20);
    v12 = ap_vsub_vi16(v27, v2);
    v1 = (ap_word)((unsigned long long)(v11) * (unsigned long long)(v2) + 1ULL);
    v20 = ap_cmov_ge_u32(v21, v11, v21);
    v16 = (ap_word)((unsigned long long)(v26) * (unsigned long long)(v22) + 127ULL);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
