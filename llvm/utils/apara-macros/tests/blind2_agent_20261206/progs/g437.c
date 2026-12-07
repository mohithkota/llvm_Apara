#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[40]; int nloop = 15, nlim = 1;
static const long long INIT[52] = {(long long)0xfe1ff0119780ecfdULL,(long long)0xbd32793da04ff9b5ULL,290,(long long)0x458ea166a824ebc9ULL,(long long)0x41348d7c6c064389ULL,-280,(long long)0x5a58166cfafb3e05ULL,-124,(long long)0x2af7c75ec80efe1ULL,(long long)0x8190cfaef6dab3c4ULL,215,35,(long long)0x766bd5828cb67547ULL,-202,(long long)0xbf3f1a46adede0e1ULL,23,-142,(long long)0xb0410210d72f4c46ULL,(long long)0xb66e8f203651c12fULL,(long long)0xa5ab332b28bf644bULL,-288,(long long)0x4b593c30cc48015bULL,-130,295,(long long)0xbf098e3e0c51f7d7ULL,12,(long long)0x56a466d950b74614ULL,(long long)0xf50fe891256fe967ULL,199,48,115,-217,-258,(long long)0x4dddccc2842d038ULL,(long long)0x98cb45aa49f10adfULL,(long long)0x11a026e517b3dce2ULL,(long long)0xbe66512266a1aaabULL,(long long)0x5f7c113b7efef928ULL,214,(long long)0xe163a57494d04c89ULL,(long long)0x10449c2674146537ULL,(long long)0x54a152845d4803cbULL,(long long)0xe1e3543d34f04194ULL,271,(long long)0x55da9caac910cdeaULL,(long long)0x9cf635840e6c8e93ULL,-62,(long long)0xb4042b2008186832ULL,(long long)0x847956d9d88d9ea8ULL,(long long)0xf99bcfa021a2838ULL,219,108};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_xnor_u64(v0, v1);
  v2 = ap_mul_i64(v3, v3);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29], v30 = INIT[30], v31 = INIT[31], v32 = INIT[32], v33 = INIT[33], v34 = INIT[34], v35 = INIT[35];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < nloop; i0++) {
    v19 = ap_vreduce_min_vi8(v9);
    v15 = ap_vreduce_add_vi4(v11);
    v4 = ap_cmov_eq_i64(v26, v10, v23);
    v29 = ap_cmov_ge_i32(v8, v26, v18);
    v33 = ap_cmov_ne_u16(v4, v14, v8);
    v25 = ap_vreduce_max_vi4(v3);
    v24 = ap_xor_u32(v23, v18);
    v23 = (ap_word)((unsigned long long)(v35) * (unsigned long long)(v26) + 5ULL);
    ;
  }
  v22 = ap_vadd_rep_vu8(v10, v5);
  v18 = ap_cmov_le_u16(v27, v5, v13);
  for (int i10 = 0; i10 < 8; i10++) {
    v5 = v23 ^ ap_set(6, 64938);
    v30 = ap_xor_i8(v1, v20);
    v4 = ap_vmul_vi16(v28, v20);
    v28 = ap_cmov_ne_u8(v7, v6, v33);
    v31 = ap_cmov_gt_i64(v32, v34, v27);
    v18 = (ap_word)((unsigned long long)(v16) * (unsigned long long)(v29) + 32767ULL);
    v34 = (ap_word)((unsigned long long)(v33) * (unsigned long long)(v3) + 255ULL);
    v3 = (ap_word)((unsigned long long)(v11) * (unsigned long long)(v32) + 1ULL);
    ;
  }
  v20 = (ap_word)((unsigned long long)(v31) * (unsigned long long)(v1) + 255ULL);
  v7 = (ap_word)((unsigned long long)(v7) * (unsigned long long)(v10) + 0ULL);
  v19 = ap_nor_u16(v20, v17);
  v10 = ap_cmov_le_i64(v27, v12, v21);
  v26 = ap_shr_i32(v35, (v34) & 7);
  v6 = ap_shr_u8(v29, (v20) & 7);
  v15 = ap_or_i4(v25, v35);
  v8 = (ap_word)((unsigned long long)(v34) * (unsigned long long)(v10) + 32767ULL);
  v6 = ap_mul_i16(v1, v25);
  v30 = ap_div_i16(v14, ((v14) & 7) | 1);
  v15 = (ap_word)((unsigned long long)(v13) * (unsigned long long)(v19) + 32768ULL);
  v15 = ap_cmov_gt_i4(v3, v29, v20);
  { long long ix = 0; for (int j = 0; j < 6; j++) { v34 = ap_sub_i64(v27, ap_ldpi_u16((char *)G, &ix, 3)); v2 = ap_add_i32(v27, j); } }
  for (int i31 = 0; i31 < nloop; i31++) {
    v4 = ap_cmov_gt_i32(v19, v8, v11);
    v29 = ap_vsub_vu8(v32, v33);
    v11 = ap_div_u32(v15, ((v18) & 7) | 1);
    v32 = ap_nand_u4(v9, v34);
    v25 = ap_slice(v34, 61, 5);
    v3 = ap_cmov_lt_u8(v24, v18, v32);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29; OUT[30] = v30; OUT[31] = v31; OUT[32] = v32; OUT[33] = v33; OUT[34] = v34; OUT[35] = v35;
  OUT[36] = q0[0] ^ q1[1]; OUT[37] = q2[0] ^ (q3[1] >> 3); return 0; }
