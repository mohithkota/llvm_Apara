#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[28]; int nloop = 22, nlim = 22;
static const long long INIT[40] = {78,(long long)0x7d4bf397761b2948ULL,(long long)0x1b6841b7752d52e3ULL,-6,293,(long long)0x221f322e1eccad57ULL,(long long)0x2d0cfc96de5a01beULL,-121,(long long)0xfd4b7086b3530eeULL,(long long)0x1a44a11971b26391ULL,(long long)0x4d3ef6c3bcf04ed2ULL,(long long)0x816e494fb745f7d6ULL,179,(long long)0x571d4f021a86e496ULL,214,(long long)0x656346afa36aa26dULL,-173,204,(long long)0xc1dc6f9e6eebb467ULL,297,-67,152,(long long)0xaf4e0a354df8c36aULL,182,(long long)0x369d567733aeee4eULL,235,(long long)0x87a1cf661e65967ULL,196,(long long)0xb694629f702b6f0fULL,(long long)0x218ebab44ef4cc50ULL,(long long)0x6a084ffe8c0cc97dULL,-194,(long long)0x9fd7a1f8f33e80a6ULL,(long long)0x8368642ba9712065ULL,(long long)0x4330950f715d9ad2ULL,(long long)0x16fd3ab64c260fc1ULL,276,(long long)0xb9ab3647bd7d68c5ULL,(long long)0xab9e5cefbbfbb31cULL,(long long)0x668343b9109fb03ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_or_u8(v1, v3);
  v0 = ap_and_u8(v0, v1);
  v2 = ap_xnor_i4(v0, v0);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_xor_i32(v1, v0);
  v1 = ap_mul_i32(v2, v0);
  v1 = ap_xor_u32(v1, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  q3 = ap_ld_u128((char *)G + (v20 & 3) * 16);
  for (int i1 = 0; i1 < nlim; i1++) {
    v1 = ap_ld_be32((char *)G + (((v7 & 7) * 8) + 0));
    v7 = ap_shr_u8(v4, (v14) & 7);
    v8 = ap_shr_u4(v12, (v10) & 7);
    v4 = ap_vadd_vi16(v17, v19);
    v4 = ap_addi_i64(v14, 100);
    v15 = ap_vsub_rep_vi8(v20, v21);
    v20 = ap_div_i4(v17, ((v20) & 7) | 1);
    v7 = ap_vcast_vu32_from_vi32(v20);
    v15 = ap_cmov_lt_i64(v8, v22, v14);
  }
  v23 = ap_addi_u64(v17, 305419896);
  v17 = ap_cmov_eq_i64(v2, v14, v8);
  { long long ix = 0; for (int j = 0; j < 10; j++) { v3 = ap_xor_i64(v15, ap_ldpi_u32((char *)G, &ix, 3)); v8 = ap_add_i32(v7, j); } }
  ap_st_i64((char *)G + ((v4 & 7) * 8 + 0), v10);
  { long long ix = 126; for (int j = 0; j < 17; j++) { v1 = ap_mul_i64(v10, ap_ldpi_i16((char *)G, &ix, -3)); v1 = ap_add_i32(v16, j); } }
  v0 = ap_or_i16(v15, v21);
  for (int i16 = 0; i16 < nloop; i16++) {
    v23 = ap_xnor_i32(v20, v21);
    v19 = ap_vreduce_mul_vi32(v12);
    v13 = ap_dot_vu32(v5, v15);
    v7 = ap_addi_i32(v16, -305419896);
    v12 = ap_vadd_vi16(v2, v11);
  }
  ap_st_i32((char *)G + ((v8 & 15) * 8 + 0), v14);
  v11 = ap_vmul_rep_vi8(v10, v14);
  v2 = ap_addi_u8(v0, 255);
  { long long ix = 127; for (int j = 0; j < 28; j++) { v0 = ap_xor_i64(v3, ap_ldpi_u8((char *)G, &ix, -2)); v11 = ap_xor_i64(v1, j); } }
  for (int i25 = 0; i25 < 12; i25++) {
    v5 = ap_vmul_rep_vu8(v6, v3);
    v20 = ap_or_u32(v22, v17);
    v0 = ap_vadd_rep_vu16(v1, v20);
    q0[1] = v16; v17 = ap_xor_i64(q0[1], v6);
    v19 = ap_dot_vi16(v7, v3);
    { ap_u256 w = ap_ld_u256((char *)G + (v3 & 1) * 32); w[3] = v23; ap_st_u256((char *)G + (v0 & 1) * 32, w); v21 = ap_pack_64_16(w); }
    q0[1] = v10; v9 = ap_xor_i64(q2[0], v23);
    ap_st_u128((char *)G + (v16 & 3) * 16, q0);
    v6 = ap_and_i8(v20, v4);
  }
  v14 = ap_shl_i16(v22, (v12) & 7);
  v13 = ap_ld_u64((char *)G + ((v21 & 3) * 8 + 0));
  v13 = ap_ld_be64((char *)G + (((v9 & 7) * 8) + 0));
  for (int i37 = 0; i37 < nloop; i37++) {
    v16 = ap_shl_u64(v21, (v22) & 7);
    v18 = (ap_word)((unsigned long long)(v0) * (unsigned long long)(v9) + 255ULL);
    v7 = ap_xor_i8(v6, v23);
    v19 = ap_addi_i4(v1, 5);
    v9 = ap_xnor_u32(v10, v4);
    v10 = (ap_word)((unsigned long long)(v10) * (unsigned long long)(v11) + 305419896ULL);
    v10 = ap_div_u4(v2, ((v15) & 7) | 1);
    q3[0] = v11; v7 = ap_xor_i64(q2[1], v20);
    v7 = ap_xor_u16(v16, v20);
    ap_st_u64((char *)G + ((v6 & 15) * 8 + 0), v16);
  }
  ap_st_u8((char *)G + ((v23 & 3) * 8 + 7), v4);
  v18 = h0(v15, v10);
  { long long ix = 127; for (int j = 0; j < 8; j++) { v7 = ap_mul_i64(v23, ap_ldpi_u8((char *)G, &ix, -2)); v6 = ap_add_i32(v8, j); } }
  v18 = ap_div_u4(v5, ((v11) & 7) | 1);
  v10 = ap_xnor_u16(v13, v12);
  v10 = ap_cmov_eq_i32(v19, v12, v0);
  v13 = ap_dot_acc_vi4(v17, v9, v4);
  v1 = ap_vsub_rep_vi16(v6, v1);
  { long long ix = 120; for (int j = 0; j < 15; j++) { v8 = ap_add_i64(v23, ap_ldpi_i64((char *)G, &ix, -1)); v4 = ap_xor_i64(v11, j); } }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
