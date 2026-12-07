#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[34]; int nloop = 23, nlim = 10;
static const long long INIT[46] = {(long long)0x58b998fb5972b217ULL,(long long)0x237c8af5d0f2fd23ULL,(long long)0xbc9f511d3964151bULL,(long long)0xe8f985d21c336e50ULL,101,(long long)0x4c05d506f39e7ac8ULL,273,(long long)0xe7b0019b79b4dc9fULL,(long long)0x6e0bb79db76fe5aULL,-185,(long long)0x5f76e29d56adc070ULL,285,(long long)0x3e2f356dffefe390ULL,(long long)0xdf1752b01789849fULL,(long long)0xdfd353abf02424d1ULL,-256,263,(long long)0x7850735b617837dULL,35,(long long)0xaaae7834a0e64201ULL,(long long)0x2081bccbede8b0afULL,186,-136,(long long)0xa49d1238c68b7140ULL,140,-298,(long long)0x7fc6e168ecd5971dULL,-232,-95,(long long)0x584b49eccce27f5dULL,(long long)0xbf8f01c17b231b8fULL,-57,77,(long long)0x38a762b34fe5e8c4ULL,(long long)0xc0d5010f6400d216ULL,(long long)0x67eadbdec8bafe76ULL,-31,1,214,(long long)0xee28140ebf3fe1e0ULL,-290,(long long)0xef3aecf377dae16eULL,128,(long long)0x53b73e21273697cfULL,272,32};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_nor_u16(v0, v1);
  v1 = ap_or_i4(v1, v1);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  ap_st_u8((char *)G + ((v16 & 15) * 8 + 4), v16);
  v1 = ap_and_i4(v28, v26);
  v19 = ap_ld_be64((char *)G + (((v24 & 7) * 8) + 0));
  for (int i3 = 0; i3 < 8; i3++) {
    v27 = (ap_word)((unsigned long long)(v2) * (unsigned long long)(v6) + 5ULL);
    v26 = ap_cmov_ge_i64(v27, v5, v25);
    v29 = ap_shr_u16(v14, (v10) & 7);
    v9 = ap_div_i4(v9, ((v9) & 7) | 1);
  }
  v4 = ap_vmul_vi8(v18, v11);
  { long long ix = 0; for (int j = 0; j < 26; j++) { v2 = ap_mul_i64(v6, ap_ldpi_u32((char *)G, &ix, 1)); v21 = ap_add_i32(v9, j); } }
  q2[1] = v12; v23 = ap_xor_i64(q3[1], v5);
  ap_st_u128((char *)G + (v18 & 3) * 16, q3);
  v23 = ap_vreduce_min_vu32(v17);
  v23 = ap_xnor_i64(v17, v25);
  { long long ix = 0; for (int j = 0; j < 10; j++) { v6 = ap_mul_i64(v29, ap_ldpi_u8((char *)G, &ix, 1)); v13 = ap_add_i32(v24, j); } }
  for (int i14 = 0; i14 < nlim; i14++) {
    v28 = ap_vsub_vu32(v27, v26);
    v1 = (ap_word)((unsigned long long)(v11) * (unsigned long long)(v15) + 32767ULL);
    { long long ix = 120; v25 = ap_xor_i64(v26, ap_ldpi_u16((char *)G, &ix, -1)); v16 = ap_add_i64(v1, ix); }
    v10 = ap_dot_acc_vi8(v9, v8, v4);
    v8 = ap_shr_u32(v5, (v14) & 7);
    ap_st_i64((char *)G + ((v13 & 7) * 8 + 0), v12);
  }
  for (int i20 = 0; i20 < nlim; i20++) {
    v7 = ap_ld_u32((char *)G + ((v9 & 3) * 8 + 0));
    v9 = ap_xnor_u4(v26, v18);
    v25 = ap_nor_i64(v19, v8);
    v10 = ap_addi_u8(v26, 128);
    v27 = ap_nor_u4(v6, v28);
    ap_st_u128((char *)G + (v14 & 3) * 16, q1);
    v16 = ap_cmov_le_u8(v23, v18, v23);
    ;
  }
  v18 = ap_slice(v27, 0, 0);
  { long long ix = 120; for (int j = 0; j < 15; j++) { v4 = ap_add_i64(v17, ap_ldpi_i64((char *)G, &ix, -1)); v6 = ap_add_i32(v22, j); } }
  { long long ix = 0; for (int j = 0; j < 7; j++) { v24 = ap_xor_i64(v14, ap_ldpi_i16((char *)G, &ix, 3)); v13 = ap_xor_i64(v1, j); } }
  for (int i30 = 0; i30 < nloop; i30++) {
    v28 = ap_dot_vi32(v29, v15);
    v24 = ap_ld_i16((char *)G + ((v19 & 15) * 8 + 0));
    v7 = ap_dot_acc_vi16(v7, v9, v27);
    v16 = ap_nand_u4(v20, v0);
    ap_st_i64((char *)G + ((v21 & 7) * 8 + 0), v10);
    if ((v9 & 3) == 0) { v0 = ap_add_i64(v20, v15); } else { v29 = ap_xor_i64(v23, v15); }
    v23 = ap_ld_be64((char *)G + (((v8 & 7) * 8) + 0));
    v20 = ap_shl_u64(v22, (v20) & 7);
    v23 = ap_vcast_vu8_from_vi8(v26);
    v24 = ap_cmov_le_i4(v5, v21, v25);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
