#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[14]; int nloop = 14, nlim = 38;
static const long long INIT[26] = {-281,(long long)0xda62b2afa4b61fb8ULL,(long long)0xd0419f0ed886c15fULL,(long long)0x443da67b4ad7ad2eULL,235,145,(long long)0x2f28f55a9d6b1380ULL,182,-246,(long long)0x986d4840513de7c1ULL,(long long)0xbd277d1de75e485dULL,293,(long long)0xa235ac3250957b3dULL,251,(long long)0x3d11228852cbb39dULL,(long long)0x15517dc970a899c8ULL,(long long)0x58d459fdec7c616dULL,(long long)0x887b76fc1265ad5dULL,82,(long long)0xfad5e1ae4ef77ccdULL,277,121,225,(long long)0x2b65a3192e9b6181ULL,(long long)0x92a0bd01672b944bULL,(long long)0x6f8b71b34f7bb76fULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_nor_u64(v1, v1);
  v2 = ap_nand_i4(v2, v2);
  v1 = ap_add_u16(v3, v1);
  v0 = ap_xnor_u32(v2, v1);
  v0 = ap_add_u8(v2, v3);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  { long long ix = 124; for (int j = 0; j < 15; j++) { v0 = ap_xor_i64(v8, ap_ldpi_u32((char *)G, &ix, -2)); v6 = ap_xor_i64(v7, j); } }
  v5 = ap_div_u16(v7, ((v0) & 7) | 1);
  for (int i2 = 0; i2 < 8; i2++) {
    v3 = ap_vcast_vi32_from_vu32(v7);
    v4 = ap_or_i8(v9, v4);
    v1 = ap_addi_i8(v0, 100);
    if ((v8 & 1) == 1) { v2 = ap_add_i64(v4, v8); } else { v4 = ap_xor_i64(v1, v2); }
    v9 = ap_slice(v8, 34, 2);
    v8 = ap_and_i64(v3, v7);
    v9 = ap_vadd_vu8(v9, v9);
    v1 = ap_mul_u16(v1, v3);
    v7 = ap_slice(v1, 16, 15);
    v7 = ap_cmov_ne_i4(v7, v0, v4);
    ;
  }
  ap_st_u64((char *)G + ((v2 & 15) * 8 + 0), v7);
  v9 = ap_abs_vu16(v8);
  v6 = ap_ld_i64((char *)G + ((v7 & 7) * 8 + 0));
  v3 = ap_slice(v4, 22, 21);
  v2 = ap_xnor_u64(v7, v8);
  ap_st_i8((char *)G + ((v3 & 15) * 8 + 0), v9);
  v6 = ap_addi_u16(v3, 127);
  v6 = ap_vcast_vu8_from_vi8(v9);
  v0 = ap_cmov_le_u32(v4, v6, v0);
  v5 = ap_mul_i32(v6, v7);
  v5 = ap_dot_acc_vi32(v6, v9, v7);
  { long long ix = 0; for (int j = 0; j < 21; j++) { v3 = ap_xor_i64(v3, ap_ldpi_i8((char *)G, &ix, 2)); v5 = ap_add_i32(v4, j); } }
  v0 = ap_xnor_i32(v2, v7);
  for (int i25 = 0; i25 < 16; i25++) {
    v4 = ap_shl_u4(v8, (v4) & 7);
    v1 = ap_addi_i4(v7, 32767);
    v1 = ap_shr_u64(v5, (v4) & 7);
    v8 = ap_vadd_vi8(v5, v7);
    v9 = ap_and_i4(v7, v6);
    ;
  }
  v6 = ap_vsub_rep_vi32(v3, v4);
  v7 = ap_vmul_vu32(v6, v9);
  v1 = ap_xnor_u64(v2, v0);
  v3 = ap_xnor_i32(v9, v4);
  v6 = ap_slice(v5, 60, 40);
  { long long ix = 0; for (int j = 0; j < 15; j++) { v2 = ap_add_i64(v4, ap_ldpi_u32((char *)G, &ix, 2)); v7 = ap_xor_i64(v5, j); } }
  v6 = ap_vadd_rep_vu16(v6, v6);
  v2 = ap_vsub_vu8(v8, v7);
  v5 = ap_xor_u64(v1, v5);
  { long long ix = 0; for (int j = 0; j < 18; j++) { v1 = ap_mul_i64(v9, ap_ldpi_i16((char *)G, &ix, 2)); v6 = ap_xor_i64(v0, j); } }
  v6 = (ap_word)((unsigned long long)(v5) * (unsigned long long)(v7) + 0ULL);
  for (int i41 = 0; i41 < nloop; i41++) {
    v6 = ap_cmov_eq_i4(v3, v5, v3);
    v1 = ap_xor_u8(v1, v2);
    v3 = ap_shr_u8(v2, (v0) & 7);
    v2 = ap_dot_acc_vu16(v8, v6, v0);
    v5 = ap_vreduce_add_vu8(v6);
    v3 = ap_cmov_lt_u8(v3, v4, v6);
    ap_st_u8(H + ((v5 & 7) * 4 / 1) * 1, v6);
    v3 = ap_slice(v4, 30, 13);
    v0 = ap_vcast_vi32_from_vu32(v1);
    v4 = ap_vreduce_add_vi16(v7);
  }
  { long long ix = 0; for (int j = 0; j < 16; j++) { v4 = ap_sub_i64(v0, ap_ldpi_i32((char *)G, &ix, 1)); v8 = ap_add_i32(v4, j); } }
  v3 = ap_cmov_eq_i32(v3, v8, v1);
  for (int i53 = 0; i53 < nlim; i53++) {
    v2 = ap_vsub_rep_vi16(v8, v5);
    v5 = ap_vsub_rep_vi8(v5, v8);
    v4 = ap_ld_u64((char *)G + ((v9 & 15) * 8 + 0));
    H[(v0 & 31)] = (unsigned char)(v6);
    v0 = ap_ld_i64((char *)G + ((v1 & 3) * 8 + 0));
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9;
  OUT[10] = q0[0] ^ q1[1]; OUT[11] = q2[0] ^ (q3[1] >> 3); return 0; }
