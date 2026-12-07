#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[34]; int nloop = 15, nlim = 0;
static volatile const long long INIT[46] = {(long long)0x920a9cfcc4b0bf71ULL,(long long)0xd98d572429ee0bd0ULL,(long long)0xe3a9e9c2c0507cabULL,(long long)0x6560d8c2a8c4d4ddULL,(long long)0xd8c746e92b45b34cULL,(long long)0xd4856e4162ef33d2ULL,(long long)0xdf33dcb1e1916433ULL,-68,-113,238,-238,-181,(long long)0xc3e967c9b9c0833aULL,-110,101,216,(long long)0xa053d2f3a16f51adULL,(long long)0x83f807cd9ead3c45ULL,(long long)0xf6a99e9649e29e94ULL,235,-173,(long long)0x4a69df4d5b9da500ULL,278,(long long)0x8d5a0b231c44939bULL,(long long)0x64091ad5c86a47baULL,295,261,(long long)0x9c1391560ea62bf3ULL,27,135,(long long)0x815535c295756130ULL,-267,(long long)0x13955361a28d5765ULL,(long long)0x4e863792fa02cad0ULL,(long long)0xa6a6fe783def9115ULL,123,(long long)0xcbd32538dd09c61dULL,(long long)0x7dfc400f1bcf59b9ULL,146,48,(long long)0xb2aa23dc2e6ba67ULL,(long long)0x3c3cf83937f2c0beULL,72,(long long)0xff3ab71efea30ab1ULL,(long long)0x9e15bf16eda7cc1bULL,-16};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_nand_u32(v3, v0);
  v1 = ap_and_u64(v0, v3);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v10 = ap_shl_i32(v20, (v12) & 7);
  v29 = ap_ld_i64((char *)G + ((v7 & 7) * 8 + 0));
  { long long ix = 120; for (int j = 0; j < 5; j++) { v1 = ap_add_i64(v17, ap_ldpi_i64((char *)G, &ix, -3)); v2 = ap_xor_i64(v23, j); } }
  v10 = ap_pack_64_32(v24, v26);
  v0 = ap_vreduce_max_vu32(v20);
  v23 = ap_div_u16(v5, ((v5) & 7) | 1);
  v6 = ap_add_u4(v12, v28);
  v17 = ap_nor_i8(v14, v23);
  v19 = ap_ld_i16((char *)G + ((v1 & 15) * 8 + 4));
  v18 = ap_cmov_le_u16(v20, v3, v28);
  v3 = ap_pack_64_32(v29, v16);
  v0 = ap_cmov_ne_i8(v15, v15, v13);
  v14 = ap_addi_u32(v10, 1);
  v22 = ap_xnor_i64(v6, v12);
  v15 = ap_shr_i32(v8, (v18) & 7);
  v2 = ap_vreduce_min_vu16(v26);
  v25 = ap_addi_i64(v24, 65535);
  v22 = ap_vmul_vu8(v13, v23);
  v28 = ap_cmov_le_u4(v1, v2, v15);
  for (int i19 = 0; i19 < nlim; i19++) {
    v8 = ap_ld_u64((char *)G + ((v29 & 3) * 8 + 0));
    v17 = ap_shl_i8(v8, (v5) & 7);
    q1[1] = v22; v19 = ap_xor_i64(q0[0], v16);
    v29 = ap_sub_i4(v14, v1);
    ap_st_u16((char *)G + ((v14 & 7) * 8 + 0), v9);
    ;
  }
  v14 = ap_add_u32(v22, v14);
  for (int i25 = 0; i25 < nlim; i25++) {
    ap_st_u64((char *)G + ((v5 & 7) * 8 + 0), v15);
    v18 = ap_shr_u64(v23, (v6) & 7);
    v15 = ap_ld_u16((char *)G + ((v23 & 15) * 8 + 0));
    v5 = ap_shr_u64(v5, (v25) & 7);
    v10 = ap_mul_u8(v3, v3);
    ap_st_u32((char *)G + ((v5 & 15) * 8 + 4), v12);
    v25 = ap_div_i32(v26, ((v22) & 7) | 1);
    v16 = ap_cmov_lt_i16(v25, v6, v3);
    v22 = (ap_word)((unsigned long long)(v16) * (unsigned long long)(v25) + 1ULL);
  }
  ap_st_i16((char *)G + ((v2 & 7) * 8 + 0), v18);
  { long long ix = 126; for (int j = 0; j < 23; j++) { v14 = ap_add_i64(v26, ap_ldpi_i16((char *)G, &ix, -1)); v21 = ap_xor_i64(v24, j); } }
  v20 = ap_xnor_u32(v8, v25);
  for (int i37 = 0; i37 < nloop; i37++) {
    v6 = ap_div_i4(v14, ((v14) & 7) | 1);
    q3 = ap_ld_u128((char *)G + (v26 & 3) * 16);
    ap_st_i64((char *)G + ((v10 & 15) * 8 + 0), v19);
    v17 = ap_slice(v13, 0, 0);
    v21 = ap_slice(v1, 3, 3);
    ;
  }
  v21 = ap_dot_vi4(v26, v10);
  q2 = ap_ld_u128((char *)G + (v21 & 3) * 16);
  v5 = ap_cmov_gt_u32(v9, v7, v23);
  v2 = (ap_word)((unsigned long long)(v21) * (unsigned long long)(v16) + 100ULL);
  for (int i46 = 0; i46 < 12; i46++) {
    ap_st_u32((char *)G + ((v27 & 3) * 8 + 4), v13);
    v6 = ap_addi_u64(v1, -100);
    v21 = ap_dot_vi32(v16, v22);
    v19 = (ap_word)((unsigned long long)(v4) * (unsigned long long)(v7) + 0ULL);
    v4 = ap_vadd_vi16(v10, v5);
  }
  v23 = ap_addi_i64(v2, 100);
  v4 = ap_mul_i32(v24, v27);
  if ((v20 & 7) == 0) { v13 = ap_add_i64(v20, v7); } else { v6 = ap_xor_i64(v24, v24); }
  v13 = ap_ld_u8((char *)G + ((v9 & 15) * 8 + 1));
  v7 = ap_ld_u32((char *)G + ((v0 & 15) * 8 + 4));
  for (int i56 = 0; i56 < nlim; i56++) {
    v17 = ap_vreduce_min_vu32(v14);
    v17 = ap_shr_u4(v6, (v9) & 7);
    v4 = ap_addi_u4(v6, 128);
    v5 = ap_ld_u32((char *)G + ((v9 & 7) * 8 + 0));
    v27 = ap_div_u8(v4, ((v5) & 7) | 1);
    v29 = ap_ld_be64((char *)G + (((v9 & 7) * 8) + 0));
    v24 = ap_ld_i64((char *)G + ((v11 & 7) * 8 + 0));
    v22 = ap_or_i8(v12, v5);
  }
  v13 = ap_vreduce_max_vi16(v29);
  v10 = ap_shl_i32(v26, (v27) & 7);
  v9 = ap_sub_u4(v9, v18);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
