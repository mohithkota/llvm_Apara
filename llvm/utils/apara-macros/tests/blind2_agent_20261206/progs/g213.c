#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[14]; int nloop = 23, nlim = 18;
static const long long INIT[26] = {(long long)0x8ad3a1786a94f0d0ULL,(long long)0x28fd83284f452deaULL,(long long)0xe885b980856df5c2ULL,(long long)0xefe427f25625fe4fULL,(long long)0xb7d9cb4e773e18a2ULL,289,292,-190,21,291,(long long)0x1ec1bcb856e36baeULL,(long long)0xdec093b05c2b6bbeULL,(long long)0xa0089e810737e221ULL,(long long)0x40b981c9ef19a3c8ULL,(long long)0x27c6a9bab404d9e4ULL,-38,(long long)0x13642b7cff216f9aULL,-187,-109,(long long)0xcec4ebf435a1a21eULL,-291,212,-124,(long long)0xe68d47d7ffcd2493ULL,(long long)0xccab619b3f2531beULL,(long long)0xc0e8c9badfebf11aULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_add_i8(v2, v1);
  v2 = ap_nand_u4(v2, v3);
  v0 = ap_mul_u8(v0, v1);
  v1 = ap_sub_i64(v0, v0);
  v0 = ap_nor_i8(v1, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v9 = ap_cmov_ge_i32(v8, v0, v5);
  v4 = ap_vcast_vi32_from_vu32(v5);
  v9 = v2 ^ ap_set(0, 28346);
  q2[0] = v5; v0 = ap_xor_i64(q0[1], v2);
  v3 = ap_addi_u64(v1, -1);
  for (int i5 = 0; i5 < 33; i5++) {
    v1 = h0(v9, v2);
    v4 = ap_ld_i16((char *)G + ((v5 & 3) * 8 + 0));
    v8 = ap_slice(v2, 29, 7);
    v5 = ap_nand_u4(v0, v1);
  }
  for (int i9 = 0; i9 < nlim; i9++) {
    v8 = ap_shl_i32(v2, (v4) & 7);
    q3 = ap_ld_u128((char *)G + (v5 & 3) * 16);
    v5 = ap_ld_i64((char *)G + ((v7 & 3) * 8 + 0));
    v4 = ap_dot_acc_vu32(v4, v4, v0);
    v0 = ap_vadd_vi16(v7, v1);
    v2 = ap_vreduce_min_vu16(v9);
    ;
  }
  for (int i15 = 0; i15 < 16; i15++) {
    v2 = ap_vcast_vu16_from_vi16(v4);
    q2 = ap_ld_u128((char *)G + (v4 & 3) * 16);
    v6 = ap_cmov_ge_i64(v8, v0, v2);
    v0 = ap_vreduce_add_vu16(v9);
    v5 = ap_ld_be64((char *)G + (((v7 & 7) * 8) + 0));
    v5 = ap_vcast_vi8_from_vu8(v1);
    v0 = ap_dot_vu32(v0, v9);
    ap_st_i16((char *)G + ((v4 & 7) * 8 + 2), v5);
    ;
  }
  for (int i23 = 0; i23 < nlim; i23++) {
    v4 = ap_addi_u4(v2, 100);
    v0 = ap_div_i32(v9, ((v3) & 7) | 1);
    v2 = ap_vsub_vu16(v1, v2);
    v8 = ap_dot_acc_vi8(v8, v1, v9);
    v3 = ap_shl_i8(v8, (v1) & 7);
    v9 = (ap_word)((unsigned long long)(v2) * (unsigned long long)(v3) + 5ULL);
    v3 = ap_cmov_gt_u4(v5, v4, v7);
    v0 = ap_nand_i4(v0, v1);
    v8 = ap_cmov_lt_i8(v0, v1, v2);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9;
  OUT[10] = q0[0] ^ q1[1]; OUT[11] = q2[0] ^ (q3[1] >> 3); return 0; }
