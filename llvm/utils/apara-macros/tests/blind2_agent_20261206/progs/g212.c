#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[28]; int nloop = 11, nlim = 37;
static const long long INIT[40] = {(long long)0x216944ed8eff7021ULL,(long long)0x4b43ece70bb06fd3ULL,234,(long long)0x22b48fbbe1608b96ULL,132,(long long)0x4e8bdaae11e1872eULL,-136,(long long)0xdba069349d3eedcULL,(long long)0x575fc69253b81701ULL,(long long)0x4b72f6ff75dadd96ULL,(long long)0x9a89b2f5863f2dfeULL,(long long)0x8f1bfeed427802a8ULL,(long long)0xa7e0a970afca2d5aULL,-82,283,(long long)0x88eddb7ef19c49d6ULL,-244,-210,(long long)0xc9286ff6e4dedd75ULL,196,82,(long long)0x3d0d383348643338ULL,(long long)0x9ca39cb03893eec6ULL,(long long)0x41fa211ff8fd0274ULL,-162,(long long)0xc3bdcb8fd076e805ULL,(long long)0xcdd8c9175fce6a7dULL,-21,-272,15,189,(long long)0xed7768a1b73ba143ULL,(long long)0xd7af64508c159315ULL,(long long)0xc42030ad131282dULL,(long long)0xfb6897846665996eULL,72,(long long)0xee2b1a40f309929eULL,(long long)0xca88d9fe505813c9ULL,(long long)0x450ce8ad32aa7012ULL,-212};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_nand_u16(v0, v0);
  v2 = ap_add_u8(v2, v0);
  v1 = ap_mul_u64(v1, v1);
  v1 = ap_mul_i8(v3, v1);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_nand_i4(v2, v1);
  v3 = ap_xnor_u16(v3, v2);
  v0 = ap_xor_u16(v3, v2);
  v3 = ap_xnor_i4(v1, v0);
  v1 = ap_xor_u64(v0, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  { long long ix = 0; for (int j = 0; j < 29; j++) { v2 = ap_mul_i64(v8, ap_ldpi_i16((char *)G, &ix, 2)); v22 = ap_xor_i64(v22, j); } }
  v10 = ap_addi_u8(v7, -32768);
  v6 = ap_abs_vu4(v6);
  for (int i3 = 0; i3 < 12; i3++) {
    v17 = ap_mul_i64(v22, v10);
    v8 = ap_nor_u32(v12, v13);
    v22 = ap_shl_i8(v6, (v8) & 7);
    v22 = ap_add_i16(v6, v0);
    ap_st_i32((char *)G + ((v17 & 3) * 8 + 0), v22);
    v12 = ap_slice(v11, 23, 7);
    v15 = ap_add_i4(v11, v15);
    v11 = ap_ld_i16((char *)G + ((v19 & 15) * 8 + 2));
    v4 = ap_or_u32(v23, v11);
  }
  { long long ix = 0; for (int j = 0; j < 10; j++) { v20 = ap_sub_i64(v8, ap_ldpi_i32((char *)G, &ix, 3)); v11 = ap_xor_i64(v8, j); } }
  v17 = ap_vadd_rep_vi32(v3, v1);
  v18 = ap_abs_vi32(v4);
  for (int i15 = 0; i15 < nloop; i15++) {
    v9 = ap_slice(v20, 20, 3);
    v3 = ap_cmov_eq_i64(v8, v19, v0);
    v21 = ap_div_i32(v7, ((v10) & 7) | 1);
    v3 = ap_vcast_vu32_from_vi32(v4);
    v13 = ap_xor_u4(v7, v22);
    v12 = ap_vadd_rep_vi16(v10, v0);
    ;
  }
  ap_st_u128((char *)G + (v4 & 3) * 16, q2);
  v6 = ap_shl_i8(v23, (v18) & 7);
  v11 = ap_and_u64(v8, v6);
  v23 = ap_vcast_vi32_from_vu32(v10);
  v2 = ap_nor_u4(v8, v5);
  v5 = ap_vadd_rep_vu32(v19, v19);
  for (int i27 = 0; i27 < 8; i27++) {
    v21 = (ap_word)((unsigned long long)(v7) * (unsigned long long)(v6) + 5ULL);
    v13 = ap_vsub_rep_vi32(v9, v23);
    v18 = ap_vsub_rep_vu16(v7, v17);
    v0 = ap_slice(v12, 8, 4);
    v21 = ap_shl_i8(v14, (v5) & 7);
    v5 = ap_vreduce_min_vu8(v18);
    v21 = ap_addi_u32(v0, 1);
    v20 = (ap_word)((unsigned long long)(v20) * (unsigned long long)(v23) + 100ULL);
    v23 = ap_xnor_i8(v15, v0);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
