#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[34]; int nloop = 10, nlim = 10;
static const long long INIT[46] = {-8,(long long)0x2ebab110ac876ad2ULL,(long long)0xb676d6952a0ae393ULL,(long long)0x51e0663e6b7b0930ULL,(long long)0x11744076485d5a10ULL,(long long)0x521a61cdd828a360ULL,(long long)0x227534b6d94c92edULL,(long long)0xa65d44237157d32cULL,(long long)0xbee95a4c19f16acfULL,-171,230,(long long)0x4baa2afd0a92287eULL,(long long)0xaaa1df73c3d3023cULL,(long long)0x3e19aacb6476aa9fULL,286,(long long)0x19bc03d61797893ULL,(long long)0x4649cf9d18582c6bULL,171,(long long)0xf4923635e435ce86ULL,(long long)0x4c555164363e1eedULL,(long long)0x3afb300a2063341aULL,-256,162,25,(long long)0xbf2eaad3ef6c33a2ULL,-271,(long long)0xcc0a88c2ea4f3934ULL,(long long)0x1153c7746745907eULL,(long long)0xa5332f6d3970af5ULL,(long long)0xffa09950c1cbfa49ULL,(long long)0x47ca9ae709e2cd02ULL,-26,-8,(long long)0x71d29f484202457cULL,(long long)0x95b217e2bc3b3dddULL,120,(long long)0xf574f0b3f7c4858fULL,(long long)0xd803c49f828ef628ULL,(long long)0xebfd6bc6297483edULL,(long long)0x836071bf70b37c2fULL,-64,(long long)0x3c268083bf12a255ULL,256,242,(long long)0xc622c9f580de41fdULL,(long long)0x52bebba3ba5d0600ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_sub_i64(v2, v1);
  v3 = ap_sub_i4(v0, v0);
  v1 = ap_sub_i32(v0, v0);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_add_i32(v0, v1);
  v1 = ap_mul_u32(v0, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v24 = ap_cmov_eq_i32(v2, v20, v25);
  v17 = ap_cmov_gt_i4(v1, v3, v17);
  { long long ix = 127; for (int j = 0; j < 20; j++) { v13 = ap_add_i64(v8, ap_ldpi_u8((char *)G, &ix, -3)); v7 = ap_add_i32(v7, j); } }
  v23 = ap_pack_64_32(v5, v28);
  v11 = ap_vmul_rep_vi16(v8, v29);
  v7 = (ap_word)((unsigned long long)(v23) * (unsigned long long)(v26) + 65535ULL);
  { long long ix = 0; for (int j = 0; j < 10; j++) { v26 = ap_sub_i64(v29, ap_ldpi_i32((char *)G, &ix, 3)); v20 = ap_add_i32(v27, j); } }
  v8 = ap_vreduce_mul_vi32(v11);
  { long long ix = 124; for (int j = 0; j < 6; j++) { v4 = ap_add_i64(v13, ap_ldpi_u32((char *)G, &ix, -3)); v6 = ap_xor_i64(v14, j); } }
  v20 = ap_nor_i8(v6, v27);
  v16 = ap_addi_i64(v25, 305419896);
  for (int i11 = 0; i11 < nlim; i11++) {
    v24 = ap_ld_i8((char *)G + ((v5 & 15) * 8 + 0));
    ap_st_i64((char *)G + ((v8 & 3) * 8 + 0), v9);
    v4 = ap_sub_i64(v8, v10);
    v13 = ap_shl_u16(v17, (v7) & 7);
    v7 = ap_pack_64_32(v17, v5);
    v6 = ap_addi_i16(v17, 100);
    ;
  }
  v7 = ap_ld_i16((char *)G + ((v20 & 3) * 8 + 0));
  for (int i18 = 0; i18 < nloop; i18++) {
    v9 = (ap_word)((unsigned long long)(v12) * (unsigned long long)(v24) + 100ULL);
    v11 = ap_vsub_vu16(v19, v15);
    v21 = ap_ld_u64((char *)G + ((v13 & 3) * 8 + 0));
    if ((v3 & 1) == 1) { v23 = ap_add_i64(v0, v29); } else { v1 = ap_xor_i64(v13, v7); }
    v11 = ap_vadd_vu8(v20, v15);
    q1 = ap_ld_u128((char *)G + (v11 & 3) * 16);
    ap_st_u16((char *)G + ((v23 & 7) * 8 + 4), v6);
  }
  v15 = ap_cmov_eq_u4(v19, v8, v0);
  v1 = ap_addi_i16(v8, 65535);
  v2 = ap_slice(v19, 54, 53);
  for (int i28 = 0; i28 < nloop; i28++) {
    v24 = ap_slice(v12, 63, 62);
    v25 = ap_mul_u64(v13, v16);
    v27 = ap_vadd_vi16(v23, v12);
    q3 = ap_ld_u128((char *)G + (v15 & 3) * 16);
    v2 = ap_or_i16(v10, v22);
    v3 = ap_sub_i16(v13, v27);
    v27 = ap_sub_i4(v4, v13);
    v9 = v17 ^ ap_set(5, 31885);
  }
  v28 = ap_ld_i32((char *)G + ((v17 & 15) * 8 + 0));
  { ap_u256 w = ap_ld_u256((char *)G + (v29 & 1) * 32); w[3] = v16; ap_st_u256((char *)G + (v1 & 1) * 32, w); v29 = ap_pack_64_16(w); }
  for (int i38 = 0; i38 < nloop; i38++) {
    v4 = ap_abs_vu4(v7);
    v17 = ap_vreduce_max_vu4(v21);
    v5 = ap_vmul_rep_vi16(v22, v0);
    { ap_u256 w = ap_ld_u256((char *)G + (v13 & 1) * 32); w[2] = v27; ap_st_u256((char *)G + (v5 & 1) * 32, w); v4 = ap_pack_64_16(w); }
    ;
  }
  for (int i42 = 0; i42 < nloop; i42++) {
    v18 = ap_mul_i16(v10, v23);
    v20 = v23 ^ ap_set(7, 2915);
    v12 = ap_shl_u16(v0, (v23) & 7);
    v7 = ap_mul_i8(v8, v0);
    v21 = (ap_word)((unsigned long long)(v4) * (unsigned long long)(v23) + 1ULL);
    v27 = ap_mul_i32(v20, v19);
    if ((v19 & 1) == 1) { v22 = ap_add_i64(v26, v19); } else { v29 = ap_xor_i64(v26, v13); }
    v8 = v0 ^ ap_set(4, 55568);
    v11 = ap_vreduce_add_vi4(v9);
  }
  for (int i51 = 0; i51 < nloop; i51++) {
    v22 = ap_cmov_gt_i16(v1, v28, v19);
    v21 = ap_addi_u32(v24, 100);
    v0 = ap_xnor_u64(v8, v16);
    v20 = ap_ld_be64((char *)G + (((v5 & 7) * 8) + 0));
    v8 = ap_vreduce_max_vu8(v15);
    v24 = ap_vsub_vi16(v21, v17);
  }
  for (int i57 = 0; i57 < nlim; i57++) {
    ap_st_i32((char *)G + ((v25 & 3) * 8 + 0), v15);
    v3 = ap_nor_u64(v8, v16);
    if ((v1 & 15) == 0) { v9 = ap_add_i64(v15, v21); } else { v0 = ap_xor_i64(v9, v28); }
    v15 = ap_addi_i16(v5, 255);
  }
  for (int i61 = 0; i61 < 8; i61++) {
    v5 = ap_xor_u64(v0, v25);
    v22 = ap_pack_64_32(v1, v23);
    v7 = ap_and_i4(v17, v25);
    v10 = ap_cmov_lt_i4(v16, v6, v20);
    v26 = ap_cmov_ne_i4(v12, v10, v18);
    v0 = ap_or_i64(v11, v6);
    if ((v18 & 3) != 0) { v1 = ap_add_i64(v2, v2); } else { v5 = ap_xor_i64(v12, v12); }
    v6 = ap_dot_vu16(v21, v0);
    v14 = ap_vsub_vi16(v26, v16);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
