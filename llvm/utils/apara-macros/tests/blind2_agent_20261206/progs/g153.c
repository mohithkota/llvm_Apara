#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[28]; int nloop = 11, nlim = 16;
static const long long INIT[40] = {124,279,269,134,223,(long long)0xa8919d4bf365c36cULL,(long long)0xc56fccf934d553bbULL,(long long)0xcda24225e38fe086ULL,(long long)0xa8c6489bda8176ccULL,-225,-44,55,3,(long long)0xfb042a5db00a61a1ULL,210,-130,(long long)0x94628a3d2b44948eULL,(long long)0x72bf0ca86b340d85ULL,-259,(long long)0x6273ae51dae56ecbULL,(long long)0x4f2253af95546024ULL,262,(long long)0x1dd37661961f8ba4ULL,(long long)0x76b4cbfc3b2abae7ULL,(long long)0x7f225ef5c715e0b0ULL,-206,(long long)0x7a84dd9d8c83b5e1ULL,(long long)0xd8b20e19e9fb9090ULL,(long long)0x43aa8ba197dcfb0cULL,(long long)0xb7b8f5d3e29f4cb9ULL,(long long)0x5132f562fc986563ULL,(long long)0xc6e2b6ef1213dc33ULL,(long long)0xd34e14a43e57346ULL,289,189,(long long)0x8619a0eada3317c7ULL,(long long)0xb82f127657ed2376ULL,(long long)0x7126f4377ebeec05ULL,(long long)0xb9baeeb03f4e6345ULL,(long long)0xc65582af9c3e4657ULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  { long long ix = 124; for (int j = 0; j < 10; j++) { v11 = ap_xor_i64(v7, ap_ldpi_u32((char *)G, &ix, -3)); v7 = ap_add_i32(v10, j); } }
  ap_st_i64((char *)G + ((v21 & 15) * 8 + 0), v10);
  v17 = ap_and_u4(v6, v7);
  { long long ix = 124; for (int j = 0; j < 15; j++) { v3 = ap_mul_i64(v8, ap_ldpi_i32((char *)G, &ix, -2)); v2 = ap_add_i32(v12, j); } }
  for (int i4 = 0; i4 < nloop; i4++) {
    q3[0] = v23; v6 = ap_xor_i64(q1[1], v0);
    v14 = ap_add_u16(v5, v3);
    ap_st_i64((char *)G + ((v10 & 15) * 8 + 0), v20);
    v22 = v6 ^ ap_set(5, 487);
    v15 = (ap_word)((unsigned long long)(v3) * (unsigned long long)(v14) + 1ULL);
    v5 = ap_vadd_vu8(v20, v0);
    v20 = ap_ld_be32((char *)G + (((v1 & 7) * 8) + 0));
    v16 = ap_addi_u64(v21, 100);
    ;
  }
  v20 = ap_or_i32(v9, v4);
  { long long ix = 127; for (int j = 0; j < 29; j++) { v13 = ap_xor_i64(v0, ap_ldpi_u8((char *)G, &ix, -3)); v23 = ap_add_i32(v9, j); } }
  v1 = ap_vcast_vi32_from_vu32(v0);
  ap_st_i8((char *)G + ((v3 & 7) * 8 + 2), v6);
  v0 = ap_cmov_ge_u32(v1, v5, v0);
  v6 = ap_dot_vu4(v8, v20);
  v17 = ap_nor_i64(v4, v19);
  for (int i19 = 0; i19 < nlim; i19++) {
    ap_st_i32((char *)G + ((v10 & 7) * 8 + 4), v5);
    v8 = ap_div_u8(v22, ((v1) & 7) | 1);
    v7 = ap_sub_i64(v20, v3);
    ap_st_u64((char *)G + ((v22 & 3) * 8 + 0), v13);
    v16 = ap_vreduce_max_vu32(v22);
    ;
  }
  v17 = ap_dot_vu16(v14, v20);
  q2 = ap_ld_u128((char *)G + (v19 & 3) * 16);
  v12 = ap_ld_i32((char *)G + ((v9 & 7) * 8 + 0));
  v13 = ap_dot_vu32(v14, v21);
  v22 = ap_slice(v1, 1, 0);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
