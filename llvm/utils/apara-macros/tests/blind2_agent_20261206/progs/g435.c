#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[28]; int nloop = 40, nlim = 19;
static const long long INIT[40] = {(long long)0xb122c6289d0e5cbeULL,194,(long long)0x88470a26fddc09dbULL,(long long)0x8fc5e0c4f724c89cULL,(long long)0x76f25ee511c44c0aULL,(long long)0x6539cf39d89eb364ULL,(long long)0x894536aef07eeb8dULL,85,(long long)0xc33757120fdb3991ULL,-200,(long long)0x917c60ade5de3eb4ULL,(long long)0x90785042d4165405ULL,(long long)0xb3c4318e62b5129ULL,(long long)0x584ceb02492bc0e5ULL,(long long)0xaed90ad69e06ad6dULL,(long long)0xf05547a231d112c0ULL,172,-240,(long long)0xaefbf9c2533183a8ULL,(long long)0xf68727835401e12eULL,-66,-128,(long long)0xf5816da921f6463ULL,-2,(long long)0xf8476635cb7be206ULL,(long long)0x16538776bcfcba4fULL,(long long)0xdbd6f27395073406ULL,(long long)0x16bf40fb4d2f5ed7ULL,276,(long long)0xb0f4935e3c012a70ULL,(long long)0xfb2f602b492b25a9ULL,(long long)0x3b3778df9d8df03cULL,-128,-11,(long long)0x1946215d2884ffc4ULL,-148,(long long)0x1a97fd493fe12cd6ULL,(long long)0xba7a5e85c7cc301fULL,(long long)0x6202e12cd6c96a6fULL,57};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_or_i4(v0, v3);
  v0 = ap_sub_i64(v0, v0);
  v0 = ap_nor_u4(v1, v1);
  v2 = ap_add_u64(v1, v2);
  v3 = ap_nand_u8(v2, v1);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_mul_u16(v2, v1);
  v0 = ap_xor_i4(v0, v1);
  v0 = ap_xnor_i8(v3, v0);
  v3 = ap_add_i32(v2, v2);
  v3 = ap_xor_u64(v1, v3);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v5 = ap_nor_i64(v4, v6);
  for (int i1 = 0; i1 < 12; i1++) {
    v4 = ap_add_u16(v11, v14);
    v0 = ap_dot_acc_vi8(v22, v2, v5);
    v21 = ap_cmov_eq_i4(v4, v3, v23);
    v22 = ap_vreduce_mul_vi32(v21);
  }
  v20 = ap_mul_i4(v14, v11);
  v18 = ap_shr_u8(v15, (v0) & 7);
  v9 = ap_or_u8(v4, v17);
  for (int i8 = 0; i8 < nloop; i8++) {
    v12 = ap_ld_i32((char *)G + ((v2 & 3) * 8 + 4));
    v15 = (ap_word)((unsigned long long)(v8) * (unsigned long long)(v22) + 1ULL);
    v23 = ap_sub_i16(v22, v14);
    v3 = ap_addi_u16(v6, -305419896);
    v1 = ap_add_u8(v14, v15);
    v23 = ap_vsub_vi32(v7, v20);
    v14 = ap_cmov_gt_i16(v23, v23, v13);
    v17 = ap_abs_vi4(v1);
  }
  { long long ix = 0; for (int j = 0; j < 6; j++) { v10 = ap_sub_i64(v16, ap_ldpi_i64((char *)G, &ix, 2)); v3 = ap_xor_i64(v0, j); } }
  v10 = ap_sub_i8(v18, v10);
  v19 = (ap_word)((unsigned long long)(v12) * (unsigned long long)(v3) + 65535ULL);
  v2 = v7 ^ ap_set(0, 15325);
  v11 = (ap_word)((unsigned long long)(v3) * (unsigned long long)(v22) + 65535ULL);
  { long long ix = 0; for (int j = 0; j < 12; j++) { v3 = ap_mul_i64(v10, ap_ldpi_i32((char *)G, &ix, 2)); v6 = ap_add_i32(v2, j); } }
  v1 = ap_cmov_eq_i8(v6, v17, v20);
  v3 = ap_vreduce_min_vu32(v22);
  v18 = ap_cmov_eq_u32(v5, v3, v16);
  v7 = ap_vsub_rep_vu8(v6, v20);
  { long long ix = 0; for (int j = 0; j < 12; j++) { v4 = ap_xor_i64(v5, ap_ldpi_u16((char *)G, &ix, 2)); v7 = ap_add_i32(v2, j); } }
  v13 = ap_cmov_gt_i8(v14, v16, v5);
  v8 = ap_xnor_i4(v3, v18);
  for (int i29 = 0; i29 < nloop; i29++) {
    q1 = ap_ld_u128((char *)G + (v0 & 3) * 16);
    v7 = ap_cmov_le_u8(v0, v1, v23);
    v5 = ap_addi_u32(v14, 65535);
    v23 = ap_ld_be32(H + ((v5 & 7) * 4));
    v9 = ap_xor_u64(v11, v16);
    v19 = ap_sub_i64(v6, v5);
    ap_st_u32((char *)G + ((v10 & 7) * 8 + 4), v19);
    v14 = ap_xor_i64(v1, v0);
    v16 = ap_or_i32(v14, v23);
    v16 = ap_cmov_lt_i32(v1, v16, v21);
  }
  for (int i39 = 0; i39 < 8; i39++) {
    v14 = ap_cmov_eq_u8(v19, v23, v16);
    v8 = ap_cmov_eq_i32(v4, v19, v22);
    v22 = ap_dot_acc_vi8(v18, v12, v16);
    v22 = ap_cmov_le_u8(v23, v14, v11);
    v9 = ap_pack_64_32(v10, v3);
    ;
  }
  { long long ix = 0; for (int j = 0; j < 29; j++) { v20 = ap_add_i64(v12, ap_ldpi_i16((char *)G, &ix, 2)); v17 = ap_xor_i64(v19, j); } }
  v20 = ap_vreduce_max_vu16(v2);
  { long long ix = 0; for (int j = 0; j < 26; j++) { v17 = ap_add_i64(v2, ap_ldpi_i32((char *)G, &ix, 1)); v1 = ap_xor_i64(v0, j); } }
  { long long ix = 0; for (int j = 0; j < 7; j++) { v18 = ap_mul_i64(v23, ap_ldpi_u32((char *)G, &ix, 3)); v21 = ap_xor_i64(v4, j); } }
  { long long ix = 126; for (int j = 0; j < 27; j++) { v8 = ap_mul_i64(v3, ap_ldpi_i16((char *)G, &ix, -2)); v4 = ap_xor_i64(v21, j); } }
  v15 = ap_and_u64(v1, v16);
  { long long ix = 126; for (int j = 0; j < 11; j++) { v3 = ap_add_i64(v23, ap_ldpi_u16((char *)G, &ix, -3)); v22 = ap_xor_i64(v18, j); } }
  for (int i51 = 0; i51 < nlim; i51++) {
    v17 = ap_cmov_le_i4(v13, v23, v8);
    v3 = ap_sub_u64(v23, v3);
    v8 = ap_xor_u8(v18, v8);
    v23 = (ap_word)((unsigned long long)(v23) * (unsigned long long)(v12) + 128ULL);
    v16 = ap_ld_be32((char *)G + (((v13 & 7) * 8) + 0));
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
