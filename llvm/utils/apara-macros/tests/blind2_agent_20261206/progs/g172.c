#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[20]; int nloop = 22, nlim = 19;
static const long long INIT[32] = {-250,172,(long long)0xf42086b1d31ac9cbULL,(long long)0xb30730b4bda33f9dULL,151,289,137,(long long)0x226323f687840b2cULL,239,(long long)0x56d53e0d58c78fdbULL,(long long)0x69bebac3c8da2454ULL,191,136,(long long)0x7a8ba818a233292eULL,(long long)0x7a57714ccfa72dULL,-272,132,124,(long long)0x934b9f3a55652b97ULL,(long long)0x9fca3d9372e8a526ULL,(long long)0x2de2e22c6bc695fbULL,12,(long long)0x4ae7915272862051ULL,-90,(long long)0x1f472335b407f5c1ULL,(long long)0x8a2f4c2606916b5dULL,(long long)0xfe7e28ab39fd2dc3ULL,(long long)0x4d0620a5472bf8d4ULL,(long long)0xf36e2d0eef9067ULL,(long long)0xa62f476533a3d17fULL,(long long)0xad604be10f469e7eULL,(long long)0xcd823c8112bf0900ULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v9 = ap_vreduce_add_vi32(v7);
  for (int i1 = 0; i1 < 33; i1++) {
    v8 = v3 ^ ap_set(6, 51179);
    v11 = ap_addi_u32(v14, 0);
    v8 = ap_vsub_rep_vu16(v0, v14);
    v8 = ap_sub_i64(v7, v12);
    v10 = ap_sub_i8(v10, v5);
    ;
  }
  for (int i6 = 0; i6 < nloop; i6++) {
    v5 = ap_ld_be64((char *)G + (((v14 & 7) * 8) + 0));
    q3 = ap_ld_u128((char *)G + (v8 & 3) * 16);
    v10 = ap_vreduce_max_vi16(v15);
    v12 = ap_dot_acc_vu4(v5, v4, v2);
    v5 = ap_cmov_ge_u32(v8, v5, v5);
    v11 = ap_cmov_eq_i16(v13, v3, v5);
    v10 = ap_dot_acc_vi16(v13, v10, v14);
  }
  v12 = ap_div_i8(v12, ((v10) & 7) | 1);
  v7 = ap_or_u8(v5, v2);
  v8 = ap_shr_i4(v5, (v10) & 7);
  v9 = ap_dot_vi16(v1, v12);
  for (int i17 = 0; i17 < nlim; i17++) {
    v2 = ap_vmul_vu8(v1, v9);
    v6 = ap_vadd_vi32(v0, v5);
    v2 = ap_nor_i4(v0, v11);
    ap_st_i64((char *)G + ((v8 & 7) * 8 + 0), v12);
    v13 = ap_pack_64_32(v2, v14);
    v9 = ap_vsub_vi32(v13, v2);
  }
  v14 = ap_vmul_rep_vi16(v9, v13);
  v12 = ap_addi_i16(v0, 255);
  for (int i25 = 0; i25 < nlim; i25++) {
    v3 = ap_xnor_i64(v3, v8);
    v12 = ap_shr_u16(v11, (v9) & 7);
    v6 = ap_sub_u4(v9, v3);
    v11 = ap_vadd_rep_vi16(v12, v2);
    v7 = ap_shl_i4(v5, (v12) & 7);
    v9 = ap_nand_i8(v11, v14);
    q0 = ap_ld_u128((char *)G + (v7 & 3) * 16);
    v1 = ap_div_i64(v9, ((v5) & 7) | 1);
    v1 = ap_dot_vu8(v11, v12);
    v3 = ap_sub_u8(v10, v13);
  }
  v15 = ap_addi_u8(v3, 127);
  v12 = ap_dot_acc_vi16(v5, v12, v6);
  v4 = ap_cmov_gt_u32(v3, v12, v3);
  v0 = ap_xnor_i8(v13, v4);
  v6 = v8 ^ ap_set(3, 30167);
  v4 = ap_vadd_vu16(v11, v6);
  ap_st_u64((char *)G + ((v6 & 3) * 8 + 0), v11);
  { long long ix = 0; for (int j = 0; j < 3; j++) { v6 = ap_sub_i64(v9, ap_ldpi_i16((char *)G, &ix, 3)); v2 = ap_xor_i64(v2, j); } }
  for (int i43 = 0; i43 < nloop; i43++) {
    v1 = ap_nand_i8(v13, v2);
    v9 = ap_ld_u8((char *)G + ((v5 & 7) * 8 + 2));
    v9 = ap_shr_i4(v10, (v2) & 7);
    q0 = ap_ld_u128((char *)G + (v8 & 3) * 16);
    v6 = ap_xor_u64(v10, v9);
    if ((v8 & 1) == 0) { v15 = ap_add_i64(v10, v13); } else { v0 = ap_xor_i64(v5, v9); }
    { long long ix = 120; v6 = ap_xor_i64(v2, ap_ldpi_i8((char *)G, &ix, -1)); v5 = ap_add_i64(v6, ix); }
    v4 = ap_xnor_i16(v5, v14);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15;
  OUT[16] = q0[0] ^ q1[1]; OUT[17] = q2[0] ^ (q3[1] >> 3); return 0; }
