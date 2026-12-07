#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[34]; int nloop = 29, nlim = 16;
static const long long INIT[46] = {(long long)0x6ac5586f2aa13efcULL,226,(long long)0xd3696c43257c8a23ULL,44,(long long)0x652c954bfbebcb02ULL,-262,37,205,-111,(long long)0x2026c73061a29837ULL,240,-15,183,(long long)0x1ac10b69ceee4d0fULL,(long long)0xdfa1ce7df9c704ebULL,(long long)0x5d1f5ba90aac4fcdULL,(long long)0xab3f80e8ca3498ceULL,-188,91,286,(long long)0xaa8dd0d04272f682ULL,(long long)0x94c8a0ef812145c6ULL,163,(long long)0x17c2d9de2317afb7ULL,(long long)0x15c60e78c6b69783ULL,(long long)0xa0d97482d751a4fbULL,(long long)0xc76330a13cf33ea9ULL,(long long)0x255cdc60b56bcd2bULL,(long long)0xf742d6a5a120a25cULL,21,(long long)0x89755ddfe4cfd1fdULL,(long long)0xcb30fff5c666249aULL,(long long)0x22e8083fb591d36fULL,224,50,(long long)0x6278123a0581d1d7ULL,250,(long long)0x64e4fd77de7d172bULL,(long long)0x5c2e1df923dea7f1ULL,(long long)0x8356c474ef51a71bULL,(long long)0x9147de508b84e846ULL,74,-201,(long long)0xb7227b7eacd286a7ULL,-47,(long long)0x4d3f58e82958a201ULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v14 = ap_xnor_u32(v18, v17);
  v14 = ap_cmov_ne_u32(v14, v25, v13);
  v16 = ap_ld_i64((char *)G + ((v1 & 15) * 8 + 0));
  v14 = ap_cmov_le_i16(v3, v5, v23);
  v14 = ap_addi_u4(v29, -32768);
  v29 = ap_dot_vi4(v22, v11);
  for (int i6 = 0; i6 < nlim; i6++) {
    v5 = v12 ^ ap_set(0, 35399);
    v25 = ap_or_u16(v16, v23);
    v6 = ap_vcast_vi8_from_vu8(v26);
    v16 = (ap_word)((unsigned long long)(v15) * (unsigned long long)(v0) + 32767ULL);
    v22 = ap_nand_u32(v7, v10);
    v1 = ap_shr_u16(v8, (v8) & 7);
    v12 = ap_ld_be64((char *)G + (((v7 & 7) * 8) + 0));
    v0 = ap_ld_be32((char *)G + (((v8 & 7) * 8) + 0));
  }
  v18 = ap_vmul_vi8(v13, v14);
  v3 = ap_dot_acc_vu8(v11, v14, v18);
  for (int i16 = 0; i16 < 16; i16++) {
    v1 = ap_slice(v5, 2, 0);
    v28 = ap_dot_vi16(v12, v1);
    if ((v13 & 3) == 1) { v21 = ap_add_i64(v23, v17); } else { v25 = ap_xor_i64(v27, v17); }
    v12 = ap_ld_be32((char *)G + (((v19 & 7) * 8) + 0));
    v17 = ap_vmul_vi16(v23, v19);
    ;
  }
  { long long ix = 127; for (int j = 0; j < 8; j++) { v3 = ap_sub_i64(v9, ap_ldpi_i8((char *)G, &ix, -3)); v5 = ap_xor_i64(v13, j); } }
  v10 = ap_div_i16(v3, ((v0) & 7) | 1);
  { long long ix = 126; for (int j = 0; j < 14; j++) { v27 = ap_sub_i64(v7, ap_ldpi_i16((char *)G, &ix, -1)); v9 = ap_add_i32(v27, j); } }
  v25 = ap_or_u8(v11, v4);
  v23 = ap_or_i16(v10, v7);
  { long long ix = 0; for (int j = 0; j < 14; j++) { v28 = ap_xor_i64(v2, ap_ldpi_i32((char *)G, &ix, 2)); v2 = ap_xor_i64(v20, j); } }
  q2 = ap_ld_u128((char *)G + (v9 & 3) * 16);
  for (int i28 = 0; i28 < nloop; i28++) {
    v14 = ap_abs_vi32(v25);
    if ((v2 & 3) != 1) { v5 = ap_add_i64(v0, v23); } else { v25 = ap_xor_i64(v12, v6); }
    v7 = ap_nor_i64(v22, v21);
    v13 = ap_cmov_ge_u32(v28, v7, v16);
    v3 = ap_dot_acc_vu16(v0, v25, v11);
    v29 = ap_ld_be32((char *)G + (((v5 & 7) * 8) + 0));
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
