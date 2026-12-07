#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[20]; int nloop = 15, nlim = 17;
static const long long INIT[32] = {(long long)0x3610c0f1860bcf57ULL,(long long)0x12fcdcad63bad43ULL,172,-170,-60,(long long)0x7a5296329f9955a2ULL,-120,-273,(long long)0x2978eccbd6cabdacULL,(long long)0xb454d8fd7463ea93ULL,(long long)0x62cac46313ce942dULL,(long long)0xf4b550ec61d0d7acULL,-56,(long long)0xa3db14dcf723efb2ULL,(long long)0x18c59143ebbb150fULL,-163,(long long)0xf23c8c91fdf0a5bbULL,(long long)0x40783a10eab8f20aULL,(long long)0x2e32718db1f52fd6ULL,(long long)0x3c4a07000ae14d09ULL,-1,-144,(long long)0xc0a9b8459d7e3f18ULL,-69,(long long)0xb78796a067098c3bULL,(long long)0x40c5f3e6b21a0f89ULL,(long long)0xef338ac47efa0984ULL,(long long)0x3fa9b816e3f13b10ULL,(long long)0xd12fd27a21b43722ULL,216,(long long)0x7fd7bb9bf982b67cULL,-73};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_or_i8(v3, v1);
  v0 = ap_nand_i64(v1, v3);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v2 = ap_addi_i4(v11, 127);
  v13 = ap_ld_i32((char *)G + ((v8 & 15) * 8 + 0));
  ap_st_u64((char *)G + ((v1 & 7) * 8 + 0), v6);
  v2 = ap_ld_i64((char *)G + ((v10 & 15) * 8 + 0));
  v11 = (ap_word)((unsigned long long)(v7) * (unsigned long long)(v5) + 32768ULL);
  v1 = ap_vreduce_add_vu16(v1);
  v7 = ap_xnor_u64(v13, v3);
  { long long ix = 0; for (int j = 0; j < 17; j++) { v13 = ap_add_i64(v13, ap_ldpi_u8((char *)G, &ix, 3)); v14 = ap_xor_i64(v4, j); } }
  v4 = ap_div_u16(v13, ((v6) & 7) | 1);
  for (int i9 = 0; i9 < nloop; i9++) {
    v7 = ap_vreduce_add_vu8(v10);
    q3 = ap_ld_u128((char *)G + (v10 & 3) * 16);
    v1 = ap_vreduce_mul_vu32(v8);
    v7 = ap_or_i4(v0, v6);
    v14 = ap_addi_i8(v7, 1);
    ;
  }
  v3 = ap_add_i8(v1, v5);
  v3 = (ap_word)((unsigned long long)(v1) * (unsigned long long)(v12) + 1ULL);
  v7 = ap_and_u8(v6, v2);
  v13 = ap_ld_u16((char *)G + ((v0 & 15) * 8 + 6));
  { long long ix = 0; for (int j = 0; j < 26; j++) { v8 = ap_mul_i64(v12, ap_ldpi_u32((char *)G, &ix, 1)); v11 = ap_add_i32(v9, j); } }
  v1 = ap_dot_vi8(v4, v10);
  v10 = ap_dot_acc_vi16(v14, v5, v14);
  for (int i21 = 0; i21 < 12; i21++) {
    v1 = ap_nor_i16(v3, v8);
    v4 = h0(v9, v6);
    v12 = ap_div_i32(v9, ((v6) & 7) | 1);
    v0 = ap_vcast_vi16_from_vu16(v15);
    v8 = ap_slice(v13, 18, 13);
    v11 = ap_nor_i64(v14, v15);
  }
  v8 = ap_vsub_rep_vi16(v3, v11);
  { long long ix = 120; for (int j = 0; j < 5; j++) { v11 = ap_xor_i64(v15, ap_ldpi_i64((char *)G, &ix, -3)); v11 = ap_xor_i64(v12, j); } }
  for (int i29 = 0; i29 < nloop; i29++) {
    ap_st_i64((char *)G + ((v1 & 3) * 8 + 0), v10);
    v11 = ap_dot_vi8(v7, v5);
    v14 = ap_vreduce_min_vi4(v5);
    v14 = ap_vreduce_min_vi8(v0);
    v9 = (ap_word)((unsigned long long)(v15) * (unsigned long long)(v15) + 1ULL);
  }
  v0 = ap_vcast_vi16_from_vu16(v13);
  for (int i35 = 0; i35 < nloop; i35++) {
    ap_st_i8((char *)G + ((v14 & 3) * 8 + 4), v5);
    v1 = ap_vcast_vu16_from_vi16(v0);
    v6 = ap_shr_i16(v15, (v12) & 7);
    v9 = ap_vcast_vu16_from_vi16(v10);
    v12 = ap_ld_u64((char *)G + ((v3 & 3) * 8 + 0));
    v1 = ap_slice(v15, 3, 2);
    v7 = ap_shr_i16(v3, (v2) & 7);
    v9 = ap_or_u64(v6, v14);
  }
  v5 = ap_vmul_rep_vi32(v2, v4);
  v15 = ap_slice(v1, 57, 45);
  v6 = ap_or_u64(v1, v2);
  for (int i46 = 0; i46 < nloop; i46++) {
    v6 = ap_or_u16(v10, v8);
    v14 = ap_vsub_rep_vi32(v9, v12);
    v12 = ap_ld_i16((char *)G + ((v5 & 3) * 8 + 4));
    v8 = ap_or_i8(v11, v5);
    v13 = ap_addi_u8(v12, 32767);
    v13 = ap_sub_i16(v11, v3);
    ;
  }
  v6 = ap_cmov_eq_i16(v14, v12, v0);
  v0 = ap_dot_vi8(v14, v12);
  for (int i54 = 0; i54 < nlim; i54++) {
    v7 = ap_vcast_vi32_from_vu32(v0);
    q2[1] = v12; v6 = ap_xor_i64(q1[1], v9);
    v9 = ap_vmul_rep_vi32(v8, v9);
    v13 = ap_vcast_vu16_from_vi16(v11);
    v5 = (ap_word)((unsigned long long)(v15) * (unsigned long long)(v13) + 305419896ULL);
    ap_st_u8((char *)G + ((v8 & 15) * 8 + 7), v5);
    v0 = (ap_word)((unsigned long long)(v11) * (unsigned long long)(v13) + 127ULL);
    v7 = ap_vmul_vi32(v7, v4);
    v10 = ap_slice(v12, 9, 5);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15;
  OUT[16] = q0[0] ^ q1[1]; OUT[17] = q2[0] ^ (q3[1] >> 3); return 0; }
