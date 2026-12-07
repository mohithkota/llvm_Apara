#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[14]; int nloop = 23, nlim = 30;
static const long long INIT[26] = {(long long)0xd542255b15500923ULL,(long long)0xb1803ec53be1465dULL,-286,(long long)0x3cfba4a6ad39973eULL,-68,-181,(long long)0x1656ec1e37e942c5ULL,-1,(long long)0x2654496ca198a9e5ULL,42,(long long)0x809194d919a82e92ULL,(long long)0x6953f83345775076ULL,110,-244,-182,(long long)0xe85dfff85a95bce1ULL,(long long)0xd764ab9d843ed1daULL,(long long)0xf0e7f5a521f10cbfULL,(long long)0x773168a7d3b64723ULL,(long long)0xb7ecfd1858ca9527ULL,-198,279,(long long)0x4c872b996444370aULL,255,(long long)0x7650de0680c9518bULL,-294};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_nand_u4(v3, v1);
  v1 = ap_or_u64(v1, v1);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_mul_i32(v0, v0);
  v2 = ap_nand_i32(v2, v2);
  v0 = ap_xnor_u64(v1, v0);
  v0 = ap_mul_u64(v3, v2);
  v1 = ap_or_i4(v2, v2);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v6 = v6 ^ ap_set(3, 38146);
  for (int i1 = 0; i1 < 33; i1++) {
    v3 = ap_vadd_rep_vu8(v1, v1);
    v6 = ap_addi_i8(v8, 32767);
    q1[1] = v6; v8 = ap_xor_i64(q3[0], v0);
    v4 = ap_ld_i64((char *)G + ((v9 & 3) * 8 + 0));
    v7 = ap_ld_i16((char *)G + ((v8 & 3) * 8 + 4));
    v0 = ap_xor_u16(v9, v5);
  }
  if ((v0 & 15) != 0) { v5 = ap_add_i64(v3, v9); } else { v7 = ap_xor_i64(v1, v7); }
  v5 = ap_cmov_lt_i4(v9, v8, v8);
  v5 = ap_vsub_rep_vu32(v7, v0);
  v5 = ap_cmov_le_i16(v7, v4, v0);
  for (int i11 = 0; i11 < 8; i11++) {
    ap_st_u128((char *)G + (v1 & 3) * 16, q1);
    v1 = ap_ld_i16((char *)G + ((v2 & 3) * 8 + 4));
    v2 = ap_cmov_lt_u4(v4, v6, v6);
    v3 = ap_ld_i8((char *)G + ((v7 & 7) * 8 + 0));
    v9 = ap_xor_u32(v6, v9);
    v3 = ap_div_i16(v9, ((v0) & 7) | 1);
    v2 = ap_mul_i4(v0, v7);
    q3 = ap_ld_u128((char *)G + (v6 & 3) * 16);
    v1 = ap_dot_acc_vi4(v5, v5, v4);
    v9 = ap_nor_u32(v4, v1);
  }
  { long long ix = 126; for (int j = 0; j < 14; j++) { v5 = ap_sub_i64(v6, ap_ldpi_i16((char *)G, &ix, -3)); v1 = ap_add_i32(v4, j); } }
  q0 = ap_ld_u128((char *)G + (v9 & 3) * 16);
  v4 = ap_pack_64_32(v6, v3);
  v0 = ap_ld_be32((char *)G + (((v3 & 7) * 8) + 0));
  v1 = ap_ld_i64((char *)G + ((v8 & 7) * 8 + 0));
  ap_st_u64((char *)G + ((v2 & 15) * 8 + 0), v3);
  v8 = (ap_word)((unsigned long long)(v7) * (unsigned long long)(v8) + 1ULL);
  v0 = ap_shl_u64(v4, (v1) & 7);
  for (int i29 = 0; i29 < nlim; i29++) {
    ap_st_u8((char *)G + ((v7 & 7) * 8 + 3), v6);
    q2 = ap_ld_u128((char *)G + (v7 & 3) * 16);
    v6 = ap_vcast_vi8_from_vu8(v3);
    v6 = ap_vsub_vu16(v7, v3);
    v8 = ap_vreduce_add_vi4(v5);
    v5 = ap_ld_be32(H + ((v6 & 7) * 4));
    v2 = ap_div_i8(v1, ((v6) & 7) | 1);
  }
  { long long ix = 0; for (int j = 0; j < 27; j++) { v2 = ap_sub_i64(v3, ap_ldpi_u8((char *)G, &ix, 1)); v8 = ap_add_i32(v7, j); } }
  for (int i37 = 0; i37 < nlim; i37++) {
    v1 = ap_ld_i16((char *)G + ((v0 & 7) * 8 + 0));
    v9 = ap_vcast_vu32_from_vi32(v7);
    v2 = ap_vadd_rep_vu8(v9, v9);
    v9 = ap_ld_u32((char *)G + ((v9 & 7) * 8 + 0));
    v9 = ap_dot_vu16(v4, v0);
    ap_st_i8((char *)G + ((v1 & 15) * 8 + 5), v1);
    v9 = ap_div_u16(v8, ((v0) & 7) | 1);
  }
  v1 = ap_div_u4(v5, ((v9) & 7) | 1);
  for (int i45 = 0; i45 < nlim; i45++) {
    v2 = ap_add_i4(v2, v2);
    v6 = ap_nor_u8(v8, v7);
    v5 = ap_dot_acc_vi4(v2, v4, v9);
    v3 = ap_abs_vi8(v6);
    v6 = ap_vadd_rep_vi32(v2, v7);
    v7 = ap_or_i16(v4, v8);
    v3 = ap_or_i8(v9, v8);
    v0 = ap_ld_u64((char *)G + ((v7 & 15) * 8 + 0));
    v9 = v2 ^ ap_set(1, 57031);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9;
  OUT[10] = q0[0] ^ q1[1]; OUT[11] = q2[0] ^ (q3[1] >> 3); return 0; }
