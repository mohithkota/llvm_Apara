#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[34]; int nloop = 23, nlim = 39;
static const long long INIT[46] = {(long long)0xfc30bf5d10f03f30ULL,(long long)0xf24753ad8bc30facULL,-169,98,-165,(long long)0x1ed4b6129319f0fULL,6,(long long)0x71a28370d1bad100ULL,(long long)0x75eef75a098b64aULL,-13,(long long)0x617ce6716a76bde2ULL,(long long)0x4d589763a485135cULL,(long long)0x47f3c5a5dc2578beULL,-156,231,(long long)0x76f3556c1170289dULL,(long long)0x88522210afaec68dULL,(long long)0x13f076a255958022ULL,(long long)0x36a311051b6bcf18ULL,-174,(long long)0xa96c298904c5f8d1ULL,(long long)0x81ea31058d692512ULL,(long long)0xda4d4111688e56a6ULL,-36,(long long)0x808ad83dec0f58a2ULL,(long long)0xaacddb0d874c31cfULL,(long long)0x266bd00a22b584c8ULL,(long long)0xd56957d29f89e32aULL,(long long)0x2eb01796369054adULL,(long long)0x3637f127f3416492ULL,(long long)0x8ab32fb83da344e7ULL,(long long)0x595f865774e24dffULL,(long long)0x540de2833567c3ddULL,(long long)0xb8296ddcd29ecc7ULL,10,(long long)0x7324d08adea0507fULL,(long long)0x19b6653c4422b5b5ULL,(long long)0x2790346c202ae8d5ULL,213,(long long)0x1f77de473cf96a9bULL,-172,(long long)0x234b070f45c0ace8ULL,(long long)0xac26f6f0769c3877ULL,(long long)0xf5731493207919eULL,(long long)0x718d0d97e169b398ULL,-60};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_and_i64(v2, v3);
  v1 = ap_xor_i64(v1, v2);
  v2 = ap_mul_u16(v1, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v9 = ap_add_i64(v7, v25);
  v25 = ap_cmov_ne_u32(v22, v22, v5);
  v10 = ap_div_u8(v16, ((v23) & 7) | 1);
  v16 = (ap_word)((unsigned long long)(v7) * (unsigned long long)(v15) + 305419896ULL);
  { long long ix = 0; for (int j = 0; j < 19; j++) { v27 = ap_mul_i64(v26, ap_ldpi_u8((char *)G, &ix, 2)); v22 = ap_add_i32(v26, j); } }
  v15 = (ap_word)((unsigned long long)(v14) * (unsigned long long)(v24) + 1ULL);
  v1 = ap_cmov_gt_u32(v10, v14, v14);
  { long long ix = 0; for (int j = 0; j < 5; j++) { v2 = ap_sub_i64(v22, ap_ldpi_i64((char *)G, &ix, 3)); v28 = ap_xor_i64(v14, j); } }
  v10 = ap_cmov_ne_u4(v14, v17, v6);
  v18 = ap_vreduce_min_vi8(v1);
  { long long ix = 0; for (int j = 0; j < 9; j++) { v29 = ap_mul_i64(v15, ap_ldpi_u8((char *)G, &ix, 1)); v14 = ap_add_i32(v8, j); } }
  v16 = ap_cmov_gt_u4(v0, v23, v14);
  v13 = (ap_word)((unsigned long long)(v8) * (unsigned long long)(v10) + 100ULL);
  v11 = ap_add_u4(v22, v5);
  v28 = ap_cmov_ne_i64(v10, v9, v5);
  v11 = ap_nand_i64(v19, v17);
  v24 = ap_vadd_rep_vu8(v0, v15);
  v22 = ap_cmov_ne_i16(v17, v23, v25);
  v22 = ap_vreduce_add_vu4(v0);
  { long long ix = 0; for (int j = 0; j < 24; j++) { v23 = ap_add_i64(v3, ap_ldpi_i32((char *)G, &ix, 1)); v14 = ap_add_i32(v19, j); } }
  { long long ix = 124; for (int j = 0; j < 26; j++) { v27 = ap_xor_i64(v18, ap_ldpi_i32((char *)G, &ix, -1)); v23 = ap_xor_i64(v18, j); } }
  v0 = ap_cmov_ne_i4(v24, v26, v4);
  v4 = (ap_word)((unsigned long long)(v0) * (unsigned long long)(v12) + 65535ULL);
  v0 = ap_abs_vu32(v17);
  v5 = ap_addi_u4(v6, -1);
  v0 = ap_pack_64_32(v15, v24);
  v5 = ap_ld_i8((char *)G + ((v7 & 3) * 8 + 7));
  v15 = (ap_word)((unsigned long long)(v16) * (unsigned long long)(v3) + 128ULL);
  for (int i28 = 0; i28 < nlim; i28++) {
    v0 = ap_addi_u8(v28, -305419896);
    v9 = ap_shr_i64(v29, (v3) & 7);
    v18 = (ap_word)((unsigned long long)(v21) * (unsigned long long)(v10) + 65535ULL);
    v21 = ap_cmov_gt_i4(v26, v17, v16);
    v23 = (ap_word)((unsigned long long)(v23) * (unsigned long long)(v1) + 127ULL);
    v1 = ap_vsub_vu32(v11, v3);
    v7 = ap_sub_u16(v26, v16);
    v5 = ap_cmov_ne_i32(v16, v10, v4);
    if ((v5 & 3) != 1) { v24 = ap_add_i64(v6, v24); } else { v8 = ap_xor_i64(v14, v0); }
    v22 = (ap_word)((unsigned long long)(v1) * (unsigned long long)(v18) + 305419896ULL);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
