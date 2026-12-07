#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[28]; int nloop = 39, nlim = 20;
static volatile const long long INIT[40] = {46,-267,-12,-30,-77,(long long)0x6c4d7bac80ec4ca3ULL,(long long)0xdbeafcd5492d41c6ULL,(long long)0xe88878c401d52d3bULL,31,279,-3,(long long)0x20e0d5d1f591fa78ULL,31,(long long)0x5416071efce580baULL,(long long)0x11841dd2e0d6270aULL,-227,(long long)0x7ec9add9d73097c4ULL,-115,(long long)0x7e72bda364621bdeULL,(long long)0x66c249ce44c43aeeULL,255,-264,292,(long long)0x8cd71d5d67149af2ULL,(long long)0x3bb4fc9e475ecb1dULL,(long long)0x4396a76f6cd739ecULL,178,244,-270,286,(long long)0x24e3c0be5e924de6ULL,(long long)0x1769e3e2d16dddfULL,(long long)0xcb80ed8f18a1137dULL,-99,-51,(long long)0x299e8612fdc2084bULL,37,(long long)0xc46768ef76ea4091ULL,217,138};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_mul_i8(v0, v0);
  v3 = ap_add_i8(v1, v3);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v7 = ap_pack_64_32(v17, v5);
  q0[1] = v3; v0 = ap_xor_i64(q3[0], v17);
  v8 = ap_shr_u64(v14, (v19) & 7);
  { long long ix = 0; for (int j = 0; j < 6; j++) { v9 = ap_add_i64(v7, ap_ldpi_u8((char *)G, &ix, 1)); v10 = ap_add_i32(v18, j); } }
  v20 = ap_nor_u64(v8, v20);
  v1 = ap_sub_u8(v12, v19);
  v16 = ap_cmov_ne_i16(v16, v13, v1);
  for (int i7 = 0; i7 < 16; i7++) {
    v5 = ap_addi_i32(v17, 255);
    v23 = ap_xor_u32(v13, v10);
    v5 = ap_slice(v5, 59, 2);
    v0 = ap_xor_i64(v7, v10);
    v9 = ap_ld_i32((char *)G + ((v22 & 15) * 8 + 0));
    v11 = v10 ^ ap_set(6, 47289);
  }
  v9 = ap_xnor_u64(v7, v18);
  { long long ix = 0; for (int j = 0; j < 15; j++) { v0 = ap_xor_i64(v8, ap_ldpi_i32((char *)G, &ix, 2)); v0 = ap_xor_i64(v15, j); } }
  v4 = ap_vcast_vu32_from_vi32(v15);
  v16 = ap_add_i8(v3, v17);
  v18 = ap_slice(v13, 25, 22);
  v7 = (ap_word)((unsigned long long)(v8) * (unsigned long long)(v5) + 5ULL);
  for (int i19 = 0; i19 < nloop; i19++) {
    v23 = ap_addi_i64(v16, -1);
    v19 = ap_addi_u16(v20, -1);
    v9 = ap_or_u8(v0, v11);
    v7 = ap_nor_i64(v4, v22);
    v10 = ap_ld_be32((char *)G + (((v8 & 7) * 8) + 0));
    v14 = ap_xnor_i16(v5, v8);
  }
  v22 = ap_nor_i64(v19, v2);
  v20 = ap_vreduce_add_vi32(v0);
  v16 = ap_or_i4(v7, v14);
  v13 = ap_dot_vu32(v13, v15);
  v3 = ap_vreduce_add_vu32(v19);
  for (int i30 = 0; i30 < nloop; i30++) {
    v3 = v16 ^ ap_set(1, 29955);
    v1 = ap_dot_vi4(v14, v1);
    q1[1] = v1; v11 = ap_xor_i64(q2[0], v7);
    v18 = ap_xor_i32(v1, v3);
    v14 = ap_addi_i32(v3, 127);
    v21 = ap_dot_acc_vi16(v18, v19, v15);
    v0 = ap_nand_i32(v1, v9);
    v14 = ap_vcast_vu16_from_vi16(v16);
    if ((v21 & 3) == 1) { v19 = ap_add_i64(v10, v6); } else { v1 = ap_xor_i64(v3, v3); }
  }
  v2 = ap_abs_vi8(v0);
  v2 = ap_vreduce_max_vu4(v2);
  v8 = ap_vcast_vi8_from_vu8(v7);
  v16 = h0(v1, v2);
  v1 = ap_dot_vu16(v13, v5);
  v13 = ap_and_i8(v14, v14);
  v17 = ap_xnor_u64(v21, v6);
  for (int i46 = 0; i46 < 8; i46++) {
    q1 = ap_ld_u128((char *)G + (v10 & 3) * 16);
    v4 = ap_xnor_i32(v6, v4);
    ap_st_i32((char *)G + ((v21 & 7) * 8 + 4), v13);
    v17 = ap_cmov_lt_u8(v16, v2, v16);
    q0 = ap_ld_u128((char *)G + (v12 & 3) * 16);
    v1 = ap_div_i16(v23, ((v16) & 7) | 1);
    v5 = ap_and_i8(v18, v1);
    v20 = ap_slice(v4, 39, 18);
    ;
  }
  v1 = ap_vsub_rep_vi16(v0, v4);
  { long long ix = 0; for (int j = 0; j < 5; j++) { v2 = ap_sub_i64(v10, ap_ldpi_i8((char *)G, &ix, 1)); v10 = ap_add_i32(v8, j); } }
  v8 = ap_dot_vi16(v0, v4);
  v23 = ap_div_i64(v9, ((v13) & 7) | 1);
  v21 = ap_add_i32(v2, v9);
  v21 = ap_and_u8(v19, v9);
  v11 = ap_or_i8(v6, v12);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
