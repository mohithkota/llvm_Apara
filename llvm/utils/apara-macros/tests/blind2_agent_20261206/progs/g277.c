#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[10]; int nloop = 22, nlim = 2;
static const long long INIT[22] = {(long long)0x96a6dd6ac2c07d98ULL,(long long)0x4da519aa7867bb68ULL,289,(long long)0x3e22494338f8b03cULL,13,-227,166,(long long)0x754e0c06371f1594ULL,-261,(long long)0xb148507d339b26f5ULL,173,(long long)0x486bfe673220c52dULL,(long long)0x8985f529a9145636ULL,88,(long long)0xa9c32616a7c432cULL,(long long)0x906b49cd670c5d75ULL,-127,(long long)0x46546c330c0cb9aULL,(long long)0x54e0511d0d64aff9ULL,-264,(long long)0xc9d6bb4440406bULL,(long long)0xda659e09c608eec2ULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v2 = (ap_word)((unsigned long long)(v2) * (unsigned long long)(v5) + 305419896ULL);
  v5 = ap_vsub_rep_vi8(v2, v3);
  for (int i2 = 0; i2 < nloop; i2++) {
    v3 = ap_vadd_rep_vu8(v2, v3);
    v4 = ap_nor_i64(v5, v4);
    v5 = v0 ^ ap_set(0, 61158);
    v0 = ap_nand_i64(v2, v4);
    v5 = ap_nand_i4(v1, v5);
    v3 = ap_xor_u8(v1, v5);
    ;
  }
  v2 = ap_addi_u32(v0, 1);
  v0 = v1 ^ ap_set(2, 57239);
  for (int i10 = 0; i10 < 8; i10++) {
    v5 = ap_addi_i8(v5, 1);
    v4 = ap_addi_u64(v5, 1);
    v1 = ap_vcast_vi32_from_vu32(v5);
    v0 = ap_cmov_eq_i64(v4, v3, v0);
    v5 = ap_ld_i16((char *)G + ((v3 & 15) * 8 + 6));
    v3 = ap_ld_be64((char *)G + (((v4 & 7) * 8) + 0));
    v4 = ap_add_u64(v0, v2);
    v0 = ap_cmov_ge_u4(v2, v4, v2);
  }
  v4 = ap_cmov_lt_u16(v2, v1, v5);
  v3 = ap_ld_u8((char *)G + ((v0 & 7) * 8 + 1));
  v3 = ap_dot_acc_vu4(v0, v3, v2);
  v1 = ap_dot_vi16(v5, v2);
  v4 = ap_or_u16(v0, v4);
  v3 = ap_vadd_vu8(v3, v4);
  v2 = ap_slice(v1, 36, 15);
  v5 = ap_vcast_vu32_from_vi32(v2);
  if ((v1 & 3) == 0) { v3 = ap_add_i64(v1, v1); } else { v5 = ap_xor_i64(v5, v0); }
  v1 = (ap_word)((unsigned long long)(v5) * (unsigned long long)(v4) + 32768ULL);
  for (int i28 = 0; i28 < nlim; i28++) {
    v1 = ap_vsub_vi16(v3, v1);
    v5 = ap_cmov_ne_i32(v1, v3, v3);
    v1 = ap_div_u8(v3, ((v5) & 7) | 1);
    v0 = ap_vcast_vi8_from_vu8(v5);
    v0 = ap_pack_64_32(v0, v3);
    v4 = ap_ld_be64((char *)G + (((v3 & 7) * 8) + 0));
  }
  v5 = ap_mul_i32(v5, v5);
  { long long ix = 0; for (int j = 0; j < 10; j++) { v5 = ap_add_i64(v2, ap_ldpi_u32((char *)G, &ix, 3)); v1 = ap_xor_i64(v3, j); } }
  { long long ix = 127; for (int j = 0; j < 22; j++) { v0 = ap_mul_i64(v3, ap_ldpi_i8((char *)G, &ix, -3)); v4 = ap_add_i32(v3, j); } }
  for (int i37 = 0; i37 < 12; i37++) {
    v2 = v1 ^ ap_set(0, 65267);
    v2 = ap_sub_i8(v4, v2);
    v5 = ap_shl_u16(v3, (v5) & 7);
    v2 = ap_and_u16(v0, v2);
    v3 = ap_vreduce_max_vu16(v0);
    v2 = ap_vreduce_add_vi16(v2);
    v1 = ap_ld_u16((char *)G + ((v2 & 7) * 8 + 2));
  }
  { long long ix = 0; for (int j = 0; j < 9; j++) { v3 = ap_add_i64(v0, ap_ldpi_u8((char *)G, &ix, 3)); v3 = ap_add_i32(v0, j); } }
  v2 = ap_mul_i64(v1, v2);
  v3 = ap_and_i4(v1, v4);
  if ((v4 & 7) == 1) { v5 = ap_add_i64(v0, v1); } else { v4 = ap_xor_i64(v2, v5); }
  if ((v4 & 3) != 1) { v0 = ap_add_i64(v4, v0); } else { v4 = ap_xor_i64(v5, v0); }
  v3 = ap_ld_i64((char *)G + ((v2 & 15) * 8 + 0));
  ap_st_u16((char *)G + ((v2 & 7) * 8 + 0), v5);
  v2 = ap_addi_i32(v5, 5);
  for (int i52 = 0; i52 < 12; i52++) {
    q1 = ap_ld_u128((char *)G + (v1 & 3) * 16);
    v5 = ap_dot_acc_vu8(v1, v4, v3);
    v0 = ap_ld_be64((char *)G + (((v2 & 7) * 8) + 0));
    v1 = ap_mul_u8(v5, v0);
    v1 = ap_ld_be32((char *)G + (((v0 & 7) * 8) + 0));
    ap_st_u128((char *)G + (v1 & 3) * 16, q0);
    v4 = ap_addi_u16(v4, 255);
    v3 = ap_slice(v0, 41, 13);
    v0 = ap_addi_i64(v4, 255);
    v0 = ap_shl_i16(v4, (v2) & 7);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5;
  OUT[6] = q0[0] ^ q1[1]; OUT[7] = q2[0] ^ (q3[1] >> 3); return 0; }
