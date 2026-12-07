#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[34]; int nloop = 5, nlim = 0;
static const long long INIT[46] = {-85,-251,(long long)0x22527dbda43e7740ULL,172,(long long)0xfe1932a285b94cdfULL,-274,(long long)0xe895dea028ef45e0ULL,243,56,(long long)0x66c2e6af1150446aULL,(long long)0x9014d46ece27c43bULL,139,(long long)0x47472cf2ac844d26ULL,-186,16,(long long)0xe0881e164f01e6ceULL,(long long)0x1491532c81ca9067ULL,(long long)0x508a9bfbb30aca6aULL,(long long)0x68e3d0ff075bc9d4ULL,217,(long long)0xa49fc06d8613fcccULL,(long long)0x54cc5b4da537e7faULL,(long long)0xa8314724dcd76e4cULL,232,(long long)0xeff100a4052dd219ULL,-195,(long long)0x42f400b07c5398bbULL,-41,(long long)0xb1fa91f0e4f4d183ULL,-126,-109,(long long)0xaa5917f46b8e8945ULL,(long long)0x7a18f3f2369d22e7ULL,(long long)0xe6031df76e865bb6ULL,6,(long long)0xa956127d6152135cULL,91,(long long)0xa4d0ddf4cfe5d453ULL,182,(long long)0x237ec75a8494e940ULL,3,(long long)0x53cec98521efd4fULL,-178,275,(long long)0xeb9632628d84419fULL,(long long)0xb9b75701644a4dd1ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_nand_i4(v1, v3);
  v0 = ap_nand_u32(v1, v1);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v4 = ap_nand_i4(v13, v2);
  v24 = (ap_word)((unsigned long long)(v9) * (unsigned long long)(v24) + 32767ULL);
  for (int i2 = 0; i2 < nlim; i2++) {
    v24 = ap_vreduce_add_vu32(v15);
    v7 = ap_cmov_eq_i16(v10, v15, v12);
    ;
  }
  v12 = ap_vcast_vi8_from_vu8(v3);
  v0 = ap_vcast_vi16_from_vu16(v28);
  v17 = ap_cmov_le_u4(v9, v6, v19);
  v19 = ap_cmov_ne_i32(v19, v26, v4);
  v20 = ap_and_u4(v16, v4);
  v9 = ap_div_i32(v0, ((v23) & 7) | 1);
  v26 = ap_vcast_vi8_from_vu8(v12);
  if ((v3 & 15) != 0) { v13 = ap_add_i64(v23, v24); } else { v14 = ap_xor_i64(v17, v2); }
  ap_st_i64((char *)G + ((v1 & 15) * 8 + 0), v19);
  v15 = ap_cmov_eq_i16(v19, v24, v8);
  for (int i14 = 0; i14 < nlim; i14++) {
    v24 = ap_dot_acc_vu8(v15, v20, v14);
    v2 = ap_vmul_rep_vi16(v5, v0);
    v3 = ap_cmov_eq_i4(v10, v20, v5);
    ;
  }
  v11 = ap_pack_64_32(v22, v17);
  v0 = ap_xnor_u32(v27, v25);
  v19 = ap_slice(v25, 14, 14);
  v12 = ap_div_i8(v5, ((v8) & 7) | 1);
  for (int i21 = 0; i21 < nlim; i21++) {
    v16 = v18 ^ ap_set(5, 46743);
    q0 = ap_ld_u128((char *)G + (v1 & 3) * 16);
    v0 = ap_slice(v11, 23, 15);
    v21 = ap_xor_u8(v5, v16);
    v27 = ap_pack_64_32(v5, v16);
    ;
  }
  v20 = ap_addi_i4(v21, 1);
  v24 = ap_dot_acc_vu32(v19, v4, v26);
  v10 = ap_sub_i8(v17, v1);
  v1 = ap_ld_i64((char *)G + ((v1 & 15) * 8 + 0));
  v8 = ap_vsub_vu16(v5, v25);
  v28 = ap_div_i8(v27, ((v28) & 7) | 1);
  v15 = ap_and_u4(v22, v5);
  v19 = ap_addi_u64(v4, 65535);
  v22 = ap_dot_acc_vi32(v21, v27, v26);
  v15 = ap_cmov_gt_i8(v6, v19, v9);
  v22 = ap_cmov_ne_u4(v0, v3, v14);
  for (int i37 = 0; i37 < nlim; i37++) {
    v20 = ap_vreduce_min_vi16(v23);
    v2 = ap_vsub_vi16(v0, v21);
    v7 = ap_div_u8(v17, ((v21) & 7) | 1);
    ap_st_i8((char *)G + ((v24 & 3) * 8 + 0), v3);
    v10 = ap_vreduce_mul_vu32(v19);
    ;
  }
  v13 = ap_vsub_vi8(v8, v12);
  v9 = ap_vreduce_max_vu8(v25);
  v13 = ap_add_i8(v25, v10);
  ap_st_u16((char *)G + ((v25 & 3) * 8 + 6), v21);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
