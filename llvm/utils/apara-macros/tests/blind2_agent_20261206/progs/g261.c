#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[28]; int nloop = 20, nlim = 2;
static const long long INIT[40] = {(long long)0x97eb9875b0114d8eULL,(long long)0xc43dfee42f91a238ULL,106,(long long)0x3ff9a0773d1ba29aULL,(long long)0x6f3102a042dafab8ULL,(long long)0x483f01a814096785ULL,(long long)0x6ad560cb091c656ULL,(long long)0x26c54797fbef36adULL,260,179,(long long)0x8db6c161908dd66fULL,163,(long long)0xb947433ee1725b27ULL,(long long)0x58e4c809293a1c22ULL,(long long)0xf015db39279efbd6ULL,41,-70,(long long)0xefa9a9cabd189426ULL,111,(long long)0xa26887eb13577456ULL,(long long)0xff28c32bce5c79d9ULL,-53,(long long)0x60291970969553e5ULL,-126,-58,(long long)0x30f1b16349c594b8ULL,-293,(long long)0xaffce688bc4ee6eaULL,(long long)0xd2254f77db921458ULL,(long long)0x30a7dff1deb5c1fcULL,-131,(long long)0xb8f539a080ca0325ULL,(long long)0x3334d0a902ff682fULL,(long long)0xb626ee9d0329fafULL,288,(long long)0xcfd9a80782317104ULL,91,(long long)0x65ad3368bf42548bULL,275,(long long)0xe1279d0f56cc0af8ULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v5 = ap_add_u64(v11, v15);
  ap_st_i32((char *)G + ((v14 & 3) * 8 + 4), v16);
  for (int i2 = 0; i2 < 8; i2++) {
    v5 = ap_dot_acc_vi16(v9, v20, v22);
    v14 = ap_ld_be64((char *)G + (((v4 & 7) * 8) + 0));
    v16 = ap_shl_u16(v23, (v13) & 7);
    v22 = ap_ld_u64((char *)G + ((v11 & 15) * 8 + 0));
    v8 = ap_addi_i8(v20, 100);
    v10 = ap_shl_u16(v23, (v9) & 7);
    ;
  }
  { long long ix = 0; for (int j = 0; j < 27; j++) { v13 = ap_mul_i64(v10, ap_ldpi_u8((char *)G, &ix, 2)); v18 = ap_xor_i64(v5, j); } }
  { long long ix = 0; for (int j = 0; j < 15; j++) { v8 = ap_mul_i64(v22, ap_ldpi_i32((char *)G, &ix, 2)); v4 = ap_add_i32(v22, j); } }
  q0[1] = v2; v11 = ap_xor_i64(q0[1], v9);
  for (int i11 = 0; i11 < nlim; i11++) {
    v6 = ap_sub_i16(v13, v18);
    v12 = ap_ld_u16((char *)G + ((v0 & 15) * 8 + 6));
    v4 = (ap_word)((unsigned long long)(v3) * (unsigned long long)(v4) + 32768ULL);
    v22 = ap_vmul_vi32(v7, v3);
    v2 = ap_xor_u4(v23, v12);
  }
  { long long ix = 126; for (int j = 0; j < 24; j++) { v2 = ap_add_i64(v8, ap_ldpi_u16((char *)G, &ix, -1)); v4 = ap_add_i32(v2, j); } }
  v16 = v11 ^ ap_set(7, 9195);
  v0 = ap_div_u32(v14, ((v12) & 7) | 1);
  v19 = ap_nor_i4(v15, v0);
  v8 = ap_dot_acc_vi16(v17, v4, v15);
  v16 = ap_ld_i32((char *)G + ((v1 & 3) * 8 + 0));
  v10 = ap_mul_i64(v16, v23);
  for (int i23 = 0; i23 < nloop; i23++) {
    q3[0] = v22; v18 = ap_xor_i64(q0[0], v13);
    if ((v18 & 15) != 0) { v14 = ap_add_i64(v17, v23); } else { v10 = ap_xor_i64(v6, v10); }
    v8 = ap_shr_u32(v10, (v3) & 7);
    v14 = ap_vsub_vu8(v11, v19);
    q3 = ap_ld_u128((char *)G + (v12 & 3) * 16);
    v20 = ap_addi_i32(v12, -100);
    v1 = (ap_word)((unsigned long long)(v3) * (unsigned long long)(v0) + 100ULL);
  }
  { long long ix = 0; for (int j = 0; j < 20; j++) { v19 = ap_sub_i64(v21, ap_ldpi_i16((char *)G, &ix, 3)); v3 = ap_xor_i64(v16, j); } }
  for (int i31 = 0; i31 < nloop; i31++) {
    v2 = ap_vreduce_min_vi32(v13);
    v1 = ap_xnor_i32(v4, v22);
    v10 = (ap_word)((unsigned long long)(v14) * (unsigned long long)(v21) + 127ULL);
    v6 = ap_sub_i8(v20, v13);
    ;
  }
  v0 = ap_shl_u16(v5, (v6) & 7);
  v9 = ap_dot_acc_vi16(v4, v17, v2);
  v9 = ap_xnor_i4(v0, v13);
  if ((v16 & 1) != 0) { v0 = ap_add_i64(v22, v13); } else { v8 = ap_xor_i64(v21, v11); }
  v5 = ap_shr_i8(v7, (v0) & 7);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
