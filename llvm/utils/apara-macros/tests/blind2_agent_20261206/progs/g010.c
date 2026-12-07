#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[34]; int nloop = 4, nlim = 3;
static const long long INIT[46] = {(long long)0x766bad0734c2da80ULL,-16,-136,(long long)0x53e8eb437d763fb9ULL,(long long)0xf3ebcf12f3d06f86ULL,69,(long long)0x238123e5dc338383ULL,90,(long long)0xacca7f0dd3ac535fULL,(long long)0xaf949e5e2cb7362cULL,(long long)0x220adb0a5cd2875eULL,(long long)0xfb7f6f5ddc2c2e2cULL,(long long)0x9d02fc90708cc1b6ULL,(long long)0x109c207953b00b0ULL,(long long)0xf0e5865031e875baULL,249,(long long)0x3d7c95f9e5f0307eULL,(long long)0x735c076b8c8a18b2ULL,(long long)0xa7298c6610a37558ULL,(long long)0x807da245d814d575ULL,(long long)0xf843bdb8396ba83aULL,(long long)0x8208d090973e89cULL,(long long)0x9b4f32afd167533aULL,246,-218,(long long)0xf2108d619136580bULL,(long long)0x265039f699ef1857ULL,(long long)0xc5ec6148c6880007ULL,(long long)0xfb605ee62a96d06aULL,57,(long long)0x7213516d6a013380ULL,(long long)0x24bd48204652f62dULL,-118,-27,(long long)0xa911655e2a395d33ULL,-122,191,35,(long long)0x8b7b537801483de2ULL,39,-52,(long long)0x67a07b5472b3cb0bULL,(long long)0xebadc12863fd817fULL,-53,-22,(long long)0x7ff822ed9a238b6aULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v28 = v12 ^ ap_set(2, 55107);
  v22 = ap_shr_u16(v5, (v17) & 7);
  { ap_u256 w = ap_ld_u256((char *)G + (v13 & 1) * 32); w[0] = v27; ap_st_u256((char *)G + (v0 & 1) * 32, w); v14 = ap_pack_64_16(w); }
  v3 = ap_sub_i16(v19, v14);
  v10 = ap_ld_i32((char *)G + ((v27 & 7) * 8 + 4));
  ap_st_u64((char *)G + ((v13 & 7) * 8 + 0), v23);
  v28 = ap_cmov_ne_i32(v18, v18, v26);
  v13 = ap_sub_i64(v27, v27);
  v1 = ap_div_i8(v19, ((v29) & 7) | 1);
  { long long ix = 16; v21 = ap_xor_i64(v15, ap_ldpi_i8((char *)G, &ix, 3)); v4 = ap_add_i64(v11, ix); }
  v6 = ap_ld_be64((char *)G + (((v5 & 7) * 8) + 0));
  for (int i11 = 0; i11 < nlim; i11++) {
    { long long ix = 56; v27 = ap_xor_i64(v23, ap_ldpi_u32((char *)G, &ix, 3)); v24 = ap_add_i64(v22, ix); }
    v8 = ap_ld_u32((char *)G + ((v21 & 15) * 8 + 0));
    v25 = ap_cmov_ne_i8(v20, v0, v6);
    ;
  }
  v2 = ap_vsub_vu32(v24, v13);
  v24 = ap_ld_u16((char *)G + ((v11 & 7) * 8 + 6));
  v14 = (ap_word)((unsigned long long)(v22) * (unsigned long long)(v9) + 255ULL);
  v12 = ap_ld_be64((char *)G + (((v20 & 7) * 8) + 0));
  v28 = ap_vcast_vu16_from_vi16(v14);
  v17 = ap_cmov_ne_i8(v23, v11, v25);
  v5 = ap_ld_be64((char *)G + (((v23 & 7) * 8) + 0));
  v18 = ap_cmov_eq_i64(v10, v20, v10);
  for (int i22 = 0; i22 < 4; i22++) {
    v7 = ap_div_i16(v5, ((v9) & 7) | 1);
    v18 = ap_add_i32(v23, v2);
    q1[1] = v29; v25 = ap_xor_i64(q0[1], v6);
    v29 = ap_shl_u32(v25, (v18) & 7);
  }
  v1 = ap_shl_u64(v1, (v18) & 7);
  q2 = ap_ld_u128((char *)G + (v19 & 3) * 16);
  if ((v3 & 7) == 0) { v23 = ap_add_i64(v29, v17); } else { v16 = ap_xor_i64(v25, v11); }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
