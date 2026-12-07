#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[10]; int nloop = 34, nlim = 40;
static volatile const long long INIT[22] = {235,(long long)0x4922573f549bf87cULL,(long long)0x6c11083fa31afb7dULL,(long long)0xf7f9f5bfb9fe8989ULL,142,-276,(long long)0xdc0d35ddf8b4b6f0ULL,47,(long long)0x2638d7ea3ab5d167ULL,(long long)0xc9120a996e03bb80ULL,(long long)0x3c65a4ffefd8912fULL,242,(long long)0x528c30e6a6ee2faaULL,(long long)0x253da71305ad9390ULL,171,(long long)0x9a564d4cbc8c761bULL,-291,(long long)0xdae9ea07dddc43a0ULL,-36,(long long)0x8855a9dc0c1cf261ULL,(long long)0xc0e0acfcfe557d74ULL,-110};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < nlim; i0++) {
    v1 = ap_cmov_eq_i8(v1, v1, v4);
    v2 = ap_mul_i4(v3, v5);
    v5 = ap_vmul_vi8(v4, v3);
    v3 = ap_ld_u16((char *)G + ((v4 & 7) * 8 + 6));
    v3 = ap_vmul_vi8(v5, v3);
    v3 = ap_cmov_ne_i32(v1, v5, v3);
    v5 = ap_vadd_vi8(v0, v0);
    v4 = v3 ^ ap_set(5, 61886);
    ;
  }
  { long long ix = 0; for (int j = 0; j < 21; j++) { v1 = ap_xor_i64(v5, ap_ldpi_i32((char *)G, &ix, 1)); v0 = ap_add_i32(v5, j); } }
  for (int i9 = 0; i9 < nlim; i9++) {
    v1 = ap_vcast_vi16_from_vu16(v4);
    v0 = ap_addi_i4(v1, 65535);
    v5 = ap_vsub_rep_vu32(v4, v1);
    v5 = ap_vcast_vu32_from_vi32(v0);
    v3 = ap_xnor_u64(v3, v2);
    v5 = ap_and_i4(v3, v4);
    v1 = ap_nand_u64(v3, v1);
    v1 = ap_shl_u4(v2, (v1) & 7);
    v5 = ap_abs_vi16(v0);
    q2 = ap_ld_u128((char *)G + (v4 & 3) * 16);
    ;
  }
  v0 = ap_div_i64(v5, ((v0) & 7) | 1);
  for (int i20 = 0; i20 < nlim; i20++) {
    v1 = ap_vcast_vi16_from_vu16(v4);
    v1 = ap_cmov_le_u4(v3, v5, v4);
    ap_st_i8((char *)G + ((v0 & 15) * 8 + 4), v4);
    v1 = ap_vadd_rep_vu16(v5, v1);
    v4 = ap_vadd_vu8(v5, v5);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5;
  OUT[6] = q0[0] ^ q1[1]; OUT[7] = q2[0] ^ (q3[1] >> 3); return 0; }
