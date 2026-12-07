#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[40]; int nloop = 27, nlim = 34;
static const long long INIT[52] = {(long long)0xbf7f9a7c9fecda9dULL,(long long)0x817389f487fe683fULL,(long long)0x93d87c996244ea3cULL,(long long)0xe91f0f6b0a73b110ULL,222,(long long)0x3731383df3b391cfULL,(long long)0x6892f157e7f46499ULL,(long long)0x4b01bd6a30a1038fULL,282,-70,(long long)0x5d6e7532a4471925ULL,(long long)0x1ab46430e82515a7ULL,175,(long long)0x9e16d54141c94ad3ULL,(long long)0xc1ff812a288f0975ULL,-134,47,-283,(long long)0x631cd7a25dbd2295ULL,243,10,(long long)0xf15d0afc9f180ce3ULL,(long long)0x89610ace5a46ad91ULL,298,118,(long long)0x4ace649775967206ULL,(long long)0x16656daaea996705ULL,(long long)0x21794ce9afccf340ULL,-178,-204,-225,(long long)0x4c68ff81937c21faULL,(long long)0x70edf7b4664d4493ULL,(long long)0x7bf88dd2624423ccULL,(long long)0x17e296ee943a3122ULL,(long long)0x1290c54aaea1add3ULL,(long long)0x50118c4162c83d2aULL,-68,137,(long long)0x29ce21b900a1f7b4ULL,164,(long long)0x3d82bcf0153a7b4aULL,(long long)0x67f638c07ff2e0ebULL,197,(long long)0x58118a462b2d5a34ULL,(long long)0x9dfad5b78d73c053ULL,(long long)0x6e80c88f61b2b72ULL,(long long)0x79e3861cae7a24a5ULL,(long long)0x9fe2379ab7595fabULL,140,(long long)0x97e7b9a6111fe7d6ULL,(long long)0xa628ef23008528cULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29], v30 = INIT[30], v31 = INIT[31], v32 = INIT[32], v33 = INIT[33], v34 = INIT[34], v35 = INIT[35];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v21 = ap_vsub_vu8(v32, v28);
  { long long ix = 0; for (int j = 0; j < 9; j++) { v21 = ap_sub_i64(v27, ap_ldpi_i8((char *)G, &ix, 2)); v10 = ap_add_i32(v9, j); } }
  for (int i2 = 0; i2 < nlim; i2++) {
    v18 = ap_nand_i16(v27, v22);
    v24 = (ap_word)((unsigned long long)(v3) * (unsigned long long)(v21) + 128ULL);
    v7 = ap_cmov_ne_i16(v25, v28, v26);
    v1 = ap_div_i64(v24, ((v20) & 7) | 1);
    v28 = (ap_word)((unsigned long long)(v14) * (unsigned long long)(v30) + 1ULL);
    v28 = ap_xnor_u8(v19, v24);
    v13 = ap_and_u64(v33, v13);
  }
  v7 = ap_vreduce_add_vi4(v25);
  v33 = (ap_word)((unsigned long long)(v9) * (unsigned long long)(v11) + 32768ULL);
  v17 = ap_cmov_gt_u32(v15, v10, v13);
  v16 = ap_vsub_rep_vu8(v23, v26);
  v34 = (ap_word)((unsigned long long)(v24) * (unsigned long long)(v29) + 305419896ULL);
  { long long ix = 126; for (int j = 0; j < 20; j++) { v29 = ap_add_i64(v25, ap_ldpi_u16((char *)G, &ix, -3)); v33 = ap_xor_i64(v21, j); } }
  v26 = ap_addi_u16(v7, -1);
  for (int i16 = 0; i16 < nloop; i16++) {
    v30 = ap_shl_i8(v26, (v19) & 7);
    v4 = (ap_word)((unsigned long long)(v5) * (unsigned long long)(v12) + 305419896ULL);
    v28 = ap_xnor_u8(v0, v11);
    v8 = (ap_word)((unsigned long long)(v3) * (unsigned long long)(v15) + 255ULL);
  }
  v13 = ap_nor_u64(v9, v3);
  for (int i21 = 0; i21 < nlim; i21++) {
    v15 = ap_vmul_rep_vu16(v0, v18);
    v34 = ap_vsub_vi16(v32, v31);
    v1 = ap_add_u16(v20, v9);
    v15 = ap_vadd_rep_vu8(v30, v4);
    v25 = ap_mul_i16(v17, v4);
    v18 = ap_shr_u16(v35, (v18) & 7);
    v17 = ap_addi_u4(v2, 5);
    ;
  }
  v12 = ap_mul_u4(v3, v20);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29; OUT[30] = v30; OUT[31] = v31; OUT[32] = v32; OUT[33] = v33; OUT[34] = v34; OUT[35] = v35;
  OUT[36] = q0[0] ^ q1[1]; OUT[37] = q2[0] ^ (q3[1] >> 3); return 0; }
