#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[28]; int nloop = 32, nlim = 5;
static const long long INIT[40] = {(long long)0xbef831f73debe6c5ULL,(long long)0xc15e894208beffe6ULL,(long long)0xabadcbb32fab51d4ULL,(long long)0x3c6919fed7936a7aULL,(long long)0xb7ef2b44fb43856eULL,-53,69,-46,173,(long long)0x4c10bbc83cbc07bcULL,(long long)0x2d65ae1c7ccea193ULL,(long long)0x1a5a383cbda75a2dULL,(long long)0xf3d707ca023e1491ULL,149,68,(long long)0x5082d0c0e7873e0fULL,(long long)0xd1a726ddcbfd9306ULL,(long long)0x826d2e7e1a0e7a82ULL,-26,-264,232,(long long)0x65fb3da0772787b3ULL,(long long)0xfba639a0a0f9e761ULL,(long long)0xf1a56c63da124b92ULL,(long long)0xf66a6f2ad8bb0569ULL,(long long)0xcd3ebdf31edf4337ULL,(long long)0x8ac953d9845456edULL,(long long)0x424954aa384d359bULL,-221,(long long)0x3930f2f7a9fc6c05ULL,(long long)0xfaeb8272c698adc6ULL,(long long)0x7bed1e32a4fa6b2cULL,-142,(long long)0x38eb5c42cb48d01ULL,-48,(long long)0x529bb9042aba3471ULL,-104,(long long)0x381cd57be378e35ULL,(long long)0xf9496a512a602b4dULL,(long long)0x58506c1b5fa2f86fULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_or_u8(v3, v1);
  v3 = ap_nor_i64(v3, v0);
  v0 = ap_mul_i64(v0, v1);
  v1 = ap_mul_i32(v1, v1);
  v2 = ap_sub_i8(v1, v1);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_sub_u64(v1, v2);
  v1 = ap_and_u64(v0, v0);
  v2 = ap_xnor_i8(v1, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v1 = ap_cmov_ne_i64(v14, v1, v19);
  if ((v15 & 15) == 0) { v14 = ap_add_i64(v9, v14); } else { v12 = ap_xor_i64(v17, v16); }
  v12 = ap_dot_vu8(v6, v23);
  v19 = ap_xnor_u64(v3, v16);
  v23 = ap_ld_i32((char *)G + ((v14 & 3) * 8 + 0));
  { long long ix = 0; for (int j = 0; j < 20; j++) { v9 = ap_add_i64(v10, ap_ldpi_i16((char *)G, &ix, 3)); v22 = ap_xor_i64(v16, j); } }
  v12 = ap_ld_be32(H + ((v13 & 7) * 4));
  v15 = ap_dot_acc_vi4(v2, v5, v11);
  v18 = ap_ld_u32((char *)G + ((v16 & 3) * 8 + 0));
  for (int i9 = 0; i9 < 16; i9++) {
    v19 = ap_pack_64_32(v20, v21);
    v6 = ap_vmul_vu16(v20, v12);
    v8 = ap_vcast_vu8_from_vi8(v5);
    v15 = ap_slice(v15, 59, 32);
    v4 = ap_dot_vu4(v22, v14);
    v21 = ap_mul_i4(v5, v1);
    v6 = ap_xnor_u64(v3, v9);
    q3 = ap_ld_u128((char *)G + (v21 & 3) * 16);
    v4 = ap_or_i4(v9, v6);
    v18 = ap_pack_64_32(v21, v11);
  }
  { long long ix = 0; for (int j = 0; j < 27; j++) { v3 = ap_sub_i64(v15, ap_ldpi_u16((char *)G, &ix, 1)); v23 = ap_xor_i64(v2, j); } }
  v3 = ap_addi_i64(v10, 32767);
  v5 = ap_addi_i32(v7, -305419896);
  v15 = ap_ld_i16(H + ((v21 & 7) * 4 / 2) * 2);
  for (int i23 = 0; i23 < nlim; i23++) {
    v5 = ap_vcast_vi32_from_vu32(v12);
    v20 = ap_sub_i32(v13, v0);
    v8 = ap_nand_i16(v20, v7);
    v23 = ap_addi_u16(v4, 5);
    v0 = ap_vreduce_max_vu8(v20);
    v17 = ap_div_u32(v23, ((v10) & 7) | 1);
  }
  for (int i29 = 0; i29 < nloop; i29++) {
    q1[1] = v7; v4 = ap_xor_i64(q2[1], v1);
    v14 = ap_xor_i16(v23, v16);
    v1 = ap_ld_i32((char *)G + ((v3 & 7) * 8 + 0));
    v5 = ap_addi_u16(v20, 0);
    v12 = ap_shl_i16(v9, (v12) & 7);
    if ((v4 & 7) == 1) { v3 = ap_add_i64(v14, v11); } else { v20 = ap_xor_i64(v3, v13); }
    v3 = ap_xnor_u64(v13, v17);
    v4 = ap_sub_u64(v16, v14);
    v13 = ap_xnor_i64(v15, v5);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
