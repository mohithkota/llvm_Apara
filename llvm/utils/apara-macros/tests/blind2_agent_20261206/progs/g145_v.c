#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[28]; int nloop = 9, nlim = 28;
static volatile const long long INIT[40] = {(long long)0xbbbfe4595221b3a5ULL,180,(long long)0x1cc7c6a7465ac002ULL,(long long)0xf5415ab2fba07dfULL,155,(long long)0x46fb0f21444676deULL,(long long)0x2fa476d5e8440a65ULL,-294,(long long)0xecd8e16009b0a9efULL,-117,285,-256,(long long)0x6ed771419b71dc67ULL,(long long)0xad94800f8aa3fdc8ULL,(long long)0x6ff5df96b820801aULL,(long long)0x38a3917ad8b4cc9ULL,(long long)0x6e33ec0f4b39ff6cULL,(long long)0xc4cf46cb39aa9bafULL,(long long)0x41abc575e2c14b13ULL,(long long)0xb451b7d865439cdULL,105,-211,(long long)0x6881b3d4f7aab001ULL,286,(long long)0x4d029fe7cda5c55eULL,-114,(long long)0x5635eab4a31496ceULL,276,(long long)0x3d74d9a36b360895ULL,(long long)0xab1eb52dc73dab5ULL,(long long)0xf83581400631d869ULL,(long long)0xe37a2735657c4a51ULL,-63,(long long)0x9cf8911918f06376ULL,(long long)0xf9aa9293f4573cf7ULL,34,-45,(long long)0x15cee513cce8ac5cULL,-230,(long long)0x65db829c295bab3fULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_add_u32(v2, v1);
  v2 = ap_xnor_u32(v3, v0);
  v1 = ap_sub_i64(v0, v3);
  v0 = ap_nand_u8(v0, v2);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_and_i64(v0, v2);
  v3 = ap_sub_u8(v3, v1);
  v1 = ap_nor_u4(v2, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < 33; i0++) {
    v23 = ap_ld_be32((char *)G + (((v16 & 7) * 8) + 0));
    v23 = ap_shl_i32(v10, (v1) & 7);
    v15 = ap_slice(v16, 11, 1);
    v4 = ap_mul_i64(v2, v8);
    v7 = ap_nand_u32(v15, v0);
    v8 = ap_and_u64(v5, v23);
    v23 = ap_vcast_vi8_from_vu8(v18);
    v4 = v13 ^ ap_set(2, 3949);
    v7 = ap_abs_vi16(v20);
    ;
  }
  v4 = ap_vreduce_add_vu32(v1);
  v9 = ap_addi_i8(v3, -1);
  { long long ix = 120; for (int j = 0; j < 7; j++) { v3 = ap_mul_i64(v13, ap_ldpi_i64((char *)G, &ix, -2)); v7 = ap_add_i32(v8, j); } }
  v1 = ap_vreduce_min_vi4(v23);
  for (int i13 = 0; i13 < nlim; i13++) {
    v15 = ap_mul_u8(v7, v23);
    v9 = ap_or_i8(v13, v22);
    v11 = ap_xnor_i16(v6, v14);
    v13 = (ap_word)((unsigned long long)(v3) * (unsigned long long)(v2) + 1ULL);
    v2 = ap_addi_i16(v0, 1);
    v17 = ap_xnor_u32(v13, v5);
    ap_st_i64((char *)G + ((v16 & 7) * 8 + 0), v7);
    v10 = ap_vcast_vu16_from_vi16(v12);
  }
  v0 = ap_shl_u4(v23, (v0) & 7);
  v17 = ap_cmov_lt_i4(v1, v15, v8);
  v19 = ap_mul_u16(v8, v1);
  for (int i24 = 0; i24 < nlim; i24++) {
    v17 = ap_dot_vu4(v1, v0);
    ap_st_u128((char *)G + (v6 & 3) * 16, q3);
    v3 = ap_xor_i16(v4, v0);
    v18 = (ap_word)((unsigned long long)(v2) * (unsigned long long)(v20) + 32768ULL);
    if ((v16 & 3) != 1) { v16 = ap_add_i64(v10, v20); } else { v14 = ap_xor_i64(v19, v8); }
    ;
  }
  v8 = ap_vsub_vu16(v8, v10);
  v0 = ap_slice(v19, 23, 1);
  for (int i31 = 0; i31 < nlim; i31++) {
    v1 = ap_shl_u4(v1, (v3) & 7);
    v9 = ap_vreduce_max_vi8(v13);
    v9 = ap_or_i64(v9, v1);
    v12 = ap_slice(v19, 41, 1);
    v3 = ap_addi_u64(v9, 255);
    v6 = ap_vadd_vi16(v11, v17);
    v7 = (ap_word)((unsigned long long)(v20) * (unsigned long long)(v1) + 32768ULL);
  }
  for (int i38 = 0; i38 < nlim; i38++) {
    ap_st_i8((char *)G + ((v14 & 15) * 8 + 3), v3);
    v21 = ap_addi_i8(v14, -305419896);
    v6 = ap_addi_u8(v18, 255);
    v4 = ap_mul_i4(v3, v8);
    v9 = ap_sub_u16(v5, v8);
    v14 = ap_shr_i64(v13, (v13) & 7);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
