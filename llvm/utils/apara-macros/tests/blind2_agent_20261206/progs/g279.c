#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[28]; int nloop = 12, nlim = 31;
static const long long INIT[40] = {(long long)0x574b594a2f7b1065ULL,(long long)0x266858a492b84843ULL,(long long)0xf804dcd6fef8dfb5ULL,-139,(long long)0x2d374a380160181bULL,(long long)0xbb61fa57b7533e5eULL,184,-129,(long long)0xf803b9e2b73e9ad6ULL,(long long)0xa2e2440a9592bb00ULL,-3,(long long)0xa12a625d41e9f0b2ULL,(long long)0x77bb7553db2852cbULL,(long long)0xd4b8956dd64750d8ULL,(long long)0xfe4389706663b4f8ULL,-202,255,(long long)0xd53ce56475840114ULL,(long long)0x94b97ff97b38d408ULL,(long long)0xd878102e39b936ffULL,(long long)0xb916cf328cae788cULL,(long long)0xc8fee0e309bf2d16ULL,(long long)0xe3c8e3353e81f333ULL,104,(long long)0x11a77a95ea1ed835ULL,171,(long long)0xd6f9ffde83f2f11dULL,-198,(long long)0xc56324d4d48c3738ULL,(long long)0xa991e9c15036d8beULL,-178,-156,-75,(long long)0x14a9ce2a7cb42c17ULL,(long long)0x3a42747e065abca5ULL,(long long)0xc03f46db87b254dbULL,260,(long long)0x2ef5b0078ac6f1aaULL,236,(long long)0x5ddbc15c83de1e42ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_xnor_u16(v1, v3);
  v2 = ap_add_i4(v3, v2);
  v0 = ap_mul_u32(v3, v3);
  v3 = ap_and_u8(v2, v2);
  v3 = ap_add_u8(v0, v3);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < 12; i0++) {
    v20 = ap_div_i16(v11, ((v3) & 7) | 1);
    if ((v0 & 3) != 0) { v20 = ap_add_i64(v22, v13); } else { v5 = ap_xor_i64(v6, v8); }
    v20 = ap_mul_u64(v0, v22);
    v8 = ap_vmul_rep_vi16(v16, v10);
    ;
  }
  v2 = ap_dot_vu8(v18, v3);
  for (int i5 = 0; i5 < nloop; i5++) {
    if ((v23 & 15) == 0) { v22 = ap_add_i64(v4, v19); } else { v11 = ap_xor_i64(v7, v18); }
    v22 = ap_mul_u4(v2, v11);
    v19 = ap_div_u64(v18, ((v3) & 7) | 1);
    v23 = ap_dot_vi8(v1, v17);
    ap_st_u8((char *)G + ((v23 & 15) * 8 + 5), v19);
    v4 = ap_pack_64_32(v14, v14);
    v6 = ap_sub_u64(v13, v1);
    v2 = ap_add_i8(v9, v0);
    v17 = ap_cmov_gt_u16(v17, v1, v13);
  }
  { long long ix = 126; for (int j = 0; j < 8; j++) { v16 = ap_sub_i64(v8, ap_ldpi_i16((char *)G, &ix, -2)); v20 = ap_add_i32(v12, j); } }
  { long long ix = 120; for (int j = 0; j < 7; j++) { v18 = ap_sub_i64(v21, ap_ldpi_i64((char *)G, &ix, -2)); v7 = ap_xor_i64(v16, j); } }
  v0 = ap_addi_u32(v14, 32767);
  { long long ix = 0; for (int j = 0; j < 9; j++) { v16 = ap_add_i64(v5, ap_ldpi_i16((char *)G, &ix, 1)); v4 = ap_xor_i64(v23, j); } }
  v9 = ap_vreduce_add_vu16(v14);
  v13 = (ap_word)((unsigned long long)(v15) * (unsigned long long)(v20) + 1ULL);
  v12 = ap_vreduce_max_vu16(v17);
  v8 = ap_cmov_le_i32(v14, v20, v6);
  v19 = (ap_word)((unsigned long long)(v5) * (unsigned long long)(v3) + 0ULL);
  for (int i23 = 0; i23 < nloop; i23++) {
    v12 = ap_dot_acc_vu8(v16, v10, v14);
    v22 = ap_vreduce_max_vu16(v5);
    v19 = ap_ld_u64((char *)G + ((v0 & 7) * 8 + 0));
    v17 = ap_ld_u16((char *)G + ((v0 & 15) * 8 + 0));
  }
  v19 = ap_sub_u64(v2, v2);
  for (int i28 = 0; i28 < nlim; i28++) {
    v2 = ap_vsub_rep_vi32(v10, v15);
    v14 = ap_shr_i32(v23, (v12) & 7);
    v13 = ap_xnor_u4(v15, v17);
    if ((v8 & 7) == 0) { v14 = ap_add_i64(v19, v23); } else { v18 = ap_xor_i64(v8, v1); }
    v20 = ap_xor_u16(v7, v10);
    v8 = ap_dot_acc_vi8(v13, v6, v5);
    q1 = ap_ld_u128((char *)G + (v4 & 3) * 16);
  }
  v10 = ap_mul_u64(v7, v15);
  ap_st_u64((char *)G + ((v4 & 7) * 8 + 0), v23);
  for (int i37 = 0; i37 < nloop; i37++) {
    v23 = ap_vsub_rep_vi16(v19, v16);
    v15 = ap_cmov_gt_i8(v0, v21, v17);
    v11 = ap_vreduce_add_vu16(v18);
    v4 = ap_abs_vi4(v7);
    ap_st_u128((char *)G + (v5 & 3) * 16, q0);
    ap_st_u128((char *)G + (v12 & 3) * 16, q0);
    v23 = ap_dot_acc_vi4(v16, v1, v6);
    v0 = ap_dot_vu4(v2, v22);
    ;
  }
  { long long ix = 0; for (int j = 0; j < 21; j++) { v15 = ap_xor_i64(v15, ap_ldpi_u8((char *)G, &ix, 1)); v16 = ap_add_i32(v22, j); } }
  v14 = ap_xnor_u4(v20, v2);
  v20 = ap_ld_i64((char *)G + ((v18 & 15) * 8 + 0));
  v9 = ap_cmov_eq_i8(v17, v16, v16);
  v10 = ap_shl_i4(v10, (v7) & 7);
  v20 = ap_xor_u16(v1, v7);
  v19 = ap_mul_u4(v13, v16);
  for (int i52 = 0; i52 < nlim; i52++) {
    v7 = ap_vmul_rep_vu16(v0, v11);
    v3 = ap_vcast_vu32_from_vi32(v19);
    v20 = ap_and_u32(v19, v3);
    v23 = ap_cmov_lt_u8(v22, v23, v3);
    v15 = ap_ld_u8((char *)G + ((v12 & 7) * 8 + 0));
    v8 = ap_sub_i8(v15, v16);
    v12 = ap_addi_u32(v23, 32767);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
