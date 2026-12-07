#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[14]; int nloop = 17, nlim = 12;
static const long long INIT[26] = {(long long)0xc37ff700edbeb60eULL,-292,-276,(long long)0x822dd382469c0d34ULL,(long long)0x36d2d3b3c8485bbdULL,(long long)0x192a5a3b48a61916ULL,136,(long long)0x9757e5c32330a2caULL,(long long)0x6a6b22a8c96cffd6ULL,-167,(long long)0x9a0ebf6db33f6e3dULL,(long long)0xd067a03d3f7fd9e1ULL,-216,222,-2,78,(long long)0xff0105ebf91580a7ULL,(long long)0xe7121a1d2d16bc7bULL,-5,-12,292,86,(long long)0xd8ddb311015320f7ULL,(long long)0x37da739fd12c8771ULL,149,-200};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v7 = ap_sub_i4(v2, v8);
  v4 = ap_shr_u16(v1, (v2) & 7);
  v7 = ap_addi_u16(v6, -100);
  v3 = ap_cmov_ge_i8(v9, v9, v5);
  v1 = ap_mul_i4(v3, v9);
  for (int i5 = 0; i5 < nlim; i5++) {
    v2 = ap_nor_i8(v6, v8);
    ap_st_u128((char *)G + (v5 & 3) * 16, q1);
    v1 = ap_nand_u8(v5, v9);
    q3[0] = v0; v2 = ap_xor_i64(q1[0], v0);
    v6 = ap_cmov_eq_u4(v2, v9, v1);
    if ((v9 & 7) != 0) { v6 = ap_add_i64(v1, v9); } else { v0 = ap_xor_i64(v0, v5); }
    v2 = ap_vadd_rep_vu32(v5, v8);
    ;
  }
  for (int i12 = 0; i12 < 16; i12++) {
    v0 = ap_addi_u64(v3, 128);
    v4 = ap_vadd_rep_vu32(v7, v9);
    v7 = (ap_word)((unsigned long long)(v7) * (unsigned long long)(v1) + 5ULL);
    v5 = ap_vadd_vi32(v9, v3);
    q1 = ap_ld_u128((char *)G + (v4 & 3) * 16);
    v3 = ap_vreduce_max_vu4(v3);
    v1 = v2 ^ ap_set(2, 37622);
    v2 = ap_vsub_vi8(v2, v8);
    ;
  }
  { long long ix = 120; for (int j = 0; j < 5; j++) { v7 = ap_add_i64(v8, ap_ldpi_i64((char *)G, &ix, -3)); v5 = ap_add_i32(v2, j); } }
  v8 = ap_vadd_vi8(v1, v1);
  v7 = ap_vreduce_min_vu32(v7);
  { long long ix = 124; for (int j = 0; j < 10; j++) { v8 = ap_mul_i64(v5, ap_ldpi_u32((char *)G, &ix, -3)); v2 = ap_add_i32(v4, j); } }
  for (int i24 = 0; i24 < nloop; i24++) {
    v8 = ap_shr_i64(v2, (v4) & 7);
    v9 = ap_dot_vi16(v6, v8);
    v3 = ap_vreduce_min_vi32(v9);
    v8 = ap_vreduce_add_vi16(v7);
    v2 = ap_vadd_vu8(v9, v8);
    v7 = ap_or_u8(v2, v7);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9;
  OUT[10] = q0[0] ^ q1[1]; OUT[11] = q2[0] ^ (q3[1] >> 3); return 0; }
