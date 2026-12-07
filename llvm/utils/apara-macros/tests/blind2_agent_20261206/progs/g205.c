#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[28]; int nloop = 15, nlim = 34;
static const long long INIT[40] = {179,-70,230,(long long)0xbcebbae73266a721ULL,-171,-93,(long long)0x526b99d7baaaefdeULL,-294,(long long)0xa06489a452d564e7ULL,43,(long long)0x9b0b0e1814ffb8ffULL,(long long)0x4e0b04b7390caaa1ULL,(long long)0x885673e1febf09efULL,-158,250,(long long)0x7a4f43861d82b46bULL,12,10,-226,(long long)0x999d4659ae6c7231ULL,(long long)0xabf238f480739a98ULL,137,(long long)0x11566916cc18ac8ULL,230,47,262,-35,(long long)0x864f445d7ff1c960ULL,243,(long long)0x77cd97b17c5588d4ULL,176,(long long)0x4d1c68cf75df213cULL,(long long)0x6815fb96f0c4d4c3ULL,13,(long long)0x9151d715dc40b4dbULL,(long long)0x534307d7216df3b3ULL,(long long)0x9e9cece52bcf45d5ULL,-220,-299,(long long)0xbac9c34e45e1b5e9ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_xor_i64(v2, v2);
  v1 = ap_nor_u16(v0, v0);
  v2 = ap_sub_u64(v3, v1);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v19 = ap_vreduce_max_vu4(v12);
  for (int i1 = 0; i1 < nloop; i1++) {
    v17 = (ap_word)((unsigned long long)(v22) * (unsigned long long)(v7) + 127ULL);
    v6 = ap_ld_i32((char *)G + ((v20 & 15) * 8 + 0));
    v19 = ap_vmul_vi32(v9, v2);
    v16 = ap_ld_be32((char *)G + (((v14 & 7) * 8) + 0));
    v6 = (ap_word)((unsigned long long)(v5) * (unsigned long long)(v15) + 305419896ULL);
    v2 = ap_sub_u4(v22, v14);
    v2 = ap_and_i8(v2, v5);
    v16 = ap_or_i32(v14, v10);
    v15 = ap_slice(v18, 23, 16);
    v1 = ap_slice(v1, 36, 32);
  }
  v8 = ap_add_u4(v17, v20);
  v16 = ap_xor_i64(v7, H[(v11 & 31)]);
  for (int i13 = 0; i13 < nlim; i13++) {
    v20 = v15 ^ ap_set(7, 30007);
    if ((v23 & 3) == 0) { v16 = ap_add_i64(v17, v18); } else { v15 = ap_xor_i64(v10, v23); }
    v12 = ap_sub_i8(v22, v7);
    q2[0] = v9; v22 = ap_xor_i64(q0[1], v5);
    v8 = ap_xor_u32(v6, v7);
    v16 = ap_vcast_vi8_from_vu8(v3);
    if ((v6 & 1) == 0) { v22 = ap_add_i64(v18, v14); } else { v0 = ap_xor_i64(v22, v15); }
    ;
  }
  v13 = ap_vcast_vu32_from_vi32(v13);
  for (int i21 = 0; i21 < 33; i21++) {
    v20 = ap_vreduce_max_vu16(v22);
    v1 = ap_xnor_u16(v2, v13);
    v14 = ap_nor_i4(v12, v11);
    v14 = (ap_word)((unsigned long long)(v10) * (unsigned long long)(v1) + 128ULL);
    v3 = ap_vreduce_add_vi32(v8);
    ;
  }
  v8 = ap_pack_64_32(v14, v9);
  v22 = ap_div_u64(v11, ((v6) & 7) | 1);
  { long long ix = 0; for (int j = 0; j < 16; j++) { v4 = ap_sub_i64(v19, ap_ldpi_u16((char *)G, &ix, 2)); v3 = ap_add_i32(v20, j); } }
  { long long ix = 0; for (int j = 0; j < 26; j++) { v19 = ap_sub_i64(v11, ap_ldpi_i16((char *)G, &ix, 2)); v23 = ap_add_i32(v5, j); } }
  { long long ix = 126; for (int j = 0; j < 4; j++) { v4 = ap_xor_i64(v0, ap_ldpi_i16((char *)G, &ix, -1)); v12 = ap_add_i32(v10, j); } }
  { long long ix = 124; for (int j = 0; j < 10; j++) { v16 = ap_mul_i64(v10, ap_ldpi_u32((char *)G, &ix, -3)); v9 = ap_add_i32(v10, j); } }
  v1 = ap_cmov_le_i16(v20, v15, v10);
  v15 = ap_vreduce_max_vu16(v22);
  { long long ix = 0; for (int j = 0; j < 29; j++) { v2 = ap_add_i64(v7, ap_ldpi_u32((char *)G, &ix, 1)); v16 = ap_xor_i64(v22, j); } }
  v21 = ap_xnor_i16(v16, v0);
  for (int i36 = 0; i36 < nloop; i36++) {
    v7 = ap_addi_i32(v13, 305419896);
    v3 = ap_ld_u8((char *)G + ((v5 & 3) * 8 + 0));
    v9 = ap_vmul_rep_vu16(v2, v19);
    v0 = ap_ld_be32(H + ((v1 & 7) * 4));
    v13 = ap_sub_u8(v22, v10);
    v13 = ap_ld_u16((char *)G + ((v10 & 7) * 8 + 4));
    v14 = ap_vcast_vu8_from_vi8(v0);
    v21 = ap_vcast_vi16_from_vu16(v21);
    v21 = ap_vadd_rep_vi32(v1, v2);
    v19 = ap_add_u8(v11, v8);
    ;
  }
  v4 = ap_pack_64_32(v20, v22);
  for (int i47 = 0; i47 < nloop; i47++) {
    v7 = ap_slice(v14, 3, 1);
    v21 = ap_addi_i64(v22, -32768);
    if ((v7 & 7) == 1) { v3 = ap_add_i64(v19, v17); } else { v2 = ap_xor_i64(v14, v17); }
    v7 = ap_xor_i16(v18, v20);
  }
  { long long ix = 0; for (int j = 0; j < 10; j++) { v8 = ap_sub_i64(v4, ap_ldpi_u32((char *)G, &ix, 3)); v12 = ap_add_i32(v11, j); } }
  v1 = ap_ld_be64((char *)G + (((v1 & 7) * 8) + 0));
  v4 = ap_slice(v19, 15, 12);
  v20 = ap_mul_i4(v5, v16);
  { long long ix = 0; for (int j = 0; j < 5; j++) { v11 = ap_xor_i64(v11, ap_ldpi_i64((char *)G, &ix, 3)); v8 = ap_xor_i64(v4, j); } }
  v18 = ap_vadd_rep_vu8(v13, v0);
  for (int i57 = 0; i57 < 12; i57++) {
    ap_st_u16((char *)G + ((v13 & 3) * 8 + 6), v5);
    v6 = ap_cmov_le_i4(v10, v12, v3);
    v4 = ap_vreduce_max_vu8(v12);
    ap_st_u8((char *)G + ((v8 & 3) * 8 + 5), v3);
    ;
  }
  v16 = ap_mul_i8(v0, v23);
  v13 = ap_ld_be32((char *)G + (((v18 & 7) * 8) + 0));
  v20 = ap_vsub_rep_vi8(v12, v13);
  v17 = ap_sub_i64(v0, v6);
  v8 = (ap_word)((unsigned long long)(v8) * (unsigned long long)(v18) + 0ULL);
  v1 = ap_nor_u32(v1, v0);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
