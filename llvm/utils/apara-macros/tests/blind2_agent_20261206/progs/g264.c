#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[34]; int nloop = 27, nlim = 34;
static const long long INIT[46] = {(long long)0x5226af0e2aa6d40bULL,(long long)0xc1d10de7b9668789ULL,(long long)0xdfd048abd1bd7ce5ULL,(long long)0x176d51bcb2ea8f7bULL,(long long)0x99d655015de415c5ULL,-291,86,(long long)0x61e2c3125d465fdULL,-292,(long long)0x4691af83227ecb8dULL,(long long)0x335fd92f18158331ULL,(long long)0x681068939ae7ca60ULL,(long long)0xc86ea14243ec43a0ULL,63,-266,(long long)0xea5e8d8d5001b76ULL,(long long)0x1eb4058433cf4a4eULL,-47,253,-268,(long long)0x123b6241bb2bc0b4ULL,-219,261,(long long)0xb9c80f67e7beaf50ULL,(long long)0x20f9b04dcac5b5c2ULL,(long long)0xc8548cb25448c3a8ULL,(long long)0x3edc8c4c03446f6cULL,(long long)0xdf48e94ec758f1a6ULL,(long long)0x95a64b393ec082d1ULL,(long long)0xf987f149f59ec6e5ULL,-284,182,(long long)0xaeb67d82d55ee092ULL,(long long)0x4b25147a77cd11ebULL,189,270,(long long)0x19ff8664be074a5aULL,-273,(long long)0x43ddf022bb36356eULL,(long long)0xef56766dc64aec78ULL,(long long)0x2af16041f7bf01b4ULL,(long long)0xfda8d3cba8036a7fULL,(long long)0xc7481375964d1a94ULL,(long long)0x4d71322733d73fd6ULL,(long long)0xa214e6fa7a056c10ULL,(long long)0x8b6b29ad4b40a1beULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_or_i16(v3, v3);
  v0 = ap_sub_u64(v0, v2);
  v2 = ap_sub_i32(v1, v2);
  v3 = ap_add_u4(v2, v2);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_or_u4(v3, v0);
  v3 = ap_xor_u8(v1, v2);
  v1 = ap_mul_u64(v0, v3);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  { long long ix = 126; for (int j = 0; j < 19; j++) { v3 = ap_xor_i64(v25, ap_ldpi_u16((char *)G, &ix, -1)); v14 = ap_xor_i64(v4, j); } }
  v27 = ap_mul_i32(v7, v9);
  v23 = ap_xor_u64(v5, v24);
  v17 = ap_nor_i64(v3, v17);
  { long long ix = 0; for (int j = 0; j < 10; j++) { v14 = ap_add_i64(v18, ap_ldpi_i32((char *)G, &ix, 3)); v25 = ap_xor_i64(v14, j); } }
  v25 = ap_vsub_vu8(v25, v19);
  v18 = ap_vadd_vi16(v4, v24);
  v23 = ap_xor_i4(v17, v17);
  ap_st_i64((char *)G + ((v16 & 15) * 8 + 0), v6);
  v2 = ap_vmul_rep_vi8(v3, v11);
  v3 = ap_slice(v9, 17, 16);
  v9 = ap_ld_i32((char *)G + ((v8 & 15) * 8 + 4));
  v4 = ap_dot_vi8(v10, v12);
  v20 = ap_vreduce_min_vi4(v1);
  v25 = ap_or_i32(v21, v10);
  v29 = ap_and_i16(v24, v13);
  v7 = ap_xnor_u16(v15, v8);
  v18 = h1(v12, v17);
  if ((v26 & 3) == 0) { v13 = ap_add_i64(v19, v10); } else { v23 = ap_xor_i64(v1, v18); }
  for (int i19 = 0; i19 < nlim; i19++) {
    v25 = ap_nand_u32(v15, v25);
    v17 = ap_sub_u4(v10, v15);
    v7 = ap_cmov_le_u16(v0, v0, v24);
    v29 = ap_xor_i8(v26, v19);
    v17 = ap_shl_u4(v9, (v15) & 7);
    v29 = ap_div_u32(v6, ((v7) & 7) | 1);
  }
  ap_st_u32((char *)G + ((v7 & 7) * 8 + 4), v13);
  v3 = ap_vcast_vu32_from_vi32(v27);
  v7 = ap_pack_64_32(v28, v22);
  v10 = ap_shr_u64(v3, (v19) & 7);
  v28 = (ap_word)((unsigned long long)(v15) * (unsigned long long)(v10) + 128ULL);
  v6 = ap_sub_u32(v20, v26);
  v28 = ap_div_u64(v15, ((v3) & 7) | 1);
  { ap_u256 w = ap_ld_u256((char *)G + (v24 & 1) * 32); w[0] = v23; ap_st_u256((char *)G + (v2 & 1) * 32, w); v0 = ap_pack_64_16(w); }
  for (int i33 = 0; i33 < nlim; i33++) {
    v3 = ap_nor_u16(v12, v26);
    v25 = ap_slice(v24, 5, 0);
    q3 = ap_ld_u128((char *)G + (v24 & 3) * 16);
    v5 = ap_addi_u64(v19, 5);
    if ((v21 & 1) != 0) { v1 = ap_add_i64(v24, v22); } else { v21 = ap_xor_i64(v4, v26); }
    v4 = ap_add_i4(v17, v16);
    v20 = ap_nand_u64(v17, v29);
    v27 = ap_vadd_vu8(v19, v1);
  }
  v19 = ap_ld_u32((char *)G + ((v24 & 7) * 8 + 0));
  v9 = ap_nand_u4(v3, v10);
  v11 = ap_div_i16(v23, ((v19) & 7) | 1);
  v7 = (ap_word)((unsigned long long)(v7) * (unsigned long long)(v2) + 0ULL);
  v14 = ap_ld_be32((char *)G + (((v13 & 7) * 8) + 0));
  v14 = ap_mul_i8(v8, v21);
  ap_st_u128((char *)G + (v8 & 3) * 16, q0);
  v22 = ap_pack_64_32(v3, v8);
  ap_st_u128((char *)G + (v1 & 3) * 16, q1);
  ap_st_u128((char *)G + (v26 & 3) * 16, q0);
  v22 = ap_dot_vi8(v1, v23);
  v23 = ap_add_i16(v9, v29);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
