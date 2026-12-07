#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[28]; int nloop = 5, nlim = 2;
static const long long INIT[40] = {(long long)0xff22a27b02c7bff2ULL,(long long)0xa4b66f8c462804dbULL,-67,(long long)0x9fcdb9e1a94c56b9ULL,(long long)0x5e1ea97870a76e49ULL,(long long)0x35d30d74e7edd867ULL,(long long)0x331b2fb3d19e3224ULL,(long long)0xd1ba5c0fafdba91dULL,(long long)0xcc419a5e6794cd2eULL,-281,221,(long long)0xfcb4d02bfd4cb8b3ULL,(long long)0x1cce9c7771992790ULL,-162,(long long)0x9f177981e1cca7b0ULL,(long long)0xb263bea4f9e53cfbULL,268,(long long)0x1566fe20d0d18fb0ULL,(long long)0xab0bcefa6b391ca9ULL,(long long)0x9bfad94f7a0d7bdaULL,(long long)0xa406bf0c07ce7adeULL,-104,-33,(long long)0xddbad0b15cf5fe24ULL,17,(long long)0x55d1ce913c272728ULL,(long long)0x92bf2f7382e7ddc9ULL,212,(long long)0xd293ca946183a9ebULL,-267,(long long)0xacf7af1538dfffb7ULL,(long long)0x3453e71c63641911ULL,-195,-75,(long long)0x4616e73db22635cbULL,(long long)0x7f90925c46cbd355ULL,(long long)0xb9d3087ca30dd21dULL,(long long)0x5e4945ed75923260ULL,(long long)0x74a43821482a52a2ULL,(long long)0xdb04a838f57083efULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_and_i16(v3, v2);
  v1 = ap_and_u64(v0, v2);
  v2 = ap_and_i4(v0, v1);
  v2 = ap_xnor_u32(v1, v0);
  v2 = ap_sub_i32(v3, v3);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  ap_st_i32((char *)G + ((v14 & 7) * 8 + 0), v8);
  ap_st_u64((char *)G + ((v22 & 3) * 8 + 0), v16);
  v22 = ap_pack_64_32(v0, v4);
  v7 = ap_addi_i16(v6, 127);
  v13 = ap_or_i4(v13, v18);
  if (v12 < 4) {
    v18 = ap_shr_u8(v5, (v0) & 7);
    v4 = ap_pack_64_32(v0, v1);
    ap_st_u32((char *)G + ((v17 & 3) * 8 + 4), v3);
  } else {
    v22 = ap_shr_i64(v21, (v17) & 7);
    v22 = ap_vreduce_max_vi8(v21);
    v13 = ap_vadd_vi16(v11, v10);
  }
  if (v10 < 5) {
    v22 = ap_vcast_vi16_from_vu16(v5);
  } else {
    v5 = ap_slice(v0, 55, 23);
    v5 = ap_nand_u16(v1, v21);
    v10 = ap_cmov_gt_u16(v3, v7, v0);
  }
  v13 = ap_vmul_rep_vi16(v9, v7);
  v16 = ap_xor_i16(v14, v12);
  v1 = ap_ld_i64((char *)G + ((v14 & 7) * 8 + 0));
  v22 = ap_addi_u32(v12, 255);
  v3 = v17 ^ ap_set(4, 45905);
  v20 = ap_nand_u4(v9, v5);
  v4 = ap_addi_u32(v8, 128);
  for (int i22 = 0; i22 < nlim; i22++) {
    q2 = ap_ld_u128((char *)G + (v12 & 3) * 16);
    v20 = ap_ld_u16((char *)G + ((v4 & 7) * 8 + 0));
    v13 = ap_nor_u8(v19, v21);
    v12 = ap_addi_u8(v15, 127);
    q1 = ap_ld_u128((char *)G + (v5 & 3) * 16);
  }
  v1 = ap_or_u32(v20, v23);
  v9 = ap_shr_i16(v6, (v23) & 7);
  v0 = ap_or_i4(v5, v6);
  v6 = ap_vcast_vi16_from_vu16(v5);
  v3 = ap_dot_acc_vi4(v11, v21, v15);
  v16 = ap_vreduce_max_vi4(v15);
  v0 = ap_abs_vu16(v22);
  v11 = ap_mul_u16(v22, v3);
  v13 = ap_pack_64_32(v17, v12);
  v11 = ap_vsub_vi8(v1, v7);
  if (v2 > -5) {
    v7 = ap_add_u64(v18, v15);
  } else {
    v20 = ap_xor_u8(v17, v10);
    v10 = ap_ld_u32((char *)G + ((v20 & 15) * 8 + 0));
    q2[0] = v9; v3 = ap_xor_i64(q3[0], v21);
  }
  v13 = ap_sub_u16(v23, v10);
  v10 = (ap_word)((unsigned long long)(v19) * (unsigned long long)(v12) + 305419896ULL);
  { long long ix = 24; v19 = ap_xor_i64(v20, ap_ldpi_u8((char *)G, &ix, 3)); v17 = ap_add_i64(v19, ix); }
  v8 = ap_addi_u8(v19, 32767);
  v8 = ap_dot_acc_vu32(v10, v13, v3);
  if (v18 != -3) {
    v9 = ap_dot_vu4(v11, v11);
    v10 = ap_ld_be64((char *)G + (((v2 & 7) * 8) + 0));
  } else {
    v19 = ap_slice(v11, 26, 10);
  }
  ap_st_i32((char *)G + ((v9 & 7) * 8 + 4), v21);
  v2 = ap_xor_u32(v21, v16);
  if (v8 < 2) {
    v5 = v14 ^ ap_set(3, 37046);
  } else {
    v8 = ap_ld_i64((char *)G + ((v6 & 3) * 8 + 0));
  }
  v23 = ap_slice(v9, 23, 15);
  q3 = ap_ld_u128((char *)G + (v14 & 3) * 16);
  v18 = ap_shl_i32(v16, (v23) & 7);
  v12 = ap_slice(v9, 43, 22);
  v21 = ap_or_u8(v9, v15);
  v13 = ap_ld_u32((char *)G + ((v5 & 7) * 8 + 4));
  v16 = ap_nand_i8(v9, v7);
  v16 = ap_xnor_u8(v15, v9);
  q1 = ap_ld_u128((char *)G + (v7 & 3) * 16);
  v16 = ap_dot_acc_vu4(v11, v6, v4);
  v17 = (ap_word)((unsigned long long)(v3) * (unsigned long long)(v7) + 100ULL);
  for (int i64 = 0; i64 < nlim; i64++) {
    v0 = ap_vreduce_add_vi16(v15);
    v2 = ap_vadd_vu8(v17, v16);
    ;
  }
  { ap_u256 w = ap_ld_u256((char *)G + (v17 & 1) * 32); w[3] = v17; ap_st_u256((char *)G + (v0 & 1) * 32, w); v16 = ap_pack_64_16(w); }
  v0 = ap_ld_be64((char *)G + (((v2 & 7) * 8) + 0));
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
