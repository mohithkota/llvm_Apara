#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[20]; int nloop = 9, nlim = 11;
static volatile const long long INIT[32] = {-240,(long long)0x5d39ca12c99bede1ULL,(long long)0x65bf393f2a5c93a3ULL,131,(long long)0x9de32fa0794cca0eULL,(long long)0x37ecfc673aad4ea7ULL,(long long)0x356f0ebe50e8b822ULL,(long long)0xc4d321d130f438eaULL,64,(long long)0x660e75efc13a0e9fULL,(long long)0xe66e1842744d0ce4ULL,-186,(long long)0x7aad7c1588f29280ULL,-188,155,(long long)0x887ff5bdbfd21947ULL,(long long)0xf2b584033faaafa4ULL,(long long)0x8334ae31b94548beULL,(long long)0x72969a63a593f2a0ULL,60,173,-123,(long long)0xfc7189be7c5d36bULL,-241,(long long)0x19c675ca864ece63ULL,181,183,(long long)0xa40182ff7b3c4fe4ULL,-271,(long long)0xaf0523cf66d41d1dULL,(long long)0xcbd5f31a056bbb59ULL,(long long)0x5b78092ff42ba697ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_nor_i16(v3, v2);
  v3 = ap_add_i64(v3, v0);
  v0 = ap_and_u32(v1, v3);
  v1 = ap_sub_i4(v0, v1);
  v3 = ap_sub_i32(v1, v1);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_nand_i4(v0, v0);
  v2 = ap_sub_i8(v3, v3);
  v0 = ap_and_i64(v3, v1);
  v3 = ap_nor_u32(v2, v1);
  v0 = ap_xnor_i16(v2, v2);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < nlim; i0++) {
    v14 = ap_vreduce_add_vi8(v11);
    q1[0] = v10; v2 = ap_xor_i64(q3[0], v8);
    v9 = v8 ^ ap_set(7, 16722);
    v3 = ap_add_u16(v7, v13);
    v13 = ap_vcast_vi8_from_vu8(v2);
    v14 = ap_vadd_rep_vu8(v6, v3);
  }
  v7 = ap_vcast_vu32_from_vi32(v10);
  { long long ix = 0; for (int j = 0; j < 30; j++) { v7 = ap_add_i64(v4, ap_ldpi_u16((char *)G, &ix, 2)); v3 = ap_xor_i64(v13, j); } }
  v0 = ap_nor_i32(v9, v1);
  q2 = ap_ld_u128((char *)G + (v2 & 3) * 16);
  { long long ix = 127; for (int j = 0; j < 12; j++) { v1 = ap_sub_i64(v4, ap_ldpi_i8((char *)G, &ix, -3)); v11 = ap_xor_i64(v2, j); } }
  for (int i11 = 0; i11 < nlim; i11++) {
    v11 = h0(v14, v15);
    ap_st_i32((char *)G + ((v8 & 15) * 8 + 0), v6);
    v4 = ap_dot_vu32(v0, v3);
    v11 = ap_nor_i4(v12, v2);
    v3 = v0 ^ ap_set(4, 23699);
    v0 = ap_cmov_lt_u8(v13, v4, v9);
    v4 = (ap_word)((unsigned long long)(v6) * (unsigned long long)(v9) + 255ULL);
  }
  { long long ix = 0; for (int j = 0; j < 17; j++) { v10 = ap_add_i64(v8, ap_ldpi_u8((char *)G, &ix, 1)); v13 = ap_add_i32(v4, j); } }
  v13 = ap_cmov_eq_i16(v7, v0, v4);
  v7 = ap_nor_i64(v15, v14);
  v6 = ap_nor_i64(v14, v2);
  v3 = ap_nor_u8(v14, v6);
  v0 = ap_addi_u16(v3, -32768);
  v5 = v3 ^ ap_set(0, 63718);
  { long long ix = 0; for (int j = 0; j < 5; j++) { v8 = ap_add_i64(v8, ap_ldpi_i64((char *)G, &ix, 3)); v14 = ap_xor_i64(v10, j); } }
  for (int i26 = 0; i26 < nlim; i26++) {
    v0 = ap_sub_i16(v2, v6);
    v7 = ap_abs_vu8(v13);
    ap_st_i64((char *)G + ((v7 & 7) * 8 + 0), v4);
    v4 = ap_addi_u64(v0, 65535);
    v8 = ap_vadd_vi16(v5, v3);
    v4 = ap_vsub_rep_vu32(v15, v3);
    v10 = v10 ^ ap_set(0, 4404);
  }
  v12 = ap_dot_vu4(v9, v10);
  { long long ix = 0; for (int j = 0; j < 10; j++) { v3 = ap_mul_i64(v6, ap_ldpi_i32((char *)G, &ix, 3)); v11 = ap_xor_i64(v13, j); } }
  for (int i35 = 0; i35 < nlim; i35++) {
    q2 = ap_ld_u128((char *)G + (v3 & 3) * 16);
    v8 = ap_vmul_vi8(v5, v10);
    v10 = ap_vmul_rep_vi16(v5, v11);
    ap_st_u128((char *)G + (v2 & 3) * 16, q0);
    v12 = ap_slice(v0, 32, 12);
    v15 = ap_ld_i32((char *)G + ((v4 & 3) * 8 + 0));
    v9 = (ap_word)((unsigned long long)(v8) * (unsigned long long)(v3) + 1ULL);
    if ((v12 & 7) != 1) { v11 = ap_add_i64(v2, v8); } else { v15 = ap_xor_i64(v1, v15); }
  }
  for (int i43 = 0; i43 < nlim; i43++) {
    v4 = ap_nand_u8(v1, v12);
    v4 = ap_addi_i4(v9, -32768);
    v15 = ap_sub_u4(v8, v1);
    v0 = ap_vcast_vi16_from_vu16(v15);
    v3 = ap_dot_vu8(v4, v9);
    v8 = ap_nand_i8(v1, v7);
    ;
  }
  v7 = ap_div_i32(v13, ((v13) & 7) | 1);
  { long long ix = 0; for (int j = 0; j < 9; j++) { v1 = ap_sub_i64(v12, ap_ldpi_i16((char *)G, &ix, 2)); v3 = ap_xor_i64(v15, j); } }
  for (int i51 = 0; i51 < nloop; i51++) {
    v15 = ap_add_i4(v9, v13);
    v10 = ap_ld_be64((char *)G + (((v7 & 7) * 8) + 0));
    v2 = ap_slice(v13, 32, 1);
    v9 = ap_xor_u8(v13, v6);
    v3 = ap_shr_i64(v7, (v3) & 7);
    v2 = ap_vadd_rep_vi32(v15, v5);
    v15 = ap_shr_i64(v10, (v4) & 7);
    v0 = ap_abs_vi8(v1);
    v10 = ap_dot_vu8(v5, v9);
    v2 = ap_div_i16(v14, ((v10) & 7) | 1);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15;
  OUT[16] = q0[0] ^ q1[1]; OUT[17] = q2[0] ^ (q3[1] >> 3); return 0; }
