#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[14]; int nloop = 15, nlim = 23;
static volatile const long long INIT[26] = {(long long)0x4dc32b3d049afd50ULL,(long long)0x9b99830c06bc822dULL,(long long)0x9bb1cfb8f7c8196aULL,(long long)0x84514768ccda2c2dULL,(long long)0xaf71f8ff9557e9e4ULL,-295,277,(long long)0xe1462b69e0dd609eULL,86,(long long)0x107f714bca609756ULL,-237,(long long)0xa48399c6d0d17831ULL,(long long)0xc3b9e3c354e14207ULL,(long long)0x160be7f46f240784ULL,(long long)0xdb5e3d6b415116daULL,-299,184,(long long)0x10f22b1601d8e084ULL,-47,(long long)0xdaa7a04ccbbe8bceULL,(long long)0xd88354c12ded2f91ULL,-17,(long long)0xde34c204f567ae73ULL,(long long)0xc5094a022deaaeb8ULL,-84,-176};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_xnor_i32(v2, v1);
  v1 = ap_nand_i16(v3, v0);
  v0 = ap_sub_i16(v0, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < nlim; i0++) {
    v6 = ap_shr_i16(v2, (v9) & 7);
    v4 = ap_add_u64(v7, v0);
    v0 = ap_add_i64(v7, v0);
    v6 = ap_vsub_vu16(v5, v1);
    v5 = ap_shr_u32(v6, (v9) & 7);
    v1 = ap_slice(v8, 49, 38);
    v8 = ap_vmul_vi8(v9, v8);
    v0 = h0(v2, v8);
    v6 = ap_pack_64_32(v9, v1);
  }
  { long long ix = 0; for (int j = 0; j < 3; j++) { v1 = ap_sub_i64(v2, ap_ldpi_u16((char *)G, &ix, 1)); v7 = ap_xor_i64(v0, j); } }
  { long long ix = 0; for (int j = 0; j < 7; j++) { v0 = ap_xor_i64(v9, ap_ldpi_u32((char *)G, &ix, 2)); v7 = ap_xor_i64(v8, j); } }
  v0 = ap_vreduce_min_vu32(v0);
  v2 = ap_slice(v8, 32, 24);
  v9 = ap_dot_vi16(v4, v3);
  for (int i14 = 0; i14 < nloop; i14++) {
    v3 = ap_slice(v8, 9, 5);
    v2 = ap_nor_u32(v4, v4);
    v8 = ap_ld_u64((char *)G + ((v2 & 7) * 8 + 0));
    v0 = ap_pack_64_32(v6, v4);
    ;
  }
  for (int i18 = 0; i18 < nloop; i18++) {
    v1 = ap_shr_u4(v1, (v4) & 7);
    v4 = ap_ld_u8((char *)G + ((v1 & 7) * 8 + 3));
    v9 = ap_vmul_vi32(v4, v5);
    v3 = ap_slice(v0, 41, 18);
    { ap_u256 w = ap_ld_u256((char *)G + (v1 & 1) * 32); w[1] = v1; ap_st_u256((char *)G + (v6 & 1) * 32, w); v6 = ap_pack_64_16(w); }
    v5 = ap_or_u8(v7, v2);
    v0 = ap_abs_vi16(v7);
    ;
  }
  for (int i25 = 0; i25 < nlim; i25++) {
    v9 = ap_vsub_vi32(v1, v9);
    v9 = ap_vcast_vi16_from_vu16(v2);
    ap_st_u128((char *)G + (v7 & 3) * 16, q2);
    v6 = ap_vsub_vu8(v1, v1);
    ap_st_i16((char *)G + ((v4 & 7) * 8 + 4), v5);
    v8 = ap_ld_i16((char *)G + ((v8 & 15) * 8 + 6));
  }
  for (int i31 = 0; i31 < nlim; i31++) {
    v6 = ap_vreduce_min_vu8(v0);
    v0 = ap_addi_i4(v5, -1);
    v8 = ap_vreduce_min_vu16(v3);
    v2 = ap_shr_u64(v6, (v0) & 7);
    v1 = ap_dot_acc_vi16(v6, v6, v0);
    v8 = ap_sub_u8(v0, v2);
    v3 = ap_and_i16(v9, v3);
    ;
  }
  v8 = ap_vmul_vi16(v0, v3);
  { long long ix = 0; for (int j = 0; j < 15; j++) { v4 = ap_mul_i64(v0, ap_ldpi_i32((char *)G, &ix, 2)); v4 = ap_add_i32(v0, j); } }
  v8 = ap_slice(v9, 2, 2);
  v4 = ap_xnor_u64(v1, v6);
  for (int i42 = 0; i42 < nlim; i42++) {
    v0 = ap_add_i32(v9, v4);
    v5 = ap_addi_i64(v7, -305419896);
    v3 = ap_dot_acc_vi4(v5, v0, v0);
    q3[1] = v3; v3 = ap_xor_i64(q1[0], v5);
    v3 = ap_nand_i64(v6, v7);
    ap_st_i16((char *)G + ((v6 & 7) * 8 + 0), v0);
    v9 = ap_shr_i4(v1, (v3) & 7);
    v6 = ap_addi_i32(v5, -100);
    v3 = ap_xor_i32(v4, v1);
    ;
  }
  for (int i51 = 0; i51 < 33; i51++) {
    v9 = ap_addi_u32(v5, 305419896);
    v3 = ap_mul_u4(v4, v6);
    v9 = ap_abs_vi16(v2);
    v7 = ap_xnor_i4(v4, v7);
    v4 = v7 ^ ap_set(7, 27549);
    v6 = ap_vreduce_add_vu32(v0);
    v4 = ap_mul_u4(v3, v4);
    v9 = ap_shr_i16(v6, (v7) & 7);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9;
  OUT[10] = q0[0] ^ q1[1]; OUT[11] = q2[0] ^ (q3[1] >> 3); return 0; }
