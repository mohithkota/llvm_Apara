#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[10]; int nloop = 18, nlim = 26;
static const long long INIT[22] = {(long long)0xfab467530fcb8341ULL,(long long)0xdbc9a9c60362fcc3ULL,-36,(long long)0x24fde630c3200183ULL,-276,(long long)0x1d94fcfe16141077ULL,(long long)0xd5f5af3344918459ULL,(long long)0x9bae0dfd0698030cULL,145,163,196,-207,(long long)0x9004e644a8e6bc5fULL,(long long)0x36ef8b7b2d3b8dbcULL,-143,(long long)0x7142fe112c4025eULL,(long long)0x20b4492797d051d4ULL,(long long)0xa605019fc95340f6ULL,189,151,(long long)0x93d88eb5031f13a4ULL,(long long)0x40ae5bc96454250dULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v2 = ap_ld_u64((char *)G + ((v2 & 3) * 8 + 0));
  v3 = ap_vadd_rep_vu8(v0, v0);
  for (int i2 = 0; i2 < nlim; i2++) {
    v3 = ap_pack_64_32(v1, v5);
    v2 = ap_shl_i32(v4, (v2) & 7);
    v3 = ap_xor_i4(v2, v4);
    v1 = ap_vmul_vi32(v3, v3);
    v5 = ap_sub_u64(v1, v1);
    v1 = ap_vreduce_min_vi32(v4);
    v1 = ap_nand_i4(v1, v4);
    v2 = ap_dot_acc_vu4(v0, v3, v0);
  }
  v3 = ap_pack_64_32(v4, v3);
  { long long ix = 0; for (int j = 0; j < 5; j++) { v1 = ap_sub_i64(v4, ap_ldpi_i64((char *)G, &ix, 3)); v2 = ap_xor_i64(v0, j); } }
  v3 = ap_vreduce_add_vu8(v3);
  { long long ix = 0; for (int j = 0; j < 19; j++) { v5 = ap_add_i64(v0, ap_ldpi_u16((char *)G, &ix, 3)); v0 = ap_xor_i64(v0, j); } }
  for (int i14 = 0; i14 < nloop; i14++) {
    v4 = ap_shr_i4(v4, (v2) & 7);
    v1 = ap_addi_u64(v5, -100);
    if ((v2 & 1) != 1) { v1 = ap_add_i64(v0, v0); } else { v1 = ap_xor_i64(v1, v1); }
    v0 = ap_nor_i16(v0, v2);
    v2 = ap_dot_acc_vu32(v5, v3, v4);
    v0 = ap_ld_be64((char *)G + (((v5 & 7) * 8) + 0));
    v3 = ap_slice(v2, 57, 12);
    if ((v2 & 7) != 1) { v2 = ap_add_i64(v0, v3); } else { v1 = ap_xor_i64(v3, v1); }
    q0 = ap_ld_u128((char *)G + (v0 & 3) * 16);
    ;
  }
  v4 = ap_pack_64_32(v0, v1);
  for (int i24 = 0; i24 < nlim; i24++) {
    { ap_u256 w = ap_ld_u256((char *)G + (v4 & 1) * 32); w[1] = v0; ap_st_u256((char *)G + (v2 & 1) * 32, w); v4 = ap_pack_64_16(w); }
    v4 = ap_cmov_ge_i64(v1, v4, v5);
    v1 = ap_vadd_vi16(v1, v2);
    v4 = ap_add_i8(v3, v2);
    v2 = ap_nor_u64(v3, v4);
    v3 = ap_sub_u4(v5, v0);
    v3 = (ap_word)((unsigned long long)(v3) * (unsigned long long)(v5) + 305419896ULL);
    v1 = ap_mul_u32(v2, v3);
  }
  v5 = ap_add_i64(v5, v4);
  v0 = ap_ld_u8((char *)G + ((v3 & 3) * 8 + 6));
  v1 = ap_vadd_vu16(v1, v2);
  v1 = ap_vcast_vu32_from_vi32(v1);
  v0 = v3 ^ ap_set(0, 21678);
  for (int i37 = 0; i37 < 8; i37++) {
    v4 = ap_dot_acc_vi16(v1, v5, v4);
    v1 = ap_ld_i16((char *)G + ((v3 & 15) * 8 + 0));
    v2 = ap_cmov_ge_i16(v0, v5, v5);
    ap_st_u128((char *)G + (v2 & 3) * 16, q2);
    ;
  }
  v4 = ap_vcast_vu16_from_vi16(v3);
  v4 = ap_cmov_le_u4(v0, v5, v3);
  v1 = ap_vreduce_min_vu8(v4);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5;
  OUT[6] = q0[0] ^ q1[1]; OUT[7] = q2[0] ^ (q3[1] >> 3); return 0; }
