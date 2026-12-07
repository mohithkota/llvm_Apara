#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[34]; int nloop = 28, nlim = 4;
static volatile const long long INIT[46] = {-75,(long long)0xab4a390ed5e64a0dULL,-136,(long long)0xb767e4ab733c92e4ULL,271,(long long)0xa0d9d4d6b9f8e433ULL,36,(long long)0x78a53115ce425271ULL,(long long)0xf935e75dcebeca55ULL,(long long)0x739637aca3bc1bf3ULL,236,(long long)0xe7d50a5b7e6daccaULL,(long long)0xee7f5b69ee9c1addULL,252,22,(long long)0x25c83664fa34fe7fULL,91,(long long)0xf7db9f1015352a64ULL,-278,(long long)0x79999279da2be783ULL,(long long)0x5d9dd8fa4cc0ed7eULL,(long long)0xd96c22345b730bULL,69,(long long)0xe6a3afd37b283bacULL,(long long)0x19ec1a8db15a5002ULL,-248,(long long)0xce505fb6f6b4ba87ULL,-191,-206,-43,245,110,-52,(long long)0x2f2bc812b3be3da3ULL,73,(long long)0x2c9da98abedb6e4dULL,(long long)0x5355f3fffe97ff5cULL,(long long)0xff35c63e6580d67dULL,213,(long long)0xd92a4beacbf41b8fULL,(long long)0x2bc8fc0abb729555ULL,197,122,(long long)0x1c10c9ab252a7f0aULL,-210,(long long)0xb27e89e2a1699ceULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v9 = ap_ld_u32((char *)G + ((v27 & 15) * 8 + 0));
  v28 = v20 ^ ap_set(1, 58988);
  v26 = ap_addi_u64(v29, 0);
  for (int i3 = 0; i3 < nloop; i3++) {
    v26 = ap_or_u4(v17, v29);
    v14 = ap_xnor_u16(v17, v25);
    v1 = ap_vcast_vi16_from_vu16(v28);
    v6 = ap_shr_i4(v3, (v20) & 7);
  }
  v27 = ap_add_u4(v25, v28);
  for (int i8 = 0; i8 < nlim; i8++) {
    v12 = ap_div_u4(v20, ((v11) & 7) | 1);
    v17 = ap_vcast_vu32_from_vi32(v28);
    v19 = v20 ^ ap_set(3, 41258);
    v10 = ap_ld_be32((char *)G + (((v28 & 7) * 8) + 0));
  }
  v0 = ap_addi_u4(v18, -305419896);
  { long long ix = 124; for (int j = 0; j < 27; j++) { v11 = ap_add_i64(v6, ap_ldpi_i32((char *)G, &ix, -1)); v22 = ap_add_i32(v9, j); } }
  v28 = ap_shl_i8(v24, (v3) & 7);
  for (int i15 = 0; i15 < 8; i15++) {
    v22 = ap_nor_u8(v5, v23);
    ap_st_u128((char *)G + (v25 & 3) * 16, q3);
    v0 = ap_ld_be32((char *)G + (((v12 & 7) * 8) + 0));
    v20 = ap_cmov_ne_i64(v9, v25, v2);
    v17 = ap_dot_acc_vi32(v22, v14, v4);
    v5 = ap_dot_vu8(v3, v16);
    v15 = ap_vreduce_min_vi32(v29);
    q0 = ap_ld_u128((char *)G + (v24 & 3) * 16);
    v9 = ap_add_u64(v27, v21);
    ;
  }
  v21 = ap_nand_i32(v10, v10);
  v21 = ap_slice(v26, 56, 54);
  v3 = ap_slice(v5, 9, 7);
  v21 = ap_sub_u8(v19, v27);
  v12 = ap_shl_i16(v9, (v21) & 7);
  v14 = ap_slice(v26, 37, 27);
  { long long ix = 0; for (int j = 0; j < 11; j++) { v14 = ap_sub_i64(v26, ap_ldpi_i32((char *)G, &ix, 2)); v6 = ap_xor_i64(v24, j); } }
  v4 = ap_vsub_vi16(v5, v21);
  v9 = ap_xor_u8(v9, v27);
  { long long ix = 127; for (int j = 0; j < 4; j++) { v10 = ap_xor_i64(v2, ap_ldpi_i8((char *)G, &ix, -3)); v1 = ap_add_i32(v19, j); } }
  v22 = ap_vcast_vi8_from_vu8(v2);
  v19 = ap_dot_acc_vi32(v19, v21, v2);
  v25 = ap_and_i64(v29, v25);
  for (int i37 = 0; i37 < 33; i37++) {
    v9 = ap_add_u16(v1, v10);
    v15 = ap_nor_u4(v27, v24);
    v7 = ap_sub_u64(v21, v21);
    v6 = ap_and_u16(v12, v29);
  }
  for (int i41 = 0; i41 < nlim; i41++) {
    v9 = ap_ld_i16((char *)G + ((v9 & 7) * 8 + 0));
    v0 = ap_vcast_vi8_from_vu8(v17);
    { long long ix = 56; v27 = ap_xor_i64(v0, ap_ldpi_u8((char *)G, &ix, -3)); v11 = ap_add_i64(v10, ix); }
    v19 = ap_shr_i8(v14, (v26) & 7);
    ;
  }
  { long long ix = 0; for (int j = 0; j < 30; j++) { v19 = ap_mul_i64(v6, ap_ldpi_u8((char *)G, &ix, 2)); v8 = ap_xor_i64(v13, j); } }
  v1 = ap_and_i16(v16, v14);
  v4 = ap_div_u32(v24, ((v3) & 7) | 1);
  for (int i48 = 0; i48 < nlim; i48++) {
    v28 = ap_add_i32(v2, v26);
    v1 = ap_vreduce_add_vi4(v16);
    v19 = ap_xor_u8(v7, v12);
    v1 = ap_or_u8(v28, v28);
    v24 = ap_ld_u8((char *)G + ((v23 & 3) * 8 + 4));
    { long long ix = 48; v19 = ap_xor_i64(v16, ap_ldpi_u16((char *)G, &ix, 3)); v20 = ap_add_i64(v27, ix); }
    v22 = ap_and_i4(v23, v29);
    v14 = ap_nor_u4(v11, v25);
    v21 = ap_nor_i16(v2, v27);
    v11 = ap_shl_u4(v29, (v27) & 7);
  }
  v15 = ap_cmov_ge_u16(v1, v6, v1);
  for (int i59 = 0; i59 < nloop; i59++) {
    v7 = ap_cmov_ne_u8(v26, v11, v21);
    v22 = ap_add_u64(v19, v4);
    v8 = ap_and_i8(v14, v23);
    v2 = ap_div_u32(v18, ((v16) & 7) | 1);
    v21 = ap_xnor_u32(v2, v1);
    v15 = ap_slice(v14, 51, 36);
    v27 = ap_dot_vu32(v2, v19);
    v7 = v7 ^ ap_set(2, 40781);
  }
  v12 = ap_vreduce_add_vu4(v5);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
