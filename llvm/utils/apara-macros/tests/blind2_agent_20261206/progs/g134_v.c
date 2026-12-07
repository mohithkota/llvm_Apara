#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[28]; int nloop = 21, nlim = 35;
static volatile const long long INIT[40] = {-171,(long long)0x7c6d10cac3554a3aULL,(long long)0x394bfe2b6353a7a4ULL,(long long)0x990108813fbf73b0ULL,(long long)0xf424bc0374a4a0ffULL,(long long)0xbacffd4349909b10ULL,(long long)0xc43ce9c1ca5b684eULL,-18,(long long)0xbf1e2e6c11351f29ULL,(long long)0x43336ed2a3163f07ULL,90,66,-34,-156,234,(long long)0xd1a97787b6b5a920ULL,-5,214,(long long)0xc343b74ec2b5e8fULL,(long long)0x3ec05180390a2bc6ULL,-200,-119,(long long)0x3b9e91155b01ac1fULL,27,(long long)0x40b32a7b335d70b2ULL,-143,-290,(long long)0x306eb3ff2e7dbfdaULL,(long long)0x9cac44bfcb0e80e0ULL,(long long)0x873764e5ecb57ac0ULL,-226,(long long)0x12c1e2fbb547e080ULL,(long long)0x2ec4164e38906c73ULL,(long long)0x2aaddd6bedff6300ULL,235,-193,29,(long long)0xf18e70fe62194867ULL,-66,(long long)0xdc14007f142f28c4ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_nor_u16(v0, v0);
  v1 = ap_add_u4(v3, v1);
  v0 = ap_nand_i32(v2, v3);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_xnor_u32(v0, v0);
  v3 = ap_xnor_u4(v2, v2);
  v3 = ap_nor_u64(v2, v2);
  v2 = ap_nand_u64(v1, v3);
  v0 = ap_or_i8(v2, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  ap_st_i8((char *)G + ((v23 & 3) * 8 + 6), v0);
  v1 = ap_ld_i32((char *)G + ((v7 & 15) * 8 + 4));
  { long long ix = 124; for (int j = 0; j < 15; j++) { v20 = ap_add_i64(v8, ap_ldpi_u32((char *)G, &ix, -2)); v17 = ap_add_i32(v13, j); } }
  v15 = v16 ^ ap_set(3, 3052);
  if ((v17 & 3) != 0) { v2 = ap_add_i64(v1, v10); } else { v19 = ap_xor_i64(v11, v21); }
  v7 = ap_slice(v15, 51, 44);
  for (int i6 = 0; i6 < nlim; i6++) {
    v19 = ap_cmov_ne_i4(v16, v2, v18);
    v23 = ap_dot_acc_vu32(v13, v23, v10);
    v15 = ap_vreduce_max_vu4(v4);
    v22 = v3 ^ ap_set(1, 19079);
    ap_st_u32((char *)G + ((v6 & 15) * 8 + 0), v20);
    v22 = ap_vcast_vi32_from_vu32(v9);
    ;
  }
  for (int i12 = 0; i12 < 8; i12++) {
    v20 = ap_shl_i4(v11, (v17) & 7);
    v19 = ap_slice(v15, 53, 30);
    if ((v1 & 7) != 0) { v4 = ap_add_i64(v19, v8); } else { v9 = ap_xor_i64(v0, v7); }
    v15 = ap_nor_i4(v13, v15);
    v9 = ap_addi_i4(v22, -100);
    v9 = ap_div_i16(v21, ((v1) & 7) | 1);
    v13 = ap_and_i32(v20, v0);
    v5 = ap_addi_u8(v19, 1);
  }
  v6 = ap_div_i64(v7, ((v23) & 7) | 1);
  for (int i21 = 0; i21 < nlim; i21++) {
    ap_st_u16((char *)G + ((v4 & 15) * 8 + 0), v15);
    v15 = v8 ^ ap_set(7, 41951);
    q0[0] = v21; v18 = ap_xor_i64(q2[0], v1);
    v14 = ap_dot_vi16(v8, v2);
    ;
  }
  for (int i25 = 0; i25 < 33; i25++) {
    v3 = ap_and_u16(v22, v17);
    v1 = ap_add_i32(v22, v22);
    if ((v6 & 1) == 0) { v1 = ap_add_i64(v3, v2); } else { v11 = ap_xor_i64(v23, v6); }
    v15 = ap_addi_u32(v20, -1);
    { ap_u256 w = ap_ld_u256((char *)G + (v23 & 1) * 32); w[1] = v19; ap_st_u256((char *)G + (v0 & 1) * 32, w); v8 = ap_pack_64_16(w); }
    v16 = ap_div_i32(v8, ((v22) & 7) | 1);
    v14 = ap_ld_u16((char *)G + ((v1 & 15) * 8 + 6));
    v1 = ap_cmov_gt_u4(v6, v19, v10);
  }
  v9 = ap_xor_i8(v7, v17);
  for (int i34 = 0; i34 < nlim; i34++) {
    v21 = ap_ld_u32((char *)G + ((v12 & 15) * 8 + 4));
    v10 = (ap_word)((unsigned long long)(v17) * (unsigned long long)(v12) + 305419896ULL);
    v18 = ap_ld_u32((char *)G + ((v3 & 3) * 8 + 0));
    v14 = ap_nor_u32(v16, v0);
    v19 = ap_mul_u64(v7, v21);
    v8 = ap_cmov_lt_u32(v12, v2, v18);
    v14 = ap_ld_u32((char *)G + ((v23 & 7) * 8 + 0));
    v17 = ap_xnor_i16(v6, v20);
    if ((v13 & 1) != 1) { v12 = ap_add_i64(v15, v23); } else { v13 = ap_xor_i64(v9, v14); }
    v13 = ap_slice(v19, 5, 2);
    ;
  }
  v14 = ap_add_i32(v18, v18);
  { long long ix = 0; for (int j = 0; j < 11; j++) { v4 = ap_add_i64(v3, ap_ldpi_u8((char *)G, &ix, 2)); v9 = ap_xor_i64(v18, j); } }
  v8 = ap_shr_i4(v1, (v20) & 7);
  { long long ix = 0; for (int j = 0; j < 19; j++) { v22 = ap_add_i64(v3, ap_ldpi_i8((char *)G, &ix, 1)); v7 = ap_xor_i64(v6, j); } }
  v8 = ap_vsub_rep_vi8(v1, v20);
  if ((v15 & 15) == 0) { v18 = ap_add_i64(v14, v16); } else { v6 = ap_xor_i64(v9, v7); }
  v20 = ap_slice(v14, 15, 0);
  v9 = v17 ^ ap_set(0, 41660);
  for (int i52 = 0; i52 < nlim; i52++) {
    v17 = (ap_word)((unsigned long long)(v8) * (unsigned long long)(v7) + 255ULL);
    v17 = ap_xor_u16(v6, v23);
    v14 = ap_vadd_vu8(v4, v22);
    v7 = v10 ^ ap_set(1, 57561);
    v11 = ap_nor_i64(v23, v14);
    v2 = ap_slice(v19, 43, 39);
    v15 = ap_cmov_ne_i8(v21, v23, v14);
    { long long ix = 56; v8 = ap_xor_i64(v0, ap_ldpi_u8((char *)G, &ix, -3)); v15 = ap_add_i64(v12, ix); }
    v22 = ap_pack_64_32(v9, v8);
    v4 = ap_sub_u16(v17, v7);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
