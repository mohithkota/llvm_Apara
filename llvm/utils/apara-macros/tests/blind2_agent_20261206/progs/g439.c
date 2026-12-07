#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[34]; int nloop = 28, nlim = 26;
static const long long INIT[46] = {(long long)0x6f327a6cdaafdbc0ULL,124,-20,(long long)0xf1af8945b1de64a2ULL,(long long)0xe9c4b1e16627ea3cULL,(long long)0xad879b75992d16edULL,(long long)0x99bc89f814e8d497ULL,(long long)0xa5f4819303b281ebULL,(long long)0xb0742f39b35fa431ULL,(long long)0xa0ff66c7f3f88ae6ULL,-136,(long long)0xc84ab882c68e5ec4ULL,(long long)0x47223d1ab067683fULL,-178,(long long)0x5ea67c7c2ea29f80ULL,(long long)0xc6b598d1db4e5f4dULL,(long long)0x4b2151a1867756e1ULL,17,(long long)0xf6455616b177dbc2ULL,94,-41,(long long)0x23952c8d10af060dULL,(long long)0xc37e72395da2cf11ULL,(long long)0x3df2508294efb7a9ULL,-225,-96,102,-236,(long long)0x94818a7daffca4ceULL,(long long)0x89295a330151c751ULL,(long long)0xc3bdac4e47352df8ULL,(long long)0x74dd293427f108e5ULL,(long long)0xa36f2f063e339459ULL,(long long)0x427863ab3ac805ffULL,298,(long long)0x5c3c07c3a9c5025dULL,(long long)0xe2b6e54f42e59976ULL,(long long)0x53946e68a1a1e0c8ULL,(long long)0x4f147c60622d8279ULL,(long long)0x7ed09083d41f2d75ULL,-127,-22,(long long)0x47c4232b76363554ULL,-237,(long long)0xf013e269898fcc90ULL,(long long)0x7bdef732f4337bf1ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_or_u16(v1, v0);
  v2 = ap_xor_i16(v1, v3);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v1 = ap_addi_i4(v3, -100);
  v13 = ap_addi_u8(v27, 255);
  v9 = (ap_word)((unsigned long long)(v23) * (unsigned long long)(v11) + 100ULL);
  v10 = ap_xor_i8(v13, v6);
  { long long ix = 0; for (int j = 0; j < 15; j++) { v0 = ap_add_i64(v15, ap_ldpi_i64((char *)G, &ix, 1)); v21 = ap_xor_i64(v4, j); } }
  v21 = ap_vmul_vi32(v16, v12);
  v11 = (ap_word)((unsigned long long)(v7) * (unsigned long long)(v17) + 32768ULL);
  v18 = ap_cmov_ge_i32(v19, v8, v23);
  v28 = (ap_word)((unsigned long long)(v24) * (unsigned long long)(v5) + 100ULL);
  v7 = ap_xnor_i16(v28, v11);
  v5 = (ap_word)((unsigned long long)(v25) * (unsigned long long)(v27) + 128ULL);
  { long long ix = 0; for (int j = 0; j < 6; j++) { v29 = ap_mul_i64(v5, ap_ldpi_u8((char *)G, &ix, 1)); v4 = ap_add_i32(v15, j); } }
  { long long ix = 127; for (int j = 0; j < 19; j++) { v19 = ap_mul_i64(v6, ap_ldpi_i8((char *)G, &ix, -2)); v5 = ap_xor_i64(v9, j); } }
  v2 = ap_vreduce_max_vu32(v4);
  v18 = ap_cmov_ne_i4(v0, v12, v24);
  v22 = ap_cmov_gt_i4(v4, v28, v14);
  v15 = ap_cmov_ne_i4(v19, v15, v18);
  v28 = (ap_word)((unsigned long long)(v21) * (unsigned long long)(v25) + 100ULL);
  for (int i18 = 0; i18 < 16; i18++) {
    v26 = ap_cmov_lt_u32(v22, v27, v2);
    v24 = ap_abs_vu4(v9);
    v9 = (ap_word)((unsigned long long)(v13) * (unsigned long long)(v4) + 5ULL);
    v8 = ap_xnor_i32(v26, v27);
    v7 = ap_cmov_ne_u4(v13, v11, v9);
    v16 = ap_vreduce_add_vi16(v0);
  }
  v17 = ap_abs_vu4(v27);
  v10 = (ap_word)((unsigned long long)(v7) * (unsigned long long)(v17) + 32768ULL);
  v4 = ap_vmul_vi16(v23, v20);
  v17 = ap_nand_i8(v1, v10);
  for (int i28 = 0; i28 < nloop; i28++) {
    v17 = ap_vadd_rep_vu8(v27, v4);
    v6 = ap_shr_i32(v25, (v16) & 7);
    v4 = (ap_word)((unsigned long long)(v18) * (unsigned long long)(v16) + 1ULL);
    v24 = ap_cmov_gt_u32(v5, v20, v4);
    v16 = ap_addi_i32(v13, -32768);
  }
  v20 = ap_xnor_u64(v2, v28);
  for (int i34 = 0; i34 < 12; i34++) {
    v20 = ap_cmov_ne_u4(v6, v19, v21);
    v20 = ap_div_u16(v21, ((v14) & 7) | 1);
    v13 = ap_addi_i16(v5, 305419896);
    v15 = ap_cmov_ge_i8(v18, v5, v28);
    v20 = ap_cmov_ge_i16(v17, v15, v25);
    v17 = ap_cmov_gt_u16(v13, v22, v10);
    v17 = ap_vcast_vi16_from_vu16(v25);
    v20 = ap_vsub_rep_vu16(v18, v28);
    v1 = ap_div_i4(v7, ((v17) & 7) | 1);
  }
  { long long ix = 0; for (int j = 0; j < 4; j++) { v14 = ap_xor_i64(v16, ap_ldpi_i32((char *)G, &ix, 2)); v18 = ap_add_i32(v0, j); } }
  v4 = ap_or_u4(v4, v15);
  { long long ix = 0; for (int j = 0; j < 4; j++) { v14 = ap_add_i64(v26, ap_ldpi_u32((char *)G, &ix, 3)); v29 = ap_add_i32(v19, j); } }
  v15 = ap_abs_vu8(v26);
  v10 = ap_cmov_ne_u16(v20, v13, v20);
  { long long ix = 120; for (int j = 0; j < 15; j++) { v6 = ap_sub_i64(v13, ap_ldpi_i64((char *)G, &ix, -1)); v3 = ap_xor_i64(v15, j); } }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
