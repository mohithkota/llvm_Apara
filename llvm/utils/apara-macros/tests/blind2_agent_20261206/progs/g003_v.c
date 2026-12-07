#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[14]; int nloop = 5, nlim = 1;
static volatile const long long INIT[26] = {(long long)0x795b929e9a9a80fdULL,-233,180,(long long)0x311624273bfd1d33ULL,181,(long long)0x79f248b08cb4a0d7ULL,(long long)0x268ecc45dc6bf1e1ULL,(long long)0xde38378426d0b944ULL,99,-235,(long long)0x97524d6af51e8722ULL,(long long)0x7f062cec7b317d9ULL,-25,(long long)0xeb8f624fb804d820ULL,137,(long long)0x93b05a04cd085b71ULL,(long long)0x2257989fef829c88ULL,-201,(long long)0x378c74dc7eb0adf4ULL,(long long)0x6fa84dcaac0ae4e2ULL,8,(long long)0x62c82185d55ec1a5ULL,(long long)0x95c76ab488bafad9ULL,(long long)0xe779c4703b7dae04ULL,(long long)0xedcf6109ea6d5547ULL,(long long)0xfdb17f5447997b6bULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_xor_u32(v0, v1);
  v2 = ap_sub_i8(v3, v3);
  v3 = ap_sub_u8(v1, v0);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_sub_i4(v0, v3);
  v0 = ap_xnor_i32(v0, v2);
  v2 = ap_sub_u64(v0, v1);
  v2 = ap_or_i16(v0, v2);
  v0 = ap_mul_u8(v3, v3);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v4 = ap_ld_u8((char *)G + ((v3 & 7) * 8 + 6));
  v9 = ap_dot_acc_vi4(v5, v0, v6);
  v7 = ap_slice(v5, 7, 5);
  v0 = ap_shr_u16(v9, (v0) & 7);
  v7 = ap_xor_i64(v4, v9);
  v5 = ap_mul_u4(v9, v4);
  v2 = ap_vsub_rep_vi8(v4, v8);
  v6 = ap_ld_i64((char *)G + ((v5 & 3) * 8 + 0));
  v3 = ap_xor_u4(v7, v2);
  for (int i9 = 0; i9 < 6; i9++) {
    ap_st_u64((char *)G + ((v4 & 3) * 8 + 0), v0);
    v9 = ap_dot_vi32(v2, v4);
    v5 = ap_shl_u64(v9, (v2) & 7);
    ;
  }
  v6 = ap_ld_u64((char *)G + ((v5 & 15) * 8 + 0));
  v2 = ap_cmov_ge_i4(v3, v0, v7);
  ap_st_u32((char *)G + ((v8 & 15) * 8 + 0), v0);
  v1 = ap_ld_u8((char *)G + ((v3 & 3) * 8 + 4));
  v6 = ap_xnor_i32(v9, v0);
  for (int i17 = 0; i17 < nloop; i17++) {
    v8 = ap_dot_acc_vi32(v8, v6, v0);
    q0 = ap_ld_u128((char *)G + (v5 & 3) * 16);
    v0 = ap_xnor_u16(v5, v3);
    ;
  }
  v0 = ap_ld_i32((char *)G + ((v4 & 3) * 8 + 0));
  v4 = ap_cmov_eq_u8(v3, v4, v9);
  v0 = ap_vmul_vu8(v0, v2);
  for (int i23 = 0; i23 < nloop; i23++) {
    { ap_u256 w = ap_ld_u256((char *)G + (v1 & 1) * 32); w[3] = v5; ap_st_u256((char *)G + (v2 & 1) * 32, w); v5 = ap_pack_64_16(w); }
    v9 = ap_nor_u8(v4, v5);
    v6 = ap_addi_u4(v1, -1);
    v9 = ap_dot_acc_vu16(v2, v0, v5);
    v6 = ap_vreduce_add_vu16(v0);
    ;
  }
  v6 = ap_vcast_vu16_from_vi16(v7);
  for (int i29 = 0; i29 < 2; i29++) {
    v1 = ap_pack_64_32(v6, v3);
    v5 = ap_vmul_vi8(v8, v4);
    v6 = ap_sub_u32(v1, v5);
    v0 = ap_cmov_le_i8(v7, v2, v3);
  }
  for (int i33 = 0; i33 < 1; i33++) {
    v0 = ap_slice(v5, 48, 11);
    v7 = ap_ld_i16((char *)G + ((v1 & 15) * 8 + 0));
  }
  v9 = ap_cmov_eq_i8(v8, v8, v3);
  if (v1 > 3) {
    ap_st_i32((char *)G + ((v1 & 3) * 8 + 0), v3);
    v6 = ap_vreduce_min_vu16(v5);
  } else {
    v8 = ap_vadd_rep_vi8(v3, v6);
    v2 = ap_ld_i32((char *)G + ((v9 & 15) * 8 + 4));
    v1 = ap_slice(v7, 19, 5);
  }
  v8 = ap_ld_be64((char *)G + (((v9 & 7) * 8) + 0));
  v2 = ap_or_i32(v9, v8);
  v4 = ap_addi_u32(v6, 32767);
  v4 = ap_cmov_gt_i64(v0, v4, v7);
  v5 = ap_xor_i32(v7, v2);
  v9 = ap_pack_64_32(v3, v7);
  v8 = ap_ld_be32((char *)G + (((v7 & 7) * 8) + 0));
  v7 = ap_nor_i4(v3, v3);
  if ((v1 & 3) != 0) { v3 = ap_add_i64(v4, v2); } else { v2 = ap_xor_i64(v9, v0); }
  v5 = ap_addi_i4(v2, 127);
  if (v1 > -4) {
    v9 = ap_ld_u8((char *)G + ((v5 & 7) * 8 + 0));
    v0 = ap_vcast_vi16_from_vu16(v0);
  } else {
    v1 = ap_shr_u16(v3, (v9) & 7);
    v7 = (ap_word)((unsigned long long)(v6) * (unsigned long long)(v2) + 255ULL);
  }
  ap_st_i16((char *)G + ((v6 & 3) * 8 + 6), v8);
  v7 = ap_xor_u4(v4, v4);
  if (v5 > 5) {
    v9 = ap_dot_acc_vi4(v2, v2, v2);
    v1 = ap_vadd_rep_vu32(v1, v8);
  } else {
    q3 = ap_ld_u128((char *)G + (v8 & 3) * 16);
  }
  v2 = ap_nand_i64(v1, v1);
  v8 = (ap_word)((unsigned long long)(v9) * (unsigned long long)(v6) + 100ULL);
  if (v4 != -5) {
    v3 = ap_xnor_i64(v8, v5);
  } else {
    ap_st_u128((char *)G + (v7 & 3) * 16, q0);
    v4 = ap_shl_i16(v9, (v1) & 7);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9;
  OUT[10] = q0[0] ^ q1[1]; OUT[11] = q2[0] ^ (q3[1] >> 3); return 0; }
