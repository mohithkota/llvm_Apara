#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[14]; int nloop = 40, nlim = 13;
static const long long INIT[26] = {(long long)0xe2b287ed0159be7bULL,(long long)0x659f727ac97f1f61ULL,(long long)0xa3cb1759a6b6fd9cULL,(long long)0xb52ce25b0c601300ULL,157,(long long)0xfcce46ee15f42b4ULL,253,(long long)0x77fa96b173447984ULL,-226,(long long)0x2a5fa2474b97e518ULL,61,8,(long long)0xc0b6e5ba8f6a986fULL,(long long)0xe108d46109a0e724ULL,(long long)0x396618dcc3ef7d56ULL,-244,(long long)0x8dfae0d4eae41a8aULL,(long long)0x1af2296573a7755eULL,111,(long long)0x3e68dccf8667f39ULL,-283,(long long)0xa0fd1638fd8353a3ULL,(long long)0x7d350a7a19127f14ULL,115,233,(long long)0xb13f5d22224873f5ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_and_i4(v1, v3);
  v0 = ap_sub_i32(v0, v3);
  v2 = ap_sub_i32(v2, v1);
  v0 = ap_and_i16(v0, v1);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < nlim; i0++) {
    v2 = ap_mul_u8(v4, v4);
    v5 = ap_vcast_vi8_from_vu8(v7);
    q3 = ap_ld_u128((char *)G + (v8 & 3) * 16);
    v5 = ap_vsub_vu16(v0, v3);
    v1 = ap_nand_i32(v1, v2);
    ;
  }
  v2 = ap_addi_u64(v4, -305419896);
  for (int i6 = 0; i6 < 8; i6++) {
    ap_st_u64((char *)G + ((v8 & 3) * 8 + 0), v4);
    v2 = ap_div_i8(v7, ((v8) & 7) | 1);
    v9 = ap_ld_be64((char *)G + (((v1 & 7) * 8) + 0));
    v6 = ap_nand_i32(v0, v6);
    v9 = ap_vsub_rep_vu32(v6, v6);
    v5 = ap_slice(v7, 26, 9);
    v3 = ap_shl_u4(v9, (v3) & 7);
    v4 = ap_vcast_vu8_from_vi8(v6);
    v4 = ap_addi_u64(v8, -32768);
    if ((v1 & 1) == 0) { v4 = ap_add_i64(v6, v3); } else { v2 = ap_xor_i64(v0, v1); }
    ;
  }
  for (int i16 = 0; i16 < 12; i16++) {
    v8 = ap_xnor_i32(v0, v0);
    v9 = ap_or_i4(v8, v3);
    v9 = ap_ld_i8((char *)G + ((v5 & 3) * 8 + 7));
    v9 = ap_slice(v3, 8, 2);
    ap_st_u16((char *)G + ((v2 & 7) * 8 + 6), v9);
    v0 = ap_and_i8(v4, v8);
    v4 = ap_sub_i32(v1, v6);
    v6 = ap_slice(v5, 39, 10);
    ;
  }
  v6 = ap_nor_i16(v2, v0);
  for (int i25 = 0; i25 < nlim; i25++) {
    v9 = ap_div_u4(v0, ((v0) & 7) | 1);
    if ((v5 & 7) != 0) { v2 = ap_add_i64(v1, v2); } else { v8 = ap_xor_i64(v8, v0); }
    q3[0] = v7; v8 = ap_xor_i64(q2[1], v5);
    v1 = ap_cmov_ge_i8(v3, v1, v7);
    v9 = ap_nand_u32(v3, v7);
    v1 = ap_vreduce_add_vu16(v7);
    v8 = ap_mul_i16(v1, v8);
    v9 = ap_shl_u4(v0, (v4) & 7);
  }
  v1 = ap_abs_vi32(v7);
  v9 = ap_or_u16(v9, v5);
  v4 = ap_nor_i16(v6, v2);
  for (int i36 = 0; i36 < 16; i36++) {
    v3 = ap_vcast_vi32_from_vu32(v7);
    v4 = ap_vcast_vu8_from_vi8(v1);
    v7 = ap_shl_u16(v6, (v5) & 7);
    v5 = (ap_word)((unsigned long long)(v8) * (unsigned long long)(v5) + 0ULL);
    v2 = ap_shl_u64(v3, (v2) & 7);
    v1 = ap_cmov_gt_u4(v2, v6, v6);
    v0 = (ap_word)((unsigned long long)(v9) * (unsigned long long)(v1) + 305419896ULL);
    ;
  }
  v6 = ap_xor_u32(v7, v1);
  v3 = ap_vreduce_add_vi4(v0);
  v0 = ap_cmov_ge_i4(v1, v7, v1);
  for (int i46 = 0; i46 < nlim; i46++) {
    q3 = ap_ld_u128((char *)G + (v6 & 3) * 16);
    if ((v1 & 7) != 0) { v7 = ap_add_i64(v4, v3); } else { v9 = ap_xor_i64(v2, v4); }
    ap_st_i16((char *)G + ((v4 & 3) * 8 + 0), v2);
    v2 = ap_ld_be64((char *)G + (((v2 & 7) * 8) + 0));
    v5 = ap_addi_u8(v0, 1);
    v5 = ap_vmul_vi16(v0, v9);
  }
  for (int i52 = 0; i52 < nlim; i52++) {
    v6 = ap_addi_i8(v9, -305419896);
    v1 = ap_vreduce_add_vi16(v2);
    v9 = ap_xor_u32(v8, v2);
    q3[1] = v1; v1 = ap_xor_i64(q3[1], v0);
    v2 = ap_add_u16(v8, v6);
    v1 = ap_and_i64(v5, v1);
    v0 = ap_sub_u4(v7, v3);
    q3 = ap_ld_u128((char *)G + (v4 & 3) * 16);
    v6 = ap_vcast_vi32_from_vu32(v9);
    v7 = ap_vcast_vi8_from_vu8(v8);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9;
  OUT[10] = q0[0] ^ q1[1]; OUT[11] = q2[0] ^ (q3[1] >> 3); return 0; }
