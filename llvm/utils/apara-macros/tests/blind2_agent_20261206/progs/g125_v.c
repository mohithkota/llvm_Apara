#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[14]; int nloop = 28, nlim = 36;
static volatile const long long INIT[26] = {59,(long long)0x9d6ec9fc4e57e501ULL,-223,-142,(long long)0xd3ca3b52ab335bd6ULL,(long long)0xc05d6bcb19a2444dULL,(long long)0x7d6a99cc285fca21ULL,202,-250,(long long)0xa1f2098b9b27d65fULL,(long long)0x71edaaf6ddcdee1ULL,-118,-236,(long long)0xeb04aafac8e4ad7dULL,(long long)0x6065d46b16260f7aULL,(long long)0x8e2d400858f49bdULL,(long long)0x1dfac46c9fb488c0ULL,81,(long long)0xc3c72ae26c2a66fbULL,(long long)0x6d3764d002080bf4ULL,-52,201,280,115,223,(long long)0x75101502d2ba797bULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v4 = (ap_word)((unsigned long long)(v8) * (unsigned long long)(v5) + 1ULL);
  for (int i1 = 0; i1 < nlim; i1++) {
    v6 = ap_ld_u64((char *)G + ((v5 & 15) * 8 + 0));
    v8 = ap_or_i8(v3, v9);
    v6 = ap_vsub_rep_vi32(v0, v1);
    v3 = ap_addi_i16(v1, 128);
    v5 = ap_cmov_lt_i32(v4, v4, v8);
    v6 = ap_shr_u8(v3, (v9) & 7);
    v8 = ap_cmov_ge_u16(v8, v4, v5);
    v0 = ap_addi_u32(v8, 128);
    ;
  }
  v5 = ap_cmov_le_u32(v3, v1, v6);
  v7 = ap_vreduce_add_vi16(v6);
  v1 = ap_shr_u32(v1, (v6) & 7);
  v2 = ap_add_u64(v5, v7);
  for (int i13 = 0; i13 < nloop; i13++) {
    v8 = ap_abs_vi32(v1);
    v4 = ap_abs_vi4(v9);
    ap_st_u128((char *)G + (v2 & 3) * 16, q1);
    v6 = ap_vsub_rep_vu8(v3, v0);
    v1 = ap_vreduce_add_vu32(v2);
    v9 = ap_shl_u32(v3, (v6) & 7);
    ;
  }
  { long long ix = 124; for (int j = 0; j < 29; j++) { v1 = ap_mul_i64(v6, ap_ldpi_i32((char *)G, &ix, -1)); v8 = ap_add_i32(v5, j); } }
  for (int i20 = 0; i20 < nloop; i20++) {
    v8 = ap_dot_vu32(v1, v0);
    v6 = ap_and_i32(v3, v2);
    v5 = ap_and_u64(v8, v0);
    v6 = ap_abs_vu8(v5);
    v8 = ap_xnor_i4(v0, v0);
    v5 = ap_slice(v2, 36, 5);
    v5 = ap_xor_u4(v5, v2);
    v0 = ap_ld_i16((char *)G + ((v0 & 15) * 8 + 0));
  }
  { long long ix = 0; for (int j = 0; j < 10; j++) { v4 = ap_sub_i64(v5, ap_ldpi_i8((char *)G, &ix, 1)); v3 = ap_xor_i64(v4, j); } }
  v2 = ap_slice(v7, 53, 39);
  v6 = ap_dot_vi4(v2, v1);
  v1 = ap_mul_i8(v0, v7);
  v1 = v4 ^ ap_set(0, 31646);
  v2 = ap_vmul_rep_vi8(v7, v8);
  v1 = ap_vmul_rep_vu32(v9, v7);
  { long long ix = 0; for (int j = 0; j < 26; j++) { v4 = ap_mul_i64(v6, ap_ldpi_i8((char *)G, &ix, 1)); v4 = ap_add_i32(v1, j); } }
  v4 = ap_shl_i8(v1, (v9) & 7);
  v9 = ap_vmul_rep_vi16(v2, v7);
  for (int i38 = 0; i38 < 33; i38++) {
    v2 = ap_vreduce_add_vu32(v6);
    v6 = ap_vmul_rep_vi8(v9, v7);
    ap_st_u16((char *)G + ((v7 & 15) * 8 + 4), v8);
    v3 = ap_vreduce_add_vi16(v9);
    ap_st_u32((char *)G + ((v4 & 7) * 8 + 4), v7);
    v2 = ap_nand_u32(v0, v0);
    ;
  }
  v8 = ap_and_u64(v7, v2);
  v7 = ap_xor_u64(v8, v0);
  v2 = ap_dot_vi16(v6, v1);
  q1[1] = v0; v2 = ap_xor_i64(q1[0], v3);
  for (int i48 = 0; i48 < 16; i48++) {
    v4 = ap_xor_i16(v0, v0);
    v6 = ap_add_u4(v0, v8);
    v3 = ap_vadd_vi16(v2, v7);
    v1 = ap_or_i16(v6, v9);
    v6 = ap_dot_vi16(v3, v0);
    v5 = ap_ld_be32((char *)G + (((v6 & 7) * 8) + 0));
    ap_st_i8((char *)G + ((v4 & 15) * 8 + 5), v6);
    v9 = ap_add_i4(v6, v6);
    v8 = ap_ld_u8((char *)G + ((v6 & 15) * 8 + 4));
    v8 = ap_vreduce_max_vi32(v7);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9;
  OUT[10] = q0[0] ^ q1[1]; OUT[11] = q2[0] ^ (q3[1] >> 3); return 0; }
