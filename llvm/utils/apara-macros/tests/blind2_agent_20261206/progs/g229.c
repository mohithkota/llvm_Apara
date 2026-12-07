#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[34]; int nloop = 23, nlim = 34;
static const long long INIT[46] = {(long long)0xd3598c4f43fbafdaULL,-85,271,(long long)0x13b216384bb3162cULL,(long long)0xc053d668cdbb3d16ULL,-121,(long long)0xb90640aa13834302ULL,(long long)0xe0d7eabd41e32c3ULL,-283,(long long)0xc5bfeeac6d6d7b5cULL,-292,10,-68,(long long)0x5ff6444af0c4fe4cULL,187,-224,(long long)0x4ca54ad371b3679cULL,-95,226,81,98,(long long)0x82847c0789915febULL,(long long)0xfb4fa87af7960653ULL,247,(long long)0x40d045b7d1c28f30ULL,(long long)0x6b7aa7704c954fcaULL,(long long)0x64d2cfc36d3961e2ULL,-209,-123,(long long)0xf0bb9b64ce089f8fULL,(long long)0x45efe76a97d57440ULL,(long long)0xff2fe98eff8403efULL,(long long)0x1995d928247a5367ULL,211,-47,(long long)0xfbdff8afaad975aeULL,113,(long long)0x1846eb3a2c7d0252ULL,(long long)0xa6a40d47ef334bccULL,(long long)0x2df9df33f1073b44ULL,(long long)0xb2576dd5a209013aULL,(long long)0xad8fda462e408d1aULL,-218,(long long)0x239f068b0db6b166ULL,(long long)0xe2a5d1d1d5152917ULL,(long long)0xaf3eab849d327303ULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < nlim; i0++) {
    v1 = ap_ld_u64((char *)G + ((v29 & 3) * 8 + 0));
    v8 = ap_and_i8(v26, v12);
    v27 = ap_addi_u64(v0, 255);
    v18 = ap_mul_u64(v14, v23);
    v25 = ap_div_u4(v2, ((v22) & 7) | 1);
    v28 = ap_cmov_ge_u16(v4, v23, v22);
    v23 = ap_pack_64_32(v20, v16);
    v5 = ap_ld_i64((char *)G + ((v4 & 15) * 8 + 0));
    v15 = ap_addi_i4(v2, 5);
  }
  v3 = ap_dot_acc_vi32(v22, v29, v19);
  v28 = ap_dot_acc_vu8(v23, v14, v17);
  v5 = ap_ld_i64((char *)G + ((v20 & 3) * 8 + 0));
  { long long ix = 64; v19 = ap_xor_i64(v25, ap_ldpi_u8((char *)G, &ix, -2)); v15 = ap_add_i64(v18, ix); }
  v25 = ap_ld_u16((char *)G + ((v19 & 7) * 8 + 0));
  { long long ix = 0; for (int j = 0; j < 18; j++) { v5 = ap_mul_i64(v6, ap_ldpi_u16((char *)G, &ix, 3)); v4 = ap_xor_i64(v1, j); } }
  { long long ix = 124; for (int j = 0; j < 10; j++) { v16 = ap_sub_i64(v20, ap_ldpi_u32((char *)G, &ix, -3)); v22 = ap_add_i32(v17, j); } }
  v15 = ap_dot_vi32(v29, v6);
  v5 = ap_ld_be32((char *)G + (((v9 & 7) * 8) + 0));
  v8 = ap_vsub_rep_vi32(v14, v28);
  ap_st_i64((char *)G + ((v3 & 7) * 8 + 0), v25);
  for (int i20 = 0; i20 < nlim; i20++) {
    v19 = ap_vreduce_max_vi16(v2);
    v16 = ap_abs_vu16(v21);
    v18 = ap_vreduce_min_vu16(v6);
    ap_st_u16((char *)G + ((v13 & 15) * 8 + 4), v2);
    v9 = ap_xnor_i64(v17, v22);
    v17 = ap_div_u8(v11, ((v23) & 7) | 1);
    ;
  }
  v25 = ap_div_u16(v9, ((v17) & 7) | 1);
  for (int i27 = 0; i27 < nloop; i27++) {
    v2 = ap_shl_i32(v27, (v18) & 7);
    v27 = ap_vcast_vi32_from_vu32(v13);
    v6 = ap_xnor_i64(v17, v17);
    v26 = ap_nor_i4(v7, v29);
    if ((v5 & 15) == 1) { v20 = ap_add_i64(v10, v17); } else { v14 = ap_xor_i64(v20, v1); }
    v4 = ap_ld_u32((char *)G + ((v16 & 15) * 8 + 0));
    v13 = ap_add_i4(v19, v6);
    v28 = ap_cmov_lt_u8(v9, v23, v22);
  }
  v22 = ap_and_u32(v6, v4);
  v21 = ap_slice(v26, 18, 16);
  { long long ix = 0; for (int j = 0; j < 7; j++) { v3 = ap_add_i64(v19, ap_ldpi_i64((char *)G, &ix, 1)); v27 = ap_xor_i64(v17, j); } }
  { ap_u256 w = ap_ld_u256((char *)G + (v8 & 1) * 32); w[2] = v18; ap_st_u256((char *)G + (v2 & 1) * 32, w); v25 = ap_pack_64_16(w); }
  for (int i39 = 0; i39 < nloop; i39++) {
    q0 = ap_ld_u128((char *)G + (v15 & 3) * 16);
    v23 = ap_ld_be32((char *)G + (((v13 & 7) * 8) + 0));
    v5 = ap_vcast_vi32_from_vu32(v17);
    v29 = ap_shr_i64(v7, (v4) & 7);
  }
  v3 = ap_shl_u4(v6, (v2) & 7);
  v2 = ap_vsub_vu16(v16, v15);
  for (int i45 = 0; i45 < nlim; i45++) {
    v21 = ap_div_i8(v8, ((v10) & 7) | 1);
    v27 = ap_pack_64_32(v12, v29);
    v19 = ap_or_i64(v13, v0);
    q3 = ap_ld_u128((char *)G + (v14 & 3) * 16);
    v13 = ap_shr_u64(v18, (v26) & 7);
    v14 = ap_xnor_i16(v26, v8);
    v14 = v26 ^ ap_set(3, 43641);
  }
  for (int i52 = 0; i52 < nlim; i52++) {
    v16 = ap_nand_i64(v3, v11);
    v10 = ap_xor_u4(v23, v28);
    ap_st_u128((char *)G + (v16 & 3) * 16, q2);
    v19 = ap_xor_u8(v28, v22);
    v11 = ap_dot_acc_vi32(v7, v7, v2);
    v9 = ap_cmov_gt_i32(v10, v22, v25);
    v29 = ap_abs_vi8(v10);
    ap_st_u64((char *)G + ((v10 & 7) * 8 + 0), v24);
  }
  v29 = ap_shr_u4(v12, (v24) & 7);
  for (int i61 = 0; i61 < nloop; i61++) {
    v14 = ap_vreduce_min_vi32(v20);
    v25 = ap_vsub_rep_vu16(v25, v1);
    v3 = ap_vreduce_min_vu32(v5);
    v29 = (ap_word)((unsigned long long)(v19) * (unsigned long long)(v10) + 1ULL);
    v13 = ap_dot_acc_vi16(v1, v3, v21);
    ;
  }
  for (int i66 = 0; i66 < nloop; i66++) {
    ap_st_i8((char *)G + ((v6 & 7) * 8 + 4), v1);
    v29 = ap_vcast_vu16_from_vi16(v21);
    v21 = ap_shr_i32(v24, (v29) & 7);
    q1 = ap_ld_u128((char *)G + (v8 & 3) * 16);
    ap_st_u32((char *)G + ((v5 & 7) * 8 + 4), v15);
    v5 = ap_ld_u16((char *)G + ((v26 & 7) * 8 + 0));
    v29 = (ap_word)((unsigned long long)(v27) * (unsigned long long)(v18) + 65535ULL);
    v19 = ap_dot_vu16(v16, v17);
    v17 = ap_vmul_rep_vu16(v18, v10);
    v29 = ap_and_u4(v29, v0);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
