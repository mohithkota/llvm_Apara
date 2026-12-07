#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[34]; int nloop = 36, nlim = 17;
static const long long INIT[46] = {101,(long long)0x2ff31a0451c77a56ULL,(long long)0xab52c8d9eec9ec12ULL,(long long)0xf190a1801fe440d0ULL,-225,-33,239,205,-226,(long long)0x182fb4d7aaaa87fcULL,(long long)0xf5edd54985efbb10ULL,(long long)0x66f4fc468651cf04ULL,(long long)0x5b5659dd7799f795ULL,(long long)0x48afb06445d3ad0ULL,-143,(long long)0x2994f8a9ca37013aULL,172,(long long)0xe45d1c6745a729d4ULL,(long long)0xbbfc690c81dc4818ULL,(long long)0x7b2d0797e9d0c9b8ULL,43,264,-247,(long long)0x1f633001b8fd775ULL,142,-117,(long long)0xf0b1337edba8f6c7ULL,(long long)0xcc16175a1f72886ULL,-299,(long long)0xd0b49a7fa8886461ULL,89,(long long)0xee32ab50205470e2ULL,(long long)0xe59daa682b2c81aULL,(long long)0x29ceae37b8ffabf0ULL,150,162,-294,(long long)0x10b3417807ca8590ULL,(long long)0xde8f065dfe2fe7e0ULL,236,(long long)0x7a7a58947d35c9a3ULL,-279,(long long)0x1b7068f68791af4dULL,(long long)0xfdee7c2475deb120ULL,(long long)0xd03811c57548e38dULL,(long long)0xf6055f93dcb6e74fULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v14 = ap_nor_i8(v1, v5);
  v0 = (ap_word)((unsigned long long)(v7) * (unsigned long long)(v25) + 65535ULL);
  for (int i2 = 0; i2 < nlim; i2++) {
    v10 = ap_vreduce_add_vi4(v4);
    v29 = (ap_word)((unsigned long long)(v0) * (unsigned long long)(v12) + 100ULL);
    v16 = ap_cmov_le_i16(v9, v26, v2);
    v15 = ap_cmov_ne_u8(v11, v25, v19);
    v23 = (ap_word)((unsigned long long)(v8) * (unsigned long long)(v15) + 65535ULL);
  }
  { long long ix = 0; for (int j = 0; j < 30; j++) { v29 = ap_xor_i64(v20, ap_ldpi_u8((char *)G, &ix, 3)); v13 = ap_add_i32(v11, j); } }
  v17 = (ap_word)((unsigned long long)(v13) * (unsigned long long)(v26) + 255ULL);
  v29 = ap_vmul_rep_vi32(v29, v16);
  v7 = ap_div_i16(v23, ((v27) & 7) | 1);
  { long long ix = 0; for (int j = 0; j < 10; j++) { v25 = ap_mul_i64(v17, ap_ldpi_i64((char *)G, &ix, 1)); v4 = ap_xor_i64(v8, j); } }
  { long long ix = 0; for (int j = 0; j < 10; j++) { v17 = ap_xor_i64(v4, ap_ldpi_u32((char *)G, &ix, 3)); v19 = ap_add_i32(v23, j); } }
  for (int i13 = 0; i13 < 12; i13++) {
    v2 = ap_cmov_le_i16(v9, v15, v18);
    v17 = ap_vcast_vu16_from_vi16(v24);
    v9 = ap_shl_i16(v22, (v28) & 7);
    v12 = (ap_word)((unsigned long long)(v18) * (unsigned long long)(v12) + 305419896ULL);
    { long long ix = 120; v23 = ap_xor_i64(v6, ap_ldpi_i16((char *)G, &ix, -2)); v27 = ap_add_i64(v16, ix); }
    v20 = ap_addi_u32(v21, -100);
    v27 = ap_vmul_rep_vu16(v1, v13);
    v28 = ap_cmov_lt_u4(v18, v21, v28);
    v0 = ap_ld_u64((char *)G + ((v22 & 15) * 8 + 0));
  }
  { long long ix = 127; for (int j = 0; j < 23; j++) { v12 = ap_mul_i64(v6, ap_ldpi_u8((char *)G, &ix, -1)); v18 = ap_xor_i64(v27, j); } }
  v18 = ap_cmov_lt_u16(v28, v3, v16);
  v8 = ap_cmov_ge_i32(v20, v29, v29);
  v14 = ap_ld_u8((char *)G + ((v18 & 15) * 8 + 0));
  v27 = ap_vadd_vu32(v22, v17);
  for (int i27 = 0; i27 < 33; i27++) {
    v23 = ap_cmov_gt_u16(v5, v16, v1);
    v18 = ap_vreduce_min_vi32(v3);
    v2 = (ap_word)((unsigned long long)(v17) * (unsigned long long)(v15) + 100ULL);
    v23 = ap_addi_i16(v0, 128);
    v27 = (ap_word)((unsigned long long)(v28) * (unsigned long long)(v16) + 1ULL);
    v7 = ap_cmov_ge_u8(v19, v27, v10);
  }
  ap_st_i8((char *)G + ((v11 & 7) * 8 + 5), v22);
  v14 = (ap_word)((unsigned long long)(v14) * (unsigned long long)(v27) + 65535ULL);
  v28 = (ap_word)((unsigned long long)(v0) * (unsigned long long)(v0) + 65535ULL);
  v10 = (ap_word)((unsigned long long)(v16) * (unsigned long long)(v26) + 65535ULL);
  { long long ix = 0; for (int j = 0; j < 10; j++) { v1 = ap_add_i64(v12, ap_ldpi_u32((char *)G, &ix, 3)); v1 = ap_xor_i64(v24, j); } }
  v21 = (ap_word)((unsigned long long)(v4) * (unsigned long long)(v26) + 32768ULL);
  v19 = (ap_word)((unsigned long long)(v24) * (unsigned long long)(v10) + 305419896ULL);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
