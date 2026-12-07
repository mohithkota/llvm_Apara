#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[20]; int nloop = 11, nlim = 21;
static const long long INIT[32] = {-195,147,(long long)0x79036b34fa9ee912ULL,(long long)0xa33c23ea0e7fc437ULL,73,-147,(long long)0x546d1e3444af0d2fULL,(long long)0xcdd8c12150e670f4ULL,266,(long long)0xb940db8885a02ed6ULL,(long long)0xb3d5d39652402c3dULL,76,(long long)0xcfa0117d05a77803ULL,(long long)0xc94945c61fd4d0f2ULL,(long long)0xa4ab25026b5cea30ULL,(long long)0x1d1951018b5d40a1ULL,(long long)0x5c9d439cec0e960aULL,(long long)0xf4cbfd3c0a421f22ULL,163,(long long)0xa507c938f1b63ba6ULL,59,47,(long long)0xd0469f4ca8e4bc45ULL,148,-281,(long long)0xa6803f9e395bbb80ULL,248,-2,(long long)0x2edea95576efaf32ULL,(long long)0xe5bfff5b2e7f518eULL,(long long)0xeab4f4e6a6b05e43ULL,300};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_nor_u64(v2, v1);
  v0 = ap_and_u8(v1, v1);
  v3 = ap_xor_i16(v0, v1);
  v3 = ap_sub_u8(v0, v0);
  v2 = ap_xnor_u8(v2, v1);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_sub_u64(v2, v0);
  v3 = ap_and_u8(v1, v2);
  v2 = ap_nand_i64(v2, v1);
  v1 = ap_and_i64(v1, v2);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < 8; i0++) {
    v0 = ap_abs_vi16(v11);
    v9 = ap_shr_i4(v2, (v9) & 7);
    v1 = ap_div_u4(v12, ((v15) & 7) | 1);
    v8 = ap_slice(v6, 25, 10);
    v10 = ap_and_u16(v10, v11);
    v2 = ap_addi_i8(v8, 65535);
    v12 = ap_shr_i8(v11, (v10) & 7);
  }
  { ap_u256 w = ap_ld_u256((char *)G + (v8 & 1) * 32); w[1] = v8; ap_st_u256((char *)G + (v15 & 1) * 32, w); v14 = ap_pack_64_16(w); }
  v6 = ap_or_i8(v5, v6);
  { long long ix = 0; for (int j = 0; j < 12; j++) { v0 = ap_xor_i64(v9, ap_ldpi_u32((char *)G, &ix, 2)); v3 = ap_xor_i64(v14, j); } }
  v14 = ap_ld_u16((char *)G + ((v10 & 3) * 8 + 2));
  v3 = ap_abs_vi8(v0);
  v9 = ap_ld_i64((char *)G + ((v9 & 7) * 8 + 0));
  v2 = ap_add_i8(v9, v1);
  ap_st_u16((char *)G + ((v4 & 7) * 8 + 4), v13);
  v4 = ap_slice(v12, 34, 8);
  v12 = ap_vreduce_min_vi16(v11);
  { long long ix = 0; for (int j = 0; j < 15; j++) { v12 = ap_mul_i64(v14, ap_ldpi_u32((char *)G, &ix, 2)); v2 = ap_xor_i64(v1, j); } }
  v2 = ap_vreduce_mul_vi32(v5);
  for (int i19 = 0; i19 < 12; i19++) {
    v6 = ap_shl_u32(v11, (v7) & 7);
    ap_st_u128((char *)G + (v0 & 3) * 16, q3);
    v14 = ap_add_i4(v7, v1);
    v6 = ap_slice(v1, 26, 6);
    v11 = ap_vadd_rep_vi8(v1, v14);
    v4 = ap_add_i16(v4, v0);
    if ((v1 & 7) == 0) { v13 = ap_add_i64(v13, v13); } else { v12 = ap_xor_i64(v0, v14); }
    ;
  }
  v13 = ap_sub_u32(v3, v14);
  v6 = ap_dot_acc_vu32(v5, v14, v14);
  { long long ix = 0; for (int j = 0; j < 25; j++) { v12 = ap_sub_i64(v1, ap_ldpi_i32((char *)G, &ix, 1)); v2 = ap_xor_i64(v12, j); } }
  v1 = ap_xor_u4(v6, v11);
  v15 = ap_cmov_gt_u16(v1, v8, v3);
  { long long ix = 126; for (int j = 0; j < 21; j++) { v2 = ap_xor_i64(v3, ap_ldpi_i16((char *)G, &ix, -1)); v0 = ap_add_i32(v13, j); } }
  v15 = ap_addi_i32(v5, -32768);
  v4 = ap_vcast_vu8_from_vi8(v4);
  { long long ix = 0; for (int j = 0; j < 23; j++) { v0 = ap_xor_i64(v4, ap_ldpi_u16((char *)G, &ix, 2)); v13 = ap_xor_i64(v12, j); } }
  for (int i35 = 0; i35 < nloop; i35++) {
    v8 = ap_vmul_rep_vu32(v15, v0);
    v7 = (ap_word)((unsigned long long)(v13) * (unsigned long long)(v5) + 100ULL);
    q0 = ap_ld_u128((char *)G + (v15 & 3) * 16);
    v4 = ap_and_u32(v0, v11);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15;
  OUT[16] = q0[0] ^ q1[1]; OUT[17] = q2[0] ^ (q3[1] >> 3); return 0; }
