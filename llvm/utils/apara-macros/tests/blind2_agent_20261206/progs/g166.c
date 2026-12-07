#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[14]; int nloop = 35, nlim = 27;
static const long long INIT[26] = {(long long)0x8f9542cd89c990eULL,(long long)0xf1222cb591617ba4ULL,(long long)0xcd09c642ad5c46c6ULL,(long long)0xbc410b4f2bbf241dULL,(long long)0x189b1c75cbad107cULL,(long long)0x62eb0956b89d4a37ULL,(long long)0x29dd5f58f1110e6bULL,(long long)0x37a773bca97b4cb0ULL,(long long)0x28ebf73282ed9b6bULL,(long long)0x465444d5d33900baULL,(long long)0x3c6c0d4d28ae9609ULL,179,-250,(long long)0x449f298b7737e25eULL,-135,11,293,-192,-218,(long long)0xcb00e4f5918aa999ULL,(long long)0x5f5d11d2e49fe81fULL,(long long)0xba0c1004efcc7facULL,221,40,(long long)0x341314a8fe1cecfdULL,227};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_nand_u4(v0, v0);
  v1 = ap_xor_u4(v1, v3);
  v3 = ap_or_i4(v0, v1);
  v2 = ap_and_i8(v1, v0);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_nand_u32(v0, v3);
  v1 = ap_nor_u4(v0, v3);
  v0 = ap_add_u32(v1, v3);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v6 = ap_ld_be32((char *)G + (((v0 & 7) * 8) + 0));
  v4 = ap_vreduce_add_vi32(v5);
  if ((v4 & 7) != 0) { v7 = ap_add_i64(v4, v2); } else { v0 = ap_xor_i64(v4, v4); }
  for (int i3 = 0; i3 < nloop; i3++) {
    v0 = ap_dot_acc_vu4(v4, v6, v9);
    v2 = ap_nand_u16(v7, v8);
    v5 = ap_addi_i32(v4, -1);
    v3 = ap_addi_u64(v9, 65535);
  }
  v2 = ap_addi_u32(v1, 100);
  v2 = v0 ^ ap_set(5, 53841);
  v0 = ap_ld_be32((char *)G + (((v6 & 7) * 8) + 0));
  for (int i10 = 0; i10 < nloop; i10++) {
    v7 = ap_vcast_vi8_from_vu8(v5);
    v1 = ap_nor_i64(v6, v2);
    if ((v3 & 15) == 1) { v7 = ap_add_i64(v5, v5); } else { v6 = ap_xor_i64(v4, v9); }
    v8 = ap_addi_i16(v0, -305419896);
  }
  for (int i14 = 0; i14 < 33; i14++) {
    v5 = ap_vsub_vi32(v7, v4);
    v7 = ap_cmov_eq_i4(v1, v8, v7);
    v9 = ap_ld_i32((char *)G + ((v1 & 15) * 8 + 4));
    v1 = ap_xor_u64(v6, v3);
    v3 = ap_shr_u64(v1, (v7) & 7);
    v7 = ap_pack_64_32(v7, v3);
    ;
  }
  v4 = ap_mul_i8(v4, v5);
  v5 = ap_addi_u4(v3, 0);
  v9 = ap_vreduce_add_vi8(v8);
  ap_st_i16((char *)G + ((v4 & 7) * 8 + 0), v1);
  v6 = ap_ld_i32((char *)G + ((v0 & 3) * 8 + 4));
  v0 = ap_shr_i32(v9, (v0) & 7);
  v7 = ap_ld_i8((char *)G + ((v5 & 7) * 8 + 2));
  { long long ix = 0; for (int j = 0; j < 10; j++) { v0 = ap_xor_i64(v8, ap_ldpi_i8((char *)G, &ix, 3)); v1 = ap_add_i32(v7, j); } }
  v6 = ap_abs_vi4(v6);
  v4 = ap_add_i64(v3, v8);
  for (int i30 = 0; i30 < nlim; i30++) {
    v6 = ap_ld_be32((char *)G + (((v4 & 7) * 8) + 0));
    v7 = ap_slice(v9, 5, 1);
    v3 = ap_shr_u16(v5, (v5) & 7);
    v0 = ap_ld_i32((char *)G + ((v9 & 15) * 8 + 0));
    v1 = ap_abs_vu4(v4);
    v1 = (ap_word)((unsigned long long)(v2) * (unsigned long long)(v2) + 65535ULL);
    v1 = ap_slice(v8, 31, 29);
    v2 = ap_vsub_rep_vu32(v7, v6);
    v2 = ap_div_i4(v4, ((v9) & 7) | 1);
    ;
  }
  v8 = ap_nor_i64(v2, v5);
  v4 = ap_slice(v5, 47, 41);
  v1 = ap_vcast_vu16_from_vi16(v8);
  for (int i42 = 0; i42 < nloop; i42++) {
    q0[0] = v1; v7 = ap_xor_i64(q1[0], v8);
    v5 = ap_nand_i16(v4, v0);
    v8 = ap_ld_be64((char *)G + (((v5 & 7) * 8) + 0));
    if ((v5 & 15) == 1) { v3 = ap_add_i64(v3, v7); } else { v0 = ap_xor_i64(v4, v6); }
    v7 = ap_cmov_eq_i8(v1, v3, v7);
  }
  v2 = ap_or_i4(v3, v9);
  v9 = ap_vadd_rep_vu8(v9, v1);
  for (int i49 = 0; i49 < 12; i49++) {
    v5 = ap_shl_i4(v3, (v4) & 7);
    v9 = ap_abs_vi16(v2);
    v6 = ap_cmov_eq_i16(v6, v6, v4);
    v3 = ap_ld_be32((char *)G + (((v7 & 7) * 8) + 0));
    v8 = ap_slice(v8, 18, 10);
    v8 = ap_xnor_u16(v7, v1);
    ;
  }
  v0 = ap_ld_be32((char *)G + (((v9 & 7) * 8) + 0));
  v7 = v5 ^ ap_set(7, 28315);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9;
  OUT[10] = q0[0] ^ q1[1]; OUT[11] = q2[0] ^ (q3[1] >> 3); return 0; }
