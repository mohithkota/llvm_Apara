#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[34]; int nloop = 34, nlim = 36;
static const long long INIT[46] = {(long long)0x24b75ff01cfa9096ULL,(long long)0xf6789a2321988ad0ULL,15,(long long)0xfc2ded606db0d2a0ULL,(long long)0x69f66ca564b3dfc4ULL,(long long)0xf2e7dde5b488a5aaULL,-122,-88,(long long)0x74ee6b48167974a7ULL,(long long)0xfbc1be05e0f153e8ULL,(long long)0x2446db833dfc05d2ULL,192,(long long)0x66fbcda4cfb9b310ULL,166,(long long)0x98b41afbc1822838ULL,(long long)0xc541889b842d538fULL,(long long)0xc3f21f510ed17b91ULL,(long long)0xed414312c7ee4cccULL,(long long)0x48a0ca794b302a93ULL,(long long)0x43a4a49a1b8ff558ULL,(long long)0x2b41de1d4abb7486ULL,(long long)0x178f496927c17fefULL,(long long)0xd934f1bb36b6a85cULL,(long long)0x9a04233221ef6604ULL,(long long)0x9563fdbad50ddb53ULL,-242,(long long)0x755304adcaf30711ULL,298,-18,202,(long long)0x9b2d3ae636977facULL,159,(long long)0xb34f3e352cf9a527ULL,292,180,(long long)0x88603826dc0511e7ULL,1,-182,(long long)0x4403533353064c88ULL,(long long)0x16561f76a21b7d84ULL,(long long)0xcb5e5e703c993f6cULL,(long long)0x64bb673f8cce6bb2ULL,23,-122,-110,3};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_add_i16(v1, v2);
  v1 = ap_nand_i16(v0, v3);
  v2 = ap_xnor_u16(v0, v1);
  v0 = ap_or_i8(v1, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < nloop; i0++) {
    if ((v3 & 15) == 1) { v29 = ap_add_i64(v19, v12); } else { v8 = ap_xor_i64(v7, v17); }
    v29 = ap_dot_vi4(v22, v5);
    v29 = ap_vsub_rep_vi16(v27, v1);
    v20 = ap_vadd_rep_vu8(v2, v8);
    ;
  }
  for (int i4 = 0; i4 < nloop; i4++) {
    v13 = ap_vmul_rep_vi16(v19, v14);
    v14 = (ap_word)((unsigned long long)(v28) * (unsigned long long)(v18) + 32768ULL);
    v4 = ap_div_u32(v11, ((v6) & 7) | 1);
    v23 = (ap_word)((unsigned long long)(v13) * (unsigned long long)(v9) + 65535ULL);
    v19 = ap_vadd_vu8(v8, v14);
    v10 = ap_vmul_rep_vu16(v15, v24);
    v26 = ap_cmov_ne_u32(v15, v20, v17);
    v12 = (ap_word)((unsigned long long)(v13) * (unsigned long long)(v20) + 128ULL);
    q0 = ap_ld_u128((char *)G + (v28 & 3) * 16);
  }
  v23 = (ap_word)((unsigned long long)(v1) * (unsigned long long)(v28) + 32768ULL);
  v1 = ap_vsub_rep_vu32(v4, v19);
  for (int i15 = 0; i15 < 33; i15++) {
    v8 = ap_cmov_ge_u32(v21, v26, v22);
    v4 = ap_div_u4(v9, ((v10) & 7) | 1);
    v5 = ap_xnor_u64(v0, v11);
    v16 = ap_addi_u8(v13, 5);
    v28 = (ap_word)((unsigned long long)(v16) * (unsigned long long)(v14) + 1ULL);
    v22 = ap_mul_i4(v25, v15);
    v6 = ap_cmov_lt_i32(v5, v21, v14);
    ;
  }
  v23 = ap_vsub_vu8(v5, v27);
  v0 = ap_div_u8(v29, ((v0) & 7) | 1);
  for (int i24 = 0; i24 < 12; i24++) {
    v29 = (ap_word)((unsigned long long)(v5) * (unsigned long long)(v11) + 0ULL);
    v14 = (ap_word)((unsigned long long)(v20) * (unsigned long long)(v1) + 32768ULL);
    v21 = (ap_word)((unsigned long long)(v9) * (unsigned long long)(v26) + 5ULL);
    v12 = ap_nand_i64(v29, v6);
    v24 = ap_xor_u32(v21, v27);
    v21 = ap_cmov_ge_u8(v10, v19, v29);
    v29 = (ap_word)((unsigned long long)(v11) * (unsigned long long)(v16) + 1ULL);
    v14 = (ap_word)((unsigned long long)(v11) * (unsigned long long)(v10) + 305419896ULL);
    v24 = ap_cmov_lt_u4(v22, v8, v5);
    v14 = (ap_word)((unsigned long long)(v3) * (unsigned long long)(v6) + 100ULL);
  }
  { long long ix = 126; for (int j = 0; j < 21; j++) { v16 = ap_mul_i64(v11, ap_ldpi_i16((char *)G, &ix, -2)); v25 = ap_add_i32(v12, j); } }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
