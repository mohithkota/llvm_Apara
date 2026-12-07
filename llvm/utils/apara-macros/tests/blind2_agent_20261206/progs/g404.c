#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[28]; int nloop = 9, nlim = 33;
static const long long INIT[40] = {(long long)0x1860f88198c4aa39ULL,(long long)0xf6ebfd7b6561f0d2ULL,(long long)0xa7f46219e1eae307ULL,191,(long long)0x2dd8720501f0ee7cULL,-112,(long long)0x818edc33eac43156ULL,9,(long long)0x8e647434445e3decULL,(long long)0xef2a0a3856f45a17ULL,259,(long long)0xd68075c131b6d63ULL,(long long)0xfd7e7f396cd1e15eULL,(long long)0x9a2bff1e6de857f8ULL,(long long)0xd9ee9e8fdc67a9b1ULL,(long long)0xc785dde581dda346ULL,(long long)0x4bc4c45eb3db72bcULL,(long long)0x5205b71385cfec0fULL,(long long)0x40718897f0c2590cULL,128,-84,(long long)0x422119c86fdbb64eULL,(long long)0x327100a94ebb3455ULL,(long long)0x5ab43679248fb61bULL,(long long)0x2de0379fbef72a8ULL,(long long)0x1d1a1f696f7e5d48ULL,(long long)0xf754f6ee59c3c7b1ULL,(long long)0xe3791f16e2cd02fcULL,(long long)0xace5e243a9873baaULL,(long long)0x91979c364bd1ffc2ULL,(long long)0xf0597abda6d0aa01ULL,(long long)0xb6167828047385d8ULL,284,(long long)0x173e4ba98d32bce1ULL,139,(long long)0x688c31b21efa4235ULL,-172,(long long)0xc6d2744169073db7ULL,-43,-86};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_sub_i8(v0, v1);
  v0 = ap_xnor_u64(v3, v0);
  v3 = ap_nand_u16(v3, v3);
  v2 = ap_nor_i64(v2, v0);
  v2 = ap_xor_u32(v0, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < 8; i0++) {
    v0 = ap_addi_i16(v7, 1);
    v14 = ap_nand_i4(v22, v6);
    v12 = ap_addi_u64(v0, 100);
    v2 = ap_nand_i64(v21, v14);
    v14 = ap_vreduce_add_vu16(v21);
    v5 = (ap_word)((unsigned long long)(v15) * (unsigned long long)(v4) + 32767ULL);
    v15 = ap_vsub_vi8(v6, v9);
  }
  { long long ix = 126; for (int j = 0; j < 18; j++) { v9 = ap_xor_i64(v4, ap_ldpi_i16((char *)G, &ix, -3)); v3 = ap_add_i32(v12, j); } }
  for (int i8 = 0; i8 < 8; i8++) {
    v21 = (ap_word)((unsigned long long)(v17) * (unsigned long long)(v13) + 305419896ULL);
    v12 = ap_abs_vu8(v5);
    v22 = ap_slice(v23, 19, 3);
    v10 = ap_nand_u64(v23, v23);
    v21 = ap_vcast_vu32_from_vi32(v8);
    v5 = ap_addi_i4(v15, 127);
    v17 = ap_nor_u8(v20, v19);
    ;
  }
  v3 = ap_cmov_lt_i4(v20, v8, v10);
  v2 = (ap_word)((unsigned long long)(v10) * (unsigned long long)(v11) + 32767ULL);
  for (int i17 = 0; i17 < nloop; i17++) {
    v8 = ap_cmov_ne_u8(v10, v12, v9);
    v20 = ap_cmov_ne_i64(v15, v12, v18);
    v20 = ap_ld_be64((char *)G + (((v5 & 7) * 8) + 0));
    v2 = ap_nor_u8(v0, v7);
    v0 = (ap_word)((unsigned long long)(v22) * (unsigned long long)(v14) + 65535ULL);
    v10 = ap_mul_u16(v6, v17);
    v21 = ap_addi_i64(v14, -32768);
    v5 = ap_cmov_ne_u32(v23, v3, v19);
  }
  v12 = ap_abs_vu16(v16);
  v23 = ap_cmov_ne_u4(v22, v2, v18);
  for (int i27 = 0; i27 < nloop; i27++) {
    v11 = ap_nand_i64(v14, v7);
    v5 = ap_cmov_lt_i16(v7, v7, v0);
    v5 = ap_cmov_eq_u32(v1, v8, v12);
    v12 = ap_cmov_lt_i4(v4, v12, v16);
    v2 = ap_nand_u4(v14, v0);
    v21 = ap_xnor_i4(v20, v5);
    v18 = (ap_word)((unsigned long long)(v5) * (unsigned long long)(v9) + 100ULL);
    v17 = (ap_word)((unsigned long long)(v7) * (unsigned long long)(v10) + 1ULL);
    v16 = ap_cmov_ne_i16(v18, v20, v14);
  }
  v18 = (ap_word)((unsigned long long)(v7) * (unsigned long long)(v12) + 127ULL);
  for (int i37 = 0; i37 < nlim; i37++) {
    v14 = ap_addi_u16(v22, 0);
    v7 = ap_cmov_ne_u16(v14, v20, v19);
    v21 = ap_cmov_ne_i4(v20, v12, v2);
    v7 = ap_and_u16(v16, v7);
  }
  v6 = (ap_word)((unsigned long long)(v23) * (unsigned long long)(v20) + 305419896ULL);
  { long long ix = 126; for (int j = 0; j < 5; j++) { v23 = ap_sub_i64(v13, ap_ldpi_i16((char *)G, &ix, -2)); v15 = ap_xor_i64(v16, j); } }
  { long long ix = 0; for (int j = 0; j < 6; j++) { v23 = ap_sub_i64(v4, ap_ldpi_u8((char *)G, &ix, 3)); v2 = ap_xor_i64(v9, j); } }
  for (int i44 = 0; i44 < nloop; i44++) {
    v4 = ap_cmov_le_u16(v1, v3, v1);
    v14 = ap_cmov_lt_u32(v7, v4, v13);
    v7 = ap_shl_u4(v19, (v8) & 7);
    v20 = ap_cmov_lt_u8(v19, v6, v10);
    v3 = ap_add_i4(v9, v23);
    v22 = ap_and_u32(v16, v18);
    v7 = ap_cmov_lt_i32(v3, v15, v9);
    v10 = ap_cmov_gt_u8(v7, v13, v23);
    v21 = ap_vreduce_max_vu32(v16);
    v1 = (ap_word)((unsigned long long)(v10) * (unsigned long long)(v18) + 100ULL);
  }
  { long long ix = 124; for (int j = 0; j < 15; j++) { v9 = ap_add_i64(v20, ap_ldpi_u32((char *)G, &ix, -2)); v5 = ap_xor_i64(v19, j); } }
  v7 = ap_addi_u32(v3, 5);
  for (int i56 = 0; i56 < nloop; i56++) {
    v22 = ap_dot_vu32(v21, v16);
    v0 = (ap_word)((unsigned long long)(v7) * (unsigned long long)(v8) + 305419896ULL);
    v20 = ap_vreduce_min_vu4(v13);
    v4 = ap_vmul_rep_vi16(v8, v20);
    v15 = ap_add_i32(v6, v21);
    v6 = (ap_word)((unsigned long long)(v11) * (unsigned long long)(v3) + 255ULL);
    q1 = ap_ld_u128((char *)G + (v12 & 3) * 16);
    v6 = ap_vreduce_max_vu4(v18);
    v18 = ap_mul_i64(v7, v6);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
