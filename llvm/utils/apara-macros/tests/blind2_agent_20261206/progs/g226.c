#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[28]; int nloop = 12, nlim = 11;
static const long long INIT[40] = {(long long)0xf022bacaf1659a50ULL,(long long)0x74ce7674f6c385d8ULL,268,-209,238,(long long)0x8b0e7e79b7697696ULL,(long long)0x8e2398696de33d55ULL,(long long)0x24291731d38ef3a1ULL,(long long)0xbff18cbdde61550dULL,(long long)0x68116a00fb2c51f9ULL,71,(long long)0x17c23b24620a00a4ULL,(long long)0x9376010c247eba9ULL,(long long)0xf35f7137f4e866b5ULL,190,(long long)0x38c2999d1eb6e45fULL,(long long)0x5081ddcd33a7f806ULL,(long long)0x19d6c58ac6cb0e7eULL,188,(long long)0xe08ff6622917a753ULL,(long long)0xf93cd326d8cb3eb5ULL,(long long)0x1a1127c168019d41ULL,(long long)0xb0b6b6a45557a816ULL,(long long)0x31ee753a80887cdfULL,(long long)0x9f92358e318a3457ULL,-218,(long long)0x6ce37d18472b2c1fULL,-178,96,(long long)0xa7c446b38639e9a7ULL,(long long)0xe317b25ab290ed7ULL,(long long)0x155fc3cf1b65434fULL,(long long)0xa658ca6e4cbb72e4ULL,(long long)0x2f60ca9255b367b1ULL,251,49,(long long)0x1a33ca523057f506ULL,(long long)0x1491c9ce022bf31dULL,(long long)0x39e06eb49eb9e666ULL,(long long)0x43c33bc58cf2badeULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < nloop; i0++) {
    ap_st_u32((char *)G + ((v8 & 7) * 8 + 0), v1);
    v23 = ap_vadd_vi8(v13, v20);
    v5 = ap_vcast_vi32_from_vu32(v7);
    v21 = ap_div_i4(v15, ((v17) & 7) | 1);
    v2 = ap_vcast_vi8_from_vu8(v2);
    v1 = ap_vsub_vi32(v21, v23);
    v8 = ap_addi_u16(v9, 100);
    v17 = ap_vsub_vu32(v16, v3);
    ap_st_i64((char *)G + ((v20 & 7) * 8 + 0), v5);
    ;
  }
  v21 = ap_xor_u8(v4, v3);
  v16 = ap_addi_i8(v11, -32768);
  v11 = ap_sub_u64(v11, v2);
  v7 = ap_vsub_rep_vu32(v4, v11);
  v11 = ap_mul_i64(v7, v22);
  ap_st_i64((char *)G + ((v16 & 3) * 8 + 0), v5);
  v3 = ap_pack_64_32(v17, v8);
  v23 = ap_cmov_lt_u32(v0, v18, v10);
  v22 = ap_mul_u16(v19, v5);
  { long long ix = 127; for (int j = 0; j < 28; j++) { v18 = ap_add_i64(v2, ap_ldpi_i8((char *)G, &ix, -2)); v20 = ap_xor_i64(v3, j); } }
  v20 = ap_dot_vu8(v5, v23);
  v6 = ap_ld_i64((char *)G + ((v1 & 15) * 8 + 0));
  { long long ix = 0; for (int j = 0; j < 13; j++) { v23 = ap_add_i64(v14, ap_ldpi_u32((char *)G, &ix, 2)); v13 = ap_xor_i64(v8, j); } }
  v4 = ap_or_i8(v14, v12);
  for (int i23 = 0; i23 < nloop; i23++) {
    v4 = ap_dot_vu8(v21, v23);
    q3 = ap_ld_u128((char *)G + (v22 & 3) * 16);
    v10 = ap_vcast_vu32_from_vi32(v19);
    v19 = v5 ^ ap_set(2, 50207);
    v13 = ap_vreduce_add_vu4(v22);
    v16 = ap_vreduce_max_vu32(v14);
    v14 = (ap_word)((unsigned long long)(v1) * (unsigned long long)(v14) + 305419896ULL);
    v1 = ap_vreduce_min_vu8(v13);
    v13 = ap_cmov_ne_i32(v16, v5, v11);
  }
  v21 = ap_add_i32(v4, v20);
  ap_st_u32((char *)G + ((v8 & 3) * 8 + 0), v22);
  { long long ix = 126; for (int j = 0; j < 14; j++) { v12 = ap_add_i64(v19, ap_ldpi_i16((char *)G, &ix, -1)); v21 = ap_xor_i64(v11, j); } }
  v9 = ap_vmul_vu32(v6, v9);
  for (int i36 = 0; i36 < 12; i36++) {
    ap_st_i8((char *)G + ((v5 & 7) * 8 + 7), v3);
    v18 = ap_addi_u16(v17, 255);
    v13 = ap_xnor_i8(v23, v23);
    v5 = ap_slice(v18, 52, 50);
    v19 = ap_shl_u4(v19, (v3) & 7);
    v20 = v5 ^ ap_set(5, 26204);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
