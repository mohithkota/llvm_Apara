#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[14]; int nloop = 18, nlim = 20;
static const long long INIT[26] = {(long long)0x8e98878dea86587fULL,(long long)0x4b6283f052d46740ULL,130,-283,(long long)0xdbfb4894934cac01ULL,(long long)0xe9736d5e7958b9afULL,(long long)0xfd8790fea08a2f7cULL,(long long)0xce541a4118aa98d1ULL,-64,(long long)0xe31e96a3e24874beULL,(long long)0x93af952fab47de4cULL,(long long)0x288e9a9ccaa2baeeULL,(long long)0xbf31c9df47863198ULL,-43,(long long)0xd614bd9606d883a8ULL,141,170,174,5,(long long)0xdad5b2f5d1d18d7ULL,-274,(long long)0x334e33d0945cb092ULL,-217,208,224,(long long)0xc15df99f80a40503ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_or_i64(v2, v1);
  v3 = ap_nor_u64(v3, v3);
  v1 = ap_nor_i64(v2, v3);
  v1 = ap_xnor_u16(v0, v3);
  v3 = ap_xor_i32(v1, v3);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < 12; i0++) {
    v6 = ap_vsub_vi32(v4, v2);
    v8 = ap_add_i16(v8, v9);
    v3 = ap_slice(v9, 38, 14);
    v4 = ap_nor_u4(v0, v7);
    ap_st_u8((char *)G + ((v7 & 3) * 8 + 2), v1);
  }
  v0 = ap_addi_i64(v4, -305419896);
  ap_st_i64((char *)G + ((v2 & 7) * 8 + 0), v5);
  v7 = ap_cmov_gt_u8(v9, v6, v0);
  ap_st_i64((char *)G + ((v0 & 3) * 8 + 0), v9);
  v4 = ap_addi_u4(v4, -305419896);
  v4 = ap_xor_i16(v4, v7);
  v2 = ap_nand_i16(v7, v9);
  v2 = ap_vmul_rep_vu8(v5, v1);
  for (int i13 = 0; i13 < 8; i13++) {
    v5 = ap_ld_i16((char *)G + ((v6 & 3) * 8 + 6));
    v9 = ap_shl_u4(v2, (v6) & 7);
    v7 = ap_vmul_rep_vi32(v5, v1);
    v8 = ap_div_i16(v1, ((v5) & 7) | 1);
    v1 = ap_sub_i4(v6, v4);
    v7 = ap_addi_i16(v1, 65535);
  }
  v6 = ap_or_u64(v5, v8);
  v8 = ap_div_i4(v1, ((v8) & 7) | 1);
  v2 = ap_vreduce_max_vu8(v9);
  q2[0] = v4; v2 = ap_xor_i64(q2[0], v5);
  v6 = ap_cmov_gt_u32(v8, v2, v8);
  { long long ix = 0; for (int j = 0; j < 20; j++) { v9 = ap_add_i64(v1, ap_ldpi_u8((char *)G, &ix, 3)); v3 = ap_xor_i64(v9, j); } }
  for (int i25 = 0; i25 < nlim; i25++) {
    v9 = ap_div_u16(v0, ((v1) & 7) | 1);
    v9 = ap_nor_i4(v8, v9);
    v1 = ap_ld_i32((char *)G + ((v2 & 3) * 8 + 0));
    v4 = ap_dot_vu8(v6, v4);
    v3 = ap_div_u64(v5, ((v2) & 7) | 1);
    v0 = ap_shl_u32(v7, (v4) & 7);
    if ((v1 & 3) == 0) { v8 = ap_add_i64(v0, v1); } else { v5 = ap_xor_i64(v9, v6); }
    v8 = ap_nor_u16(v7, v4);
  }
  ap_st_u64((char *)G + ((v8 & 7) * 8 + 0), v9);
  v8 = ap_addi_i4(v7, -305419896);
  v2 = ap_ld_be32((char *)G + (((v1 & 7) * 8) + 0));
  v1 = ap_ld_u64((char *)G + ((v4 & 15) * 8 + 0));
  v4 = ap_slice(v4, 52, 19);
  v0 = ap_cmov_gt_u32(v8, v0, v7);
  ap_st_u32((char *)G + ((v3 & 15) * 8 + 0), v1);
  v6 = ap_nor_u16(v5, v1);
  ap_st_u32((char *)G + ((v8 & 3) * 8 + 4), v1);
  for (int i42 = 0; i42 < 16; i42++) {
    v6 = ap_shr_i16(v2, (v7) & 7);
    v8 = ap_or_u64(v5, v9);
    v1 = ap_nor_u16(v2, v2);
    v8 = ap_vadd_rep_vi32(v3, v6);
    ;
  }
  for (int i46 = 0; i46 < nlim; i46++) {
    v6 = ap_sub_i32(v7, v3);
    v2 = ap_cmov_eq_u32(v3, v9, v1);
    v3 = ap_sub_u16(v0, v7);
    q2[1] = v5; v5 = ap_xor_i64(q3[1], v4);
    v2 = ap_mul_i8(v9, v3);
    v0 = ap_mul_i4(v1, v4);
    v0 = ap_dot_acc_vi8(v3, v6, v1);
    v3 = ap_shl_u32(v6, (v3) & 7);
    v6 = ap_addi_u8(v5, 5);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9;
  OUT[10] = q0[0] ^ q1[1]; OUT[11] = q2[0] ^ (q3[1] >> 3); return 0; }
