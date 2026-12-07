#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[34]; int nloop = 4, nlim = 2;
static volatile const long long INIT[46] = {(long long)0xa9ae7a34254499c7ULL,(long long)0xc27db4ecf72c2c26ULL,27,-21,(long long)0xbad5ccc232b7228fULL,251,(long long)0x316774fe181e290aULL,(long long)0xce1c9c17b313fc7eULL,-210,43,70,-44,(long long)0xc16cf5c51801fd9aULL,(long long)0xcbe19514a28a0aaaULL,(long long)0xbb1e330f38d2e64ULL,(long long)0xd3f18766336c7fcdULL,69,(long long)0xe8d5b9e3d52d5759ULL,(long long)0xa502a86a936d0e1eULL,215,-271,-50,11,(long long)0x16f5c1ee1e9d19e7ULL,(long long)0x8677a5f2adb9ce1bULL,(long long)0xa9a967c19bb38b9cULL,(long long)0x323bbeafb8109a54ULL,(long long)0x235ae280390567c2ULL,(long long)0xdd93fa0cd581460bULL,234,(long long)0x2b4cf14cc72ec6f0ULL,(long long)0x8ec86d6c5539b994ULL,13,(long long)0x63a05b058701f8adULL,(long long)0xfff80b3badc1383dULL,(long long)0x6c426e402f730730ULL,(long long)0x65d3e198ff9264ffULL,(long long)0x3eccb44d70f5fafeULL,-209,156,(long long)0x6148e544d4cd6c70ULL,229,(long long)0xb4a6fbe14dafab5eULL,-213,(long long)0x440cc2d6ae2041faULL,(long long)0xc8b62470b8fe1ac7ULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < nloop; i0++) {
    v8 = ap_cmov_gt_u4(v16, v14, v10);
    q2 = ap_ld_u128((char *)G + (v13 & 3) * 16);
    q3 = ap_ld_u128((char *)G + (v19 & 3) * 16);
    v23 = ap_abs_vu32(v12);
    ;
  }
  v29 = ap_vreduce_max_vu8(v19);
  v12 = ap_cmov_ne_u4(v15, v23, v25);
  v19 = ap_ld_i8((char *)G + ((v1 & 3) * 8 + 0));
  v15 = ap_xor_u4(v27, v18);
  for (int i8 = 0; i8 < nloop; i8++) {
    v15 = ap_cmov_le_u8(v2, v15, v7);
    v21 = ap_xor_i16(v20, v7);
    v20 = ap_cmov_eq_i16(v21, v3, v22);
    v23 = ap_nand_u16(v28, v2);
  }
  v19 = ap_sub_i16(v20, v29);
  v0 = ap_ld_u64((char *)G + ((v15 & 15) * 8 + 0));
  v15 = ap_and_u16(v24, v14);
  v2 = ap_div_u64(v26, ((v25) & 7) | 1);
  v2 = ap_vadd_vi32(v16, v27);
  v13 = ap_div_u16(v14, ((v29) & 7) | 1);
  v26 = ap_vcast_vu8_from_vi8(v19);
  v10 = ap_dot_acc_vi4(v11, v1, v1);
  v22 = ap_vcast_vu8_from_vi8(v13);
  v17 = ap_sub_u8(v4, v14);
  v11 = ap_slice(v16, 16, 2);
  v9 = ap_mul_i16(v23, v4);
  ap_st_i64((char *)G + ((v7 & 15) * 8 + 0), v13);
  v7 = (ap_word)((unsigned long long)(v17) * (unsigned long long)(v18) + 0ULL);
  v27 = ap_cmov_lt_i32(v12, v16, v14);
  for (int i27 = 0; i27 < 5; i27++) {
    v17 = ap_vcast_vu32_from_vi32(v25);
    v8 = (ap_word)((unsigned long long)(v21) * (unsigned long long)(v5) + 1ULL);
    v2 = ap_mul_u8(v1, v0);
    ;
  }
  v21 = ap_xnor_i8(v11, v19);
  for (int i31 = 0; i31 < nloop; i31++) {
    v22 = ap_addi_u64(v29, 100);
    v27 = ap_sub_u64(v1, v5);
    ap_st_u64((char *)G + ((v3 & 3) * 8 + 0), v1);
    v0 = ap_pack_64_32(v24, v26);
    v23 = v13 ^ ap_set(4, 33513);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
