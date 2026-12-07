#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[34]; int nloop = 18, nlim = 25;
static volatile const long long INIT[46] = {(long long)0x2eca219072cee529ULL,19,(long long)0xb7ab3a2375c74f9aULL,(long long)0x119e64385a1cdacdULL,56,(long long)0xa2af555bb9df07dbULL,(long long)0x3cb182b8f440bd81ULL,(long long)0xc400554aaaabcd18ULL,166,215,(long long)0x3bd83340bef68e90ULL,(long long)0x2fca5e210861c831ULL,(long long)0xc1a7914e42e6d9b9ULL,196,226,(long long)0x6a08da23911c8a36ULL,-211,(long long)0x9900ed064d7f6605ULL,(long long)0x928859a6fbddb4a5ULL,(long long)0xef69581cd1cb5c0aULL,(long long)0xe3751d396cc1d38dULL,(long long)0xe101cc8abe79f39dULL,(long long)0xb854bf1fd47e78bdULL,154,65,(long long)0x8a493bc5a2014a62ULL,(long long)0x77520c2461b78ebaULL,(long long)0x9062418632982a7ULL,217,268,(long long)0xb173c0ac5b8baeddULL,(long long)0x681f3c4035f32a04ULL,(long long)0x9575161a89786cefULL,(long long)0x3e6f17b5ee055a6eULL,-33,-193,(long long)0x14eaabdbff0fe7adULL,(long long)0x80c38a3b2dfba5d2ULL,279,(long long)0xc901b77d3fdd7018ULL,(long long)0xe7cf5816a67c44bdULL,(long long)0xc124fa250f3194dfULL,(long long)0x3d2cf66278210cecULL,(long long)0x99a051e51eb852d5ULL,(long long)0xc3852882a1bbb8a4ULL,17};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_nor_u32(v3, v2);
  v2 = ap_nand_i8(v0, v2);
  v0 = ap_nand_i32(v1, v1);
  v2 = ap_nor_u32(v2, v2);
  v3 = ap_nor_u8(v1, v1);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_nor_i8(v2, v2);
  v1 = ap_and_u64(v3, v0);
  v1 = ap_add_u64(v2, v3);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v25 = ap_shr_i16(v5, (v2) & 7);
  v8 = ap_vmul_rep_vu16(v6, v28);
  for (int i2 = 0; i2 < nlim; i2++) {
    v20 = ap_cmov_le_u8(v19, v3, v11);
    v25 = ap_shr_u8(v9, (v18) & 7);
    v17 = ap_and_u64(v1, v18);
    v18 = ap_nand_u16(v1, v13);
    ap_st_u64((char *)G + ((v10 & 3) * 8 + 0), v9);
    v18 = ap_vcast_vi16_from_vu16(v18);
  }
  v15 = ap_vmul_vi8(v22, v28);
  v18 = ap_add_u32(v19, v2);
  v8 = ap_nor_i64(v9, v12);
  v17 = ap_shl_i64(v12, (v13) & 7);
  v24 = v4 ^ ap_set(0, 48278);
  { long long ix = 0; for (int j = 0; j < 15; j++) { v8 = ap_mul_i64(v2, ap_ldpi_u32((char *)G, &ix, 2)); v3 = ap_xor_i64(v19, j); } }
  for (int i14 = 0; i14 < 16; i14++) {
    v7 = v14 ^ ap_set(1, 25488);
    if ((v18 & 15) != 1) { v4 = ap_add_i64(v18, v20); } else { v4 = ap_xor_i64(v10, v14); }
    v12 = ap_xor_u16(v26, v25);
    v13 = ap_or_u16(v26, v16);
    ap_st_i16((char *)G + ((v12 & 3) * 8 + 2), v28);
    v28 = ap_sub_i16(v7, v16);
  }
  ap_st_u128((char *)G + (v6 & 3) * 16, q1);
  for (int i21 = 0; i21 < nlim; i21++) {
    v23 = ap_vadd_vu32(v11, v2);
    v25 = ap_vmul_vu8(v27, v18);
    v0 = ap_slice(v15, 35, 10);
    v24 = ap_xnor_u4(v25, v14);
    if ((v5 & 1) == 0) { v10 = ap_add_i64(v23, v26); } else { v10 = ap_xor_i64(v19, v15); }
  }
  q2[0] = v19; v11 = ap_xor_i64(q0[1], v9);
  v26 = ap_vsub_rep_vi32(v25, v29);
  v11 = ap_vmul_rep_vi8(v3, v24);
  if ((v9 & 1) == 1) { v0 = ap_add_i64(v5, v13); } else { v27 = ap_xor_i64(v10, v13); }
  v15 = ap_dot_acc_vi8(v9, v17, v14);
  v28 = ap_addi_i16(v20, 128);
  v16 = ap_and_u4(v24, v20);
  for (int i33 = 0; i33 < nloop; i33++) {
    v23 = v2 ^ ap_set(6, 25863);
    v21 = ap_or_u8(v12, v23);
    v11 = ap_vmul_vi8(v21, v4);
    ap_st_u16((char *)G + ((v24 & 15) * 8 + 2), v13);
    v1 = ap_ld_i32((char *)G + ((v2 & 15) * 8 + 4));
    v3 = ap_and_i32(v9, v8);
  }
  for (int i39 = 0; i39 < nloop; i39++) {
    v10 = ap_shl_i8(v24, (v11) & 7);
    ap_st_i64((char *)G + ((v23 & 3) * 8 + 0), v18);
    v2 = ap_div_u16(v22, ((v8) & 7) | 1);
    v20 = ap_vmul_rep_vi8(v1, v1);
    ap_st_u64((char *)G + ((v22 & 3) * 8 + 0), v12);
    v26 = ap_or_i8(v0, v2);
    v11 = ap_dot_acc_vu32(v9, v26, v27);
    v4 = ap_shl_u8(v6, (v1) & 7);
    ;
  }
  ap_st_i8((char *)G + ((v19 & 7) * 8 + 7), v24);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
