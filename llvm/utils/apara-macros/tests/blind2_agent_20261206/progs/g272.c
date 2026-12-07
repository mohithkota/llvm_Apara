#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[28]; int nloop = 13, nlim = 31;
static const long long INIT[40] = {(long long)0xb0a2af67fbdeac2cULL,(long long)0x9c49ea4e88f29748ULL,(long long)0xf662dc898255b94eULL,(long long)0x2b2368e4de493212ULL,(long long)0x58b24abfc313f53ULL,(long long)0x228919295b2e55a6ULL,-49,(long long)0x3af8d758f8a38b2bULL,275,-159,(long long)0x72b103f177dd5af7ULL,121,(long long)0x272584479a7b3158ULL,(long long)0x1790c182e30c8e9cULL,-110,(long long)0x748863295516d3a8ULL,(long long)0x74bc089d7422fb03ULL,52,-273,-75,(long long)0x1e7651d88db8a930ULL,(long long)0x7297b81c063bff6aULL,(long long)0x8f9b764693d07429ULL,(long long)0x510150a130aa3d7eULL,(long long)0x27ac84a5f2d8b1f9ULL,(long long)0x693fb2ed085377ceULL,-33,(long long)0xf1ca3e04e43ee3d0ULL,-108,(long long)0x9e8843c6c4c79e5dULL,-169,123,114,-76,(long long)0x79755adc8487e0adULL,(long long)0x472238a57ef7cee5ULL,-85,(long long)0x4254a48b985ce91ULL,-27,-151};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_or_u16(v1, v3);
  v3 = ap_xor_u32(v0, v1);
  v3 = ap_add_u4(v2, v3);
  v3 = ap_xnor_i64(v3, v1);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  { long long ix = 127; for (int j = 0; j < 25; j++) { v18 = ap_mul_i64(v0, ap_ldpi_i8((char *)G, &ix, -1)); v11 = ap_add_i32(v5, j); } }
  v8 = ap_addi_u32(v8, -305419896);
  v2 = ap_xnor_i16(v18, v18);
  v9 = ap_mul_u64(v7, v13);
  for (int i4 = 0; i4 < 12; i4++) {
    v19 = ap_shl_u32(v23, (v15) & 7);
    v20 = ap_dot_vi32(v7, v14);
    ap_st_u8((char *)G + ((v11 & 7) * 8 + 1), v12);
    v22 = ap_nor_u4(v6, v13);
    v21 = ap_vsub_vi8(v6, v3);
    v23 = ap_vcast_vu16_from_vi16(v9);
    v7 = v13 ^ ap_set(0, 11564);
    v2 = ap_nand_u64(v11, v0);
    v3 = ap_vmul_vi32(v7, v18);
  }
  v4 = ap_shr_i8(v8, (v9) & 7);
  v3 = ap_vadd_rep_vi32(v12, v10);
  for (int i15 = 0; i15 < nlim; i15++) {
    v17 = ap_shr_u64(v13, (v23) & 7);
    v6 = ap_div_i4(v14, ((v9) & 7) | 1);
    q0 = ap_ld_u128((char *)G + (v5 & 3) * 16);
    v2 = ap_div_u16(v3, ((v5) & 7) | 1);
  }
  v9 = ap_vcast_vu32_from_vi32(v6);
  for (int i20 = 0; i20 < 12; i20++) {
    ap_st_u16((char *)G + ((v9 & 3) * 8 + 6), v7);
    v18 = ap_addi_i16(v10, -100);
    v20 = ap_div_i4(v12, ((v13) & 7) | 1);
    q1[0] = v4; v12 = ap_xor_i64(q3[0], v10);
    v13 = ap_slice(v0, 55, 15);
    ;
  }
  v20 = ap_slice(v23, 61, 45);
  v4 = ap_abs_vi8(v12);
  v23 = ap_sub_i64(v20, v22);
  for (int i28 = 0; i28 < 12; i28++) {
    v14 = ap_vadd_vu32(v16, v18);
    v6 = ap_xor_u32(v12, v5);
    v19 = ap_slice(v13, 40, 31);
    v18 = ap_ld_u64((char *)G + ((v2 & 15) * 8 + 0));
    v23 = ap_div_i16(v10, ((v15) & 7) | 1);
    v15 = ap_addi_i16(v16, 65535);
    q1[0] = v2; v13 = ap_xor_i64(q1[1], v5);
    v22 = ap_vcast_vu8_from_vi8(v0);
    v11 = ap_cmov_gt_i8(v21, v15, v13);
    v2 = ap_addi_u16(v22, 305419896);
    ;
  }
  v18 = ap_vreduce_add_vi8(v0);
  v23 = ap_vmul_vi8(v1, v11);
  v10 = ap_cmov_gt_u4(v16, v11, v10);
  for (int i41 = 0; i41 < nloop; i41++) {
    v17 = ap_nand_i8(v0, v5);
    v2 = ap_addi_i16(v20, 65535);
    v19 = ap_vreduce_add_vu4(v5);
    ap_st_u16((char *)G + ((v18 & 15) * 8 + 2), v16);
    v18 = ap_div_i32(v14, ((v13) & 7) | 1);
    v3 = ap_vreduce_min_vi4(v5);
    v15 = ap_pack_64_32(v1, v20);
    v23 = ap_slice(v7, 34, 10);
    ;
  }
  v22 = ap_nor_i64(v13, v0);
  { long long ix = 127; for (int j = 0; j < 6; j++) { v19 = ap_xor_i64(v8, ap_ldpi_u8((char *)G, &ix, -2)); v14 = ap_add_i32(v15, j); } }
  v10 = ap_xnor_i8(v6, v8);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
