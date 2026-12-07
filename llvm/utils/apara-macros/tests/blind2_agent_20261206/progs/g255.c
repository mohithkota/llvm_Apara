#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[10]; int nloop = 11, nlim = 23;
static const long long INIT[22] = {-171,(long long)0x8febd09a8a4937e8ULL,(long long)0x4ae6def0e62e055dULL,(long long)0x2f458b29f4587a62ULL,177,(long long)0x111462addbad003dULL,(long long)0xcc0662685a44e0d1ULL,-93,(long long)0x557a3506cd5cf720ULL,(long long)0x259a0b0a66c36f50ULL,-25,(long long)0x8f46890c5eb793f5ULL,(long long)0xc402a646f494c303ULL,(long long)0xd641ead63d4564d1ULL,(long long)0x668211fc8bf25de6ULL,-183,-29,101,(long long)0xf5649ac02fe1516fULL,(long long)0xb78d44351cc50685ULL,-74,(long long)0x408c2653f8b7480eULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_nor_u4(v1, v2);
  v0 = ap_nor_i8(v3, v2);
  v3 = ap_nor_u8(v3, v1);
  v3 = ap_nand_i64(v0, v0);
  v1 = ap_add_i8(v0, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v4 = ap_dot_acc_vi32(v3, v0, v3);
  { long long ix = 124; for (int j = 0; j < 3; j++) { v4 = ap_xor_i64(v2, ap_ldpi_u32((char *)G, &ix, -1)); v0 = ap_xor_i64(v3, j); } }
  v4 = ap_vcast_vi8_from_vu8(v5);
  v0 = ap_mul_u16(v5, v1);
  v1 = ap_sub_u64(v5, v2);
  v4 = ap_dot_vu32(v5, v5);
  v2 = ap_vsub_rep_vu16(v4, v0);
  v5 = ap_dot_vu4(v1, v5);
  q1[0] = v0; v0 = ap_xor_i64(q1[0], v2);
  v2 = ap_vcast_vu32_from_vi32(v4);
  v2 = ap_vreduce_add_vi8(v1);
  v1 = ap_slice(v1, 0, 0);
  v0 = ap_nor_u4(v2, v3);
  v5 = ap_dot_acc_vi8(v2, v4, v0);
  v4 = ap_addi_i4(v2, 32767);
  v4 = ap_addi_i32(v2, -1);
  v3 = ap_nand_u4(v3, v1);
  for (int i17 = 0; i17 < nlim; i17++) {
    ap_st_i64((char *)G + ((v1 & 15) * 8 + 0), v5);
    v2 = ap_vreduce_min_vi4(v2);
    { ap_u256 w = ap_ld_u256((char *)G + (v5 & 1) * 32); w[3] = v0; ap_st_u256((char *)G + (v4 & 1) * 32, w); v3 = ap_pack_64_16(w); }
    v3 = ap_ld_i32((char *)G + ((v1 & 3) * 8 + 0));
    v3 = ap_vadd_vi32(v5, v2);
    v4 = ap_mul_u64(v2, v2);
  }
  v3 = ap_vmul_vu32(v0, v1);
  v2 = ap_xor_i64(v0, v3);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5;
  OUT[6] = q0[0] ^ q1[1]; OUT[7] = q2[0] ^ (q3[1] >> 3); return 0; }
