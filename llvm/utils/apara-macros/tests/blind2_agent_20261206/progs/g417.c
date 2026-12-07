#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[40]; int nloop = 14, nlim = 2;
static const long long INIT[52] = {-8,-254,(long long)0x76528f05a73d4546ULL,(long long)0x141e4d7d6340eb31ULL,(long long)0x154e79362eaf842ULL,(long long)0x41259f335a41b583ULL,(long long)0xe7c9b42c6b3b0695ULL,(long long)0x6c240527ed30cbbULL,118,-187,143,(long long)0x25d3f4025da273f5ULL,(long long)0x86094caebac91b7dULL,(long long)0x478057e29a928fbaULL,-163,-9,(long long)0x312880d057eabc1dULL,(long long)0x7e9391799bdc0d1ULL,229,221,(long long)0x73efdf36b1f3d83ULL,(long long)0xae3b74c6b739ca6eULL,43,(long long)0xfc3a7753ae2556c6ULL,-62,(long long)0x5d0a34319ebe0ecULL,6,(long long)0x6852786763d77f7eULL,(long long)0xafa00e1834295665ULL,(long long)0xe0198d18a288b7f9ULL,(long long)0x448c2707a1ffb910ULL,(long long)0x664a2b4b76835e31ULL,246,(long long)0xeadf2f9e2e79cf59ULL,-223,-159,(long long)0xfd73376536dd8a9fULL,(long long)0xb50b7be0739a2a36ULL,(long long)0x48a5a437eedc27a3ULL,(long long)0x461595618541b7a3ULL,216,(long long)0xdbfa37d723a00e69ULL,(long long)0xb0b1738ef55ca86ULL,34,(long long)0x96c28f8c5f199f80ULL,(long long)0x3562301f430e3b50ULL,(long long)0xe7c8fad1317e163ULL,(long long)0x896ed8b7f9817eacULL,-30,-204,(long long)0x6090655ba7c9da66ULL,(long long)0x487040841390e559ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_sub_i8(v0, v2);
  v2 = ap_and_u64(v1, v3);
  v0 = ap_add_i4(v1, v2);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_xor_u8(v0, v2);
  v0 = ap_nand_i16(v1, v2);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29], v30 = INIT[30], v31 = INIT[31], v32 = INIT[32], v33 = INIT[33], v34 = INIT[34], v35 = INIT[35];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v28 = ap_vreduce_add_vi8(v13);
  for (int i1 = 0; i1 < nloop; i1++) {
    v23 = (ap_word)((unsigned long long)(v11) * (unsigned long long)(v9) + 128ULL);
    v35 = ap_add_i32(v9, v11);
    v2 = ap_nor_i8(v33, v31);
    v0 = ap_cmov_lt_i16(v26, v26, v32);
    v35 = ap_cmov_ne_u32(v27, v33, v2);
    v9 = ap_cmov_le_i8(v19, v34, v32);
    v3 = (ap_word)((unsigned long long)(v35) * (unsigned long long)(v19) + 127ULL);
    v9 = ap_xor_i64(v9, v8);
    v25 = ap_and_u64(v19, v27);
    v28 = ap_cmov_ge_i4(v34, v35, v3);
    ;
  }
  v18 = (ap_word)((unsigned long long)(v2) * (unsigned long long)(v32) + 127ULL);
  v31 = ap_vreduce_min_vu32(v23);
  v34 = ap_pack_64_32(v16, v20);
  v6 = ap_vmul_vu32(v6, v3);
  v19 = ap_mul_i8(v14, v17);
  v5 = (ap_word)((unsigned long long)(v30) * (unsigned long long)(v26) + 1ULL);
  { long long ix = 0; for (int j = 0; j < 12; j++) { v29 = ap_sub_i64(v7, ap_ldpi_i16((char *)G, &ix, 2)); v32 = ap_add_i32(v29, j); } }
  v11 = ap_cmov_eq_i8(v15, v19, v3);
  { long long ix = 0; for (int j = 0; j < 22; j++) { v12 = ap_sub_i64(v13, ap_ldpi_i32((char *)G, &ix, 1)); v30 = ap_add_i32(v25, j); } }
  v23 = ap_vreduce_min_vu4(v3);
  { long long ix = 0; for (int j = 0; j < 22; j++) { v8 = ap_sub_i64(v34, ap_ldpi_i8((char *)G, &ix, 1)); v32 = ap_xor_i64(v23, j); } }
  for (int i22 = 0; i22 < 16; i22++) {
    v29 = ap_cmov_ge_u8(v14, v30, v35);
    v16 = (ap_word)((unsigned long long)(v14) * (unsigned long long)(v20) + 65535ULL);
    v16 = ap_vreduce_max_vu32(v33);
    v10 = ap_vreduce_max_vi16(v25);
    ;
  }
  for (int i26 = 0; i26 < nlim; i26++) {
    v0 = ap_vreduce_add_vu16(v2);
    v18 = ap_mul_u4(v2, v15);
    v16 = ap_ld_u8((char *)G + ((v3 & 15) * 8 + 6));
    v27 = ap_mul_i4(v10, v2);
    v14 = ap_xnor_u64(v17, v13);
    ;
  }
  for (int i31 = 0; i31 < nloop; i31++) {
    v35 = ap_cmov_eq_u8(v25, v0, v9);
    ap_st_u8((char *)G + ((v0 & 7) * 8 + 1), v33);
    v26 = ap_cmov_ne_u8(v17, v3, v6);
    v9 = (ap_word)((unsigned long long)(v29) * (unsigned long long)(v2) + 1ULL);
    v16 = ap_vmul_vi8(v32, v23);
    v29 = ap_ld_be64((char *)G + (((v21 & 7) * 8) + 0));
  }
  for (int i37 = 0; i37 < nloop; i37++) {
    v30 = ap_cmov_le_i64(v28, v15, v16);
    v18 = ap_vsub_vu16(v25, v9);
    v24 = ap_cmov_le_u8(v7, v26, v9);
    v16 = ap_abs_vu32(v13);
    v16 = ap_ld_be32((char *)G + (((v14 & 7) * 8) + 0));
    v30 = ap_cmov_le_u8(v16, v14, v15);
    v6 = ap_add_u32(v0, v30);
    v6 = (ap_word)((unsigned long long)(v32) * (unsigned long long)(v32) + 65535ULL);
    v1 = (ap_word)((unsigned long long)(v18) * (unsigned long long)(v21) + 100ULL);
    v10 = ap_vreduce_max_vu4(v23);
  }
  v11 = ap_div_i8(v26, ((v11) & 7) | 1);
  v0 = ap_xor_u8(v9, v34);
  v8 = ap_add_i64(v5, v35);
  v6 = ap_vadd_rep_vu8(v7, v16);
  v34 = ap_div_u4(v26, ((v25) & 7) | 1);
  v7 = ap_vreduce_max_vu8(v22);
  v0 = ap_vreduce_min_vu32(v27);
  v14 = ap_vsub_rep_vu16(v24, v29);
  v1 = ap_or_u32(v7, v19);
  v18 = ap_abs_vu8(v11);
  for (int i57 = 0; i57 < nlim; i57++) {
    v24 = (ap_word)((unsigned long long)(v19) * (unsigned long long)(v20) + 1ULL);
    v28 = (ap_word)((unsigned long long)(v21) * (unsigned long long)(v20) + 128ULL);
    v6 = ap_vadd_rep_vu8(v5, v23);
    v28 = ap_vreduce_min_vu16(v16);
    v23 = ap_nor_u32(v3, v11);
    v21 = (ap_word)((unsigned long long)(v22) * (unsigned long long)(v22) + 1ULL);
    v27 = (ap_word)((unsigned long long)(v10) * (unsigned long long)(v16) + 100ULL);
    q0 = ap_ld_u128((char *)G + (v1 & 3) * 16);
    v17 = ap_cmov_ne_u8(v31, v31, v9);
    v9 = (ap_word)((unsigned long long)(v23) * (unsigned long long)(v7) + 255ULL);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29; OUT[30] = v30; OUT[31] = v31; OUT[32] = v32; OUT[33] = v33; OUT[34] = v34; OUT[35] = v35;
  OUT[36] = q0[0] ^ q1[1]; OUT[37] = q2[0] ^ (q3[1] >> 3); return 0; }
