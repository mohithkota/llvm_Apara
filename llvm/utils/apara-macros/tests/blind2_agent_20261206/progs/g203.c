#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[10]; int nloop = 40, nlim = 38;
static const long long INIT[22] = {-271,-33,-278,52,-166,(long long)0xbd72a2cc8e8bfea8ULL,58,(long long)0x61e8091396344526ULL,(long long)0xbff6876f7e29b617ULL,(long long)0x12bdf714f0faee26ULL,(long long)0x425a941a74089990ULL,-179,(long long)0xf53e9b23d6be3847ULL,(long long)0x23afa05299975f63ULL,(long long)0x5f05dd78de88ab6bULL,(long long)0xfc9128aaa24a0408ULL,-12,44,-247,-66,(long long)0xb528746df303eadULL,-170};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v2 = ap_nor_i32(v2, v2);
  v0 = ap_vcast_vi8_from_vu8(v1);
  v4 = ap_slice(v0, 4, 3);
  v2 = ap_xor_i64(v5, H[(v0 & 31)]);
  v3 = ap_cmov_ne_u8(v2, v1, v3);
  { long long ix = 124; for (int j = 0; j < 15; j++) { v1 = ap_mul_i64(v0, ap_ldpi_u32((char *)G, &ix, -2)); v1 = ap_add_i32(v1, j); } }
  { long long ix = 127; for (int j = 0; j < 28; j++) { v1 = ap_mul_i64(v0, ap_ldpi_i8((char *)G, &ix, -3)); v2 = ap_xor_i64(v4, j); } }
  { long long ix = 0; for (int j = 0; j < 8; j++) { v5 = ap_mul_i64(v0, ap_ldpi_i32((char *)G, &ix, 3)); v5 = ap_xor_i64(v3, j); } }
  v0 = ap_xnor_i4(v5, v5);
  v2 = ap_ld_u16((char *)G + ((v3 & 3) * 8 + 0));
  { long long ix = 127; for (int j = 0; j < 7; j++) { v5 = ap_xor_i64(v0, ap_ldpi_i8((char *)G, &ix, -2)); v5 = ap_add_i32(v5, j); } }
  for (int i11 = 0; i11 < nlim; i11++) {
    v0 = ap_vreduce_add_vi8(v4);
    v2 = ap_nor_u16(v5, v2);
    { ap_u256 w = ap_ld_u256((char *)G + (v5 & 1) * 32); w[3] = v3; ap_st_u256((char *)G + (v2 & 1) * 32, w); v5 = ap_pack_64_16(w); }
    v1 = ap_cmov_gt_i64(v4, v2, v0);
    v2 = ap_dot_acc_vi4(v1, v2, v3);
    v3 = ap_dot_vu4(v2, v1);
    v1 = ap_ld_be64((char *)G + (((v0 & 7) * 8) + 0));
    v2 = ap_vsub_rep_vi32(v2, v3);
  }
  v5 = ap_vmul_rep_vu8(v0, v3);
  v4 = ap_xor_i64(v3, v1);
  for (int i21 = 0; i21 < 33; i21++) {
    v3 = ap_addi_i4(v1, 32767);
    v2 = ap_or_u4(v4, v2);
    v1 = ap_mul_i16(v1, v3);
    v0 = ap_shl_u4(v4, (v1) & 7);
    v3 = ap_dot_vi16(v4, v1);
    v0 = v0 ^ ap_set(2, 6020);
    ;
  }
  v1 = ap_sub_i4(v1, v5);
  { long long ix = 0; for (int j = 0; j < 21; j++) { v5 = ap_mul_i64(v3, ap_ldpi_i16((char *)G, &ix, 2)); v2 = ap_add_i32(v1, j); } }
  ap_st_i64((char *)G + ((v1 & 3) * 8 + 0), v5);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5;
  OUT[6] = q0[0] ^ q1[1]; OUT[7] = q2[0] ^ (q3[1] >> 3); return 0; }
