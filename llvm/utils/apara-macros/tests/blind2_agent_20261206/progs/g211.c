#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[34]; int nloop = 24, nlim = 1;
static const long long INIT[46] = {(long long)0xa1d07b60ec574fe5ULL,(long long)0xd86ab5edeba3baabULL,282,-165,(long long)0x98a58b396ced0b4dULL,-118,(long long)0xa764b4eeb1292e79ULL,(long long)0xf6da39ea36c0fe4eULL,65,(long long)0x725ecee0e6dd1495ULL,(long long)0xe70965313df7b1a3ULL,183,235,(long long)0x621f4f28a98d36a5ULL,(long long)0x3ffede6311d487a7ULL,(long long)0x1aafdeaa6998cba2ULL,3,(long long)0x49cf6b9300aa8c68ULL,(long long)0xd5c23206447368cfULL,(long long)0x69919886b9a40841ULL,244,-20,143,(long long)0x4bdbb2703f2b0e72ULL,(long long)0xbd93eb775a1d2daeULL,(long long)0xa432d5c5afd601aeULL,276,(long long)0xaf43b19f3e326888ULL,249,41,(long long)0xf8d731b0084623c4ULL,100,(long long)0xf3719da9a1977276ULL,(long long)0x4645ff4382c1781bULL,(long long)0xc2dde2e3b88785c8ULL,-36,(long long)0xd3a306690a8c0caaULL,(long long)0xaa6a06d9c426fd49ULL,-86,(long long)0x46e3efca7b3d9659ULL,(long long)0x43195045dee3dd09ULL,(long long)0x25775270ca3fbf0bULL,-93,(long long)0x70c7ee1f8c2046a2ULL,-112,(long long)0x84fa3cb241e76deaULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_xor_u4(v2, v2);
  v0 = ap_mul_u4(v3, v2);
  v1 = ap_or_u16(v1, v3);
  v1 = ap_mul_u64(v3, v3);
  v1 = ap_and_i4(v2, v2);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  { long long ix = 0; for (int j = 0; j < 5; j++) { v4 = ap_add_i64(v18, ap_ldpi_i32((char *)G, &ix, 3)); v27 = ap_add_i32(v14, j); } }
  for (int i1 = 0; i1 < 8; i1++) {
    v25 = ap_cmov_ge_u16(v6, v19, v9);
    v16 = ap_nand_u16(v12, v21);
    v15 = ap_add_u8(v22, v18);
    v29 = ap_addi_u8(v7, 128);
    v0 = ap_vcast_vu8_from_vi8(v21);
  }
  for (int i6 = 0; i6 < nloop; i6++) {
    if ((v18 & 15) != 1) { v6 = ap_add_i64(v7, v3); } else { v24 = ap_xor_i64(v14, v7); }
    v22 = (ap_word)((unsigned long long)(v8) * (unsigned long long)(v12) + 1ULL);
    v19 = ap_or_i64(v6, v11);
    ap_st_u32((char *)G + ((v5 & 7) * 8 + 0), v29);
    v23 = ap_vreduce_min_vu8(v13);
    v12 = ap_slice(v26, 37, 26);
    v8 = ap_or_u4(v26, v27);
    v17 = ap_sub_i4(v17, v21);
    v6 = ap_or_i8(v7, v3);
  }
  v21 = ap_and_u32(v22, v2);
  for (int i16 = 0; i16 < nlim; i16++) {
    v15 = ap_mul_u8(v10, v25);
    v14 = ap_nand_i4(v15, v20);
    v23 = ap_cmov_ge_i4(v19, v4, v12);
    v24 = ap_ld_be32((char *)G + (((v17 & 7) * 8) + 0));
    v23 = ap_nand_u16(v17, v20);
    v2 = ap_shr_u4(v8, (v19) & 7);
    v4 = ap_nor_i8(v20, v15);
    ;
  }
  { long long ix = 0; for (int j = 0; j < 14; j++) { v11 = ap_add_i64(v18, ap_ldpi_u16((char *)G, &ix, 3)); v4 = ap_add_i32(v26, j); } }
  v10 = ap_ld_i64((char *)G + ((v22 & 7) * 8 + 0));
  v8 = ap_shl_u32(v10, (v4) & 7);
  ap_st_u32((char *)G + ((v21 & 7) * 8 + 0), v14);
  for (int i27 = 0; i27 < nlim; i27++) {
    v8 = ap_shl_u64(v7, (v5) & 7);
    ap_st_i16((char *)G + ((v29 & 3) * 8 + 6), v5);
    v25 = ap_slice(v6, 17, 3);
    v12 = ap_or_i32(v11, v5);
    v24 = ap_or_i8(v11, v28);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
