#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[14]; int nloop = 1, nlim = 4;
static const long long INIT[26] = {-112,53,-219,(long long)0xcb69ab7f5a0d02eULL,(long long)0x2ddbd20899e47610ULL,140,-251,(long long)0x96ed215605752205ULL,(long long)0x30ac8b566be8a4d7ULL,(long long)0x9533f2491c8fb400ULL,(long long)0xc621ba26ba983107ULL,279,(long long)0x9cc14e74539129deULL,(long long)0xf4eb68202f3835faULL,(long long)0xc7f6cc42e69660c3ULL,227,(long long)0x454649d7d3420229ULL,-111,(long long)0x8825217357a8b893ULL,129,218,(long long)0x68d132fae1da5ffcULL,(long long)0xea9d5b1aeca9c6d0ULL,(long long)0x5faff222903295edULL,(long long)0x4c1d10fb0673b689ULL,(long long)0x8b09f22c8fb18f9dULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v8 = v6 ^ ap_set(1, 11870);
  v0 = ap_shr_u8(v3, (v8) & 7);
  v2 = ap_nand_i32(v0, v8);
  v7 = ap_xor_i32(v0, v1);
  v3 = ap_ld_i64((char *)G + ((v1 & 3) * 8 + 0));
  v7 = ap_ld_u64((char *)G + ((v0 & 3) * 8 + 0));
  v7 = ap_or_u16(v1, v5);
  v0 = ap_or_i8(v2, v8);
  v9 = ap_sub_i16(v6, v4);
  v1 = ap_and_u4(v3, v8);
  ap_st_i32((char *)G + ((v0 & 7) * 8 + 0), v9);
  v8 = ap_xor_i8(v2, v0);
  v6 = ap_ld_i8((char *)G + ((v3 & 7) * 8 + 0));
  for (int i13 = 0; i13 < 6; i13++) {
    v1 = ap_vreduce_mul_vi32(v9);
    v0 = ap_xor_i4(v7, v2);
    v0 = ap_cmov_ge_i4(v4, v0, v3);
    v3 = ap_slice(v7, 57, 54);
    v4 = ap_dot_vi16(v0, v6);
  }
  if (v9 == -1) {
    v4 = ap_addi_i64(v8, -1);
    v2 = ap_shr_u16(v8, (v3) & 7);
    v8 = ap_vreduce_add_vu8(v3);
  } else {
    v5 = ap_add_u8(v3, v0);
    v5 = ap_dot_vi16(v9, v0);
    v8 = ap_dot_vi4(v0, v1);
  }
  if (v1 < -1) {
    v6 = ap_div_u4(v9, ((v9) & 7) | 1);
    v0 = ap_dot_vu8(v3, v8);
    v0 = ap_slice(v3, 41, 18);
  } else {
    v0 = ap_xor_i64(v5, v1);
  }
  if (v7 == -3) {
    v6 = ap_abs_vu16(v4);
  } else {
    v7 = ap_dot_acc_vu8(v4, v8, v8);
  }
  v8 = ap_and_i64(v2, v7);
  for (int i31 = 0; i31 < nloop; i31++) {
    v8 = ap_dot_acc_vu8(v6, v1, v5);
    v7 = ap_mul_u64(v6, v8);
    ;
  }
  v4 = ap_ld_u64((char *)G + ((v5 & 3) * 8 + 0));
  q0 = ap_ld_u128((char *)G + (v2 & 3) * 16);
  v1 = (ap_word)((unsigned long long)(v3) * (unsigned long long)(v9) + 128ULL);
  v0 = ap_addi_i16(v2, 32767);
  v5 = ap_dot_acc_vi32(v6, v7, v8);
  if ((v7 & 15) != 0) { v3 = ap_add_i64(v3, v8); } else { v4 = ap_xor_i64(v4, v9); }
  for (int i39 = 0; i39 < 2; i39++) {
    v5 = ap_addi_u16(v1, 32767);
    v5 = (ap_word)((unsigned long long)(v6) * (unsigned long long)(v5) + 1ULL);
    { ap_u256 w = ap_ld_u256((char *)G + (v2 & 1) * 32); w[0] = v8; ap_st_u256((char *)G + (v9 & 1) * 32, w); v8 = ap_pack_64_16(w); }
    v2 = ap_div_i8(v8, ((v3) & 7) | 1);
    v8 = ap_vmul_vi8(v4, v0);
    v2 = ap_nand_u4(v7, v2);
  }
  v7 = ap_xor_i8(v2, v2);
  v4 = ap_pack_64_32(v7, v8);
  v9 = ap_pack_64_32(v5, v3);
  v0 = (ap_word)((unsigned long long)(v9) * (unsigned long long)(v1) + 100ULL);
  for (int i49 = 0; i49 < 5; i49++) {
    v1 = ap_slice(v3, 42, 27);
    ap_st_u32((char *)G + ((v4 & 3) * 8 + 4), v9);
    v5 = ap_cmov_ne_i16(v6, v8, v1);
    v5 = ap_ld_be32((char *)G + (((v2 & 7) * 8) + 0));
    v6 = ap_abs_vi4(v1);
    ;
  }
  for (int i54 = 0; i54 < nlim; i54++) {
    v8 = ap_div_u64(v2, ((v4) & 7) | 1);
    v1 = ap_nor_i64(v0, v7);
    v2 = ap_ld_u16((char *)G + ((v2 & 7) * 8 + 2));
    ;
  }
  v4 = ap_nor_u16(v4, v9);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9;
  OUT[10] = q0[0] ^ q1[1]; OUT[11] = q2[0] ^ (q3[1] >> 3); return 0; }
