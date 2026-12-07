#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[34]; int nloop = 3, nlim = 2;
static const long long INIT[46] = {(long long)0xb48438b5c41f9dfdULL,-16,(long long)0x3fb81d2706e55426ULL,(long long)0x6b68b48ebf13c171ULL,(long long)0xcd68615c80690847ULL,(long long)0xaf371d87d8a8f065ULL,111,(long long)0xfebddf88d1a6bffULL,(long long)0xe014be00caa7e9bfULL,(long long)0xb4a02517e1ff83abULL,(long long)0xf4873115cd425ec3ULL,38,(long long)0xb730d88fe1e8a4aaULL,16,(long long)0xf09529af81dda9daULL,-155,118,44,(long long)0x925b1ec95f4807bcULL,(long long)0xbd27b4f2c0855ac9ULL,(long long)0x7a2c3b72f5a2224aULL,(long long)0x1520627c63d6f69ULL,-56,(long long)0xf517a77536be6e68ULL,(long long)0x5c15cfd1f515f751ULL,(long long)0xc95613ef1071e6daULL,(long long)0x9a98f4d0bf5da6ccULL,245,(long long)0x400b49322125fd8aULL,56,(long long)0x1817d0235502bfbdULL,292,43,(long long)0xfd9399c0c0d64421ULL,(long long)0xbea12ba57797b9dcULL,(long long)0xdd00e8fa212f8fcULL,17,(long long)0xfc9e4dc6bf89b655ULL,196,(long long)0x8676b326906e6a67ULL,112,(long long)0xf5b67503f391361aULL,100,(long long)0x405cf5d4fed259c3ULL,-187,-249};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_xor_u4(v0, v1);
  v0 = ap_or_i64(v3, v3);
  v2 = ap_xnor_i32(v1, v2);
  v3 = ap_add_u16(v3, v3);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v7 = ap_nand_i32(v15, v10);
  { ap_u256 w = ap_ld_u256((char *)G + (v19 & 1) * 32); w[0] = v23; ap_st_u256((char *)G + (v18 & 1) * 32, w); v18 = ap_pack_64_16(w); }
  v5 = ap_xor_u64(v29, v17);
  v9 = ap_shl_i32(v13, (v11) & 7);
  v0 = ap_sub_u32(v6, v18);
  v14 = ap_dot_vi16(v27, v16);
  v8 = ap_dot_vu32(v5, v0);
  v3 = ap_vreduce_max_vu8(v16);
  v22 = ap_sub_u16(v28, v9);
  v3 = ap_nor_i64(v24, v29);
  { long long ix = 80; v27 = ap_xor_i64(v20, ap_ldpi_u8((char *)G, &ix, -2)); v0 = ap_add_i64(v27, ix); }
  v1 = ap_add_u32(v6, v17);
  v29 = ap_shr_u8(v0, (v16) & 7);
  v10 = ap_shl_i64(v10, (v3) & 7);
  v26 = ap_dot_acc_vi32(v9, v14, v3);
  v21 = ap_nor_i64(v6, v15);
  v2 = ap_mul_i64(v13, v14);
  v24 = ap_vsub_rep_vu16(v28, v4);
  v15 = ap_xnor_u4(v25, v27);
  q3[0] = v19; v7 = ap_xor_i64(q1[0], v24);
  v25 = ap_dot_acc_vu32(v4, v9, v7);
  v3 = ap_dot_vu8(v10, v15);
  for (int i22 = 0; i22 < 1; i22++) {
    v29 = ap_addi_i8(v9, 1);
    v10 = ap_div_u16(v4, ((v4) & 7) | 1);
    v9 = (ap_word)((unsigned long long)(v12) * (unsigned long long)(v27) + 100ULL);
    q1 = ap_ld_u128((char *)G + (v13 & 3) * 16);
    v6 = ap_or_i32(v6, v17);
  }
  v9 = ap_vadd_vi32(v12, v29);
  ap_st_i8((char *)G + ((v1 & 15) * 8 + 0), v11);
  v14 = ap_vreduce_min_vu16(v28);
  v6 = ap_nor_i32(v6, v27);
  ap_st_i64((char *)G + ((v7 & 15) * 8 + 0), v2);
  v18 = ap_xnor_i16(v15, v23);
  v28 = ap_slice(v13, 16, 7);
  v12 = ap_addi_u8(v15, -100);
  v7 = ap_pack_64_32(v10, v12);
  ap_st_u64((char *)G + ((v0 & 7) * 8 + 0), v13);
  v15 = ap_slice(v0, 12, 2);
  v4 = ap_mul_i64(v1, v27);
  v20 = ap_vreduce_min_vi8(v8);
  v24 = ap_slice(v20, 33, 2);
  for (int i41 = 0; i41 < nlim; i41++) {
    v1 = ap_cmov_ne_i8(v8, v9, v19);
    v24 = ap_shr_i32(v16, (v3) & 7);
    v14 = ap_xor_u16(v10, v25);
    v15 = (ap_word)((unsigned long long)(v11) * (unsigned long long)(v7) + 0ULL);
    v16 = ap_cmov_lt_i8(v25, v4, v27);
    v2 = ap_vsub_rep_vu16(v1, v22);
    ;
  }
  if (v23 != -3) {
    v21 = ap_nand_i4(v28, v26);
    v3 = ap_addi_u64(v24, 1);
    v25 = ap_and_i64(v20, v9);
  } else {
    v13 = ap_cmov_eq_u32(v2, v12, v0);
    v17 = ap_slice(v24, 13, 5);
  }
  v20 = ap_abs_vi4(v14);
  q1 = ap_ld_u128((char *)G + (v24 & 3) * 16);
  v21 = v1 ^ ap_set(2, 26260);
  v25 = (ap_word)((unsigned long long)(v2) * (unsigned long long)(v3) + 305419896ULL);
  v13 = ap_ld_u64((char *)G + ((v16 & 7) * 8 + 0));
  v18 = v7 ^ ap_set(6, 16957);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
