#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[10]; int nloop = 25, nlim = 24;
static volatile const long long INIT[22] = {(long long)0x580ca8f0e11e0d3ULL,291,(long long)0xfad91520c097f72ULL,(long long)0x301ff6bf18ee0998ULL,(long long)0x62ba7562106c6be8ULL,(long long)0x67b7ce2a080bec9bULL,(long long)0xf9ae196d7484c68aULL,(long long)0xa344dd7840e8d9e1ULL,(long long)0x48b2247b8784f0b3ULL,(long long)0xf81ddbefadfa52f5ULL,(long long)0x31cb98e45f67d5bbULL,(long long)0x84c7ded4b97d9c2bULL,(long long)0x29cb842a0017c3c2ULL,(long long)0x58d75241b83a2e5dULL,(long long)0x6c04ff73d3834b05ULL,-140,(long long)0x1e0cfd181b797c80ULL,-13,-57,(long long)0xc11fdbaaca6ca674ULL,-46,164};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v1 = (ap_word)((unsigned long long)(v5) * (unsigned long long)(v1) + 1ULL);
  { long long ix = 0; for (int j = 0; j < 6; j++) { v4 = ap_xor_i64(v0, ap_ldpi_i32((char *)G, &ix, 1)); v2 = ap_add_i32(v0, j); } }
  for (int i2 = 0; i2 < 33; i2++) {
    v3 = ap_div_u32(v2, ((v0) & 7) | 1);
    v2 = ap_addi_u4(v2, 5);
    v3 = ap_nor_i64(v1, v4);
    v2 = ap_ld_u16((char *)G + ((v0 & 7) * 8 + 6));
    q0 = ap_ld_u128((char *)G + (v0 & 3) * 16);
    v1 = (ap_word)((unsigned long long)(v0) * (unsigned long long)(v2) + 100ULL);
    v1 = ap_div_i64(v2, ((v0) & 7) | 1);
    v1 = ap_vmul_vi32(v1, v4);
    ;
  }
  v1 = ap_ld_i64((char *)G + ((v2 & 7) * 8 + 0));
  v1 = v3 ^ ap_set(2, 38622);
  v5 = ap_ld_be32((char *)G + (((v4 & 7) * 8) + 0));
  for (int i13 = 0; i13 < 33; i13++) {
    v3 = ap_shl_u16(v0, (v4) & 7);
    v5 = ap_vadd_rep_vi16(v2, v0);
    v2 = (ap_word)((unsigned long long)(v4) * (unsigned long long)(v1) + 100ULL);
    v4 = ap_vreduce_min_vi32(v2);
    v5 = ap_vmul_vu32(v5, v1);
    v1 = ap_xor_i32(v0, v5);
    v1 = ap_div_u16(v2, ((v1) & 7) | 1);
    v4 = ap_cmov_gt_i64(v2, v3, v1);
    ;
  }
  ap_st_i32((char *)G + ((v4 & 15) * 8 + 0), v4);
  v2 = ap_sub_u16(v1, v4);
  for (int i23 = 0; i23 < 16; i23++) {
    ap_st_u128((char *)G + (v0 & 3) * 16, q1);
    v3 = ap_or_u8(v1, v0);
    v5 = ap_addi_i32(v3, 32767);
    v2 = ap_cmov_lt_u32(v2, v0, v1);
    v4 = ap_or_u16(v2, v0);
    if ((v5 & 1) == 0) { v3 = ap_add_i64(v4, v1); } else { v3 = ap_xor_i64(v2, v4); }
    v2 = ap_nand_u32(v2, v5);
    v2 = ap_cmov_eq_i8(v1, v5, v5);
    q0 = ap_ld_u128((char *)G + (v0 & 3) * 16);
    v1 = ap_div_i64(v2, ((v1) & 7) | 1);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5;
  OUT[6] = q0[0] ^ q1[1]; OUT[7] = q2[0] ^ (q3[1] >> 3); return 0; }
