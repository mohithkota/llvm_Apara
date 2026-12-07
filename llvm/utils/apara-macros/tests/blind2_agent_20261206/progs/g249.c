#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[20]; int nloop = 26, nlim = 38;
static const long long INIT[32] = {206,254,(long long)0x6f94342cc765cb66ULL,(long long)0x14f91f89caaaad4dULL,(long long)0x802056031d70064dULL,149,-58,(long long)0x5c09b051583d2de2ULL,65,(long long)0x6edc0b13e8fc9081ULL,(long long)0x10e26b8baf27bebcULL,(long long)0xa3f108895731d21cULL,(long long)0x9db43d47f37549d3ULL,(long long)0x247b8af2116292e8ULL,-283,(long long)0x55be7f3f6b422df3ULL,(long long)0xdec2e7ab9ac45f73ULL,(long long)0x3a54efba6c3d52f7ULL,248,(long long)0xb2da45f243e1d3f6ULL,(long long)0x44e10b3f342310a8ULL,(long long)0x8b15d13b37ef1b62ULL,(long long)0x20a057bd5ed506abULL,(long long)0xb86938cc427737e9ULL,(long long)0x73c12653df328092ULL,(long long)0x7aa521c781d551ccULL,-126,(long long)0x7efa3de1dd67b913ULL,-7,(long long)0x3adc6de1a172daddULL,222,(long long)0xaf68ebd3c5150ca0ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_nand_u64(v0, v3);
  v1 = ap_mul_u16(v1, v0);
  v0 = ap_add_i64(v1, v1);
  v2 = ap_or_u16(v2, v2);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_xor_u32(v3, v2);
  v2 = ap_or_i4(v1, v2);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v8 = ap_pack_64_32(v0, v9);
  v12 = ap_vcast_vu16_from_vi16(v2);
  v9 = ap_dot_acc_vu4(v9, v13, v9);
  v11 = ap_sub_u64(v10, v8);
  v5 = ap_dot_vi4(v10, v3);
  { long long ix = 0; for (int j = 0; j < 6; j++) { v5 = ap_add_i64(v6, ap_ldpi_i32((char *)G, &ix, 3)); v2 = ap_xor_i64(v3, j); } }
  { long long ix = 127; for (int j = 0; j < 18; j++) { v5 = ap_sub_i64(v2, ap_ldpi_u8((char *)G, &ix, -2)); v9 = ap_xor_i64(v10, j); } }
  for (int i7 = 0; i7 < nloop; i7++) {
    v5 = ap_nor_i16(v5, v4);
    v12 = (ap_word)((unsigned long long)(v8) * (unsigned long long)(v2) + 5ULL);
    if ((v6 & 15) == 1) { v11 = ap_add_i64(v5, v14); } else { v0 = ap_xor_i64(v2, v7); }
    v1 = ap_sub_u64(v0, v6);
    v3 = ap_dot_acc_vi8(v1, v3, v0);
    v3 = ap_shr_u64(v5, (v4) & 7);
    q1 = ap_ld_u128((char *)G + (v15 & 3) * 16);
  }
  for (int i14 = 0; i14 < 16; i14++) {
    v11 = ap_add_u4(v6, v8);
    v6 = ap_shl_u16(v7, (v5) & 7);
    v0 = ap_ld_be32((char *)G + (((v5 & 7) * 8) + 0));
    v0 = ap_ld_i32((char *)G + ((v3 & 7) * 8 + 0));
  }
  v15 = ap_vsub_vu32(v13, v14);
  v5 = ap_cmov_ge_u16(v10, v2, v1);
  v1 = ap_ld_i32((char *)G + ((v2 & 3) * 8 + 4));
  v6 = ap_sub_u32(v12, v8);
  v11 = ap_abs_vu4(v8);
  { long long ix = 0; for (int j = 0; j < 15; j++) { v1 = ap_xor_i64(v1, ap_ldpi_u32((char *)G, &ix, 2)); v10 = ap_xor_i64(v3, j); } }
  if ((v11 & 7) == 1) { v4 = ap_add_i64(v10, v13); } else { v13 = ap_xor_i64(v9, v1); }
  { long long ix = 0; for (int j = 0; j < 15; j++) { v9 = ap_add_i64(v15, ap_ldpi_i64((char *)G, &ix, 1)); v14 = ap_xor_i64(v5, j); } }
  { long long ix = 0; for (int j = 0; j < 14; j++) { v13 = ap_add_i64(v2, ap_ldpi_u16((char *)G, &ix, 2)); v8 = ap_xor_i64(v11, j); } }
  v7 = ap_dot_acc_vu8(v7, v7, v5);
  for (int i28 = 0; i28 < nloop; i28++) {
    v11 = ap_div_u4(v11, ((v1) & 7) | 1);
    v12 = ap_pack_64_32(v12, v0);
    v1 = ap_addi_u4(v0, -305419896);
    v5 = ap_add_u8(v0, v12);
    v13 = ap_vreduce_min_vu32(v4);
    v13 = ap_slice(v2, 15, 12);
    v8 = ap_nand_i8(v11, v6);
    v1 = ap_shl_u8(v1, (v8) & 7);
    v13 = ap_ld_i8((char *)G + ((v1 & 7) * 8 + 2));
    ;
  }
  for (int i37 = 0; i37 < 33; i37++) {
    v5 = ap_ld_i64((char *)G + ((v0 & 7) * 8 + 0));
    v2 = ap_ld_be32(H + ((v8 & 7) * 4));
    v2 = ap_cmov_ne_i4(v12, v6, v14);
    v5 = ap_dot_acc_vu16(v14, v13, v11);
    v2 = ap_vreduce_mul_vu32(v10);
    v1 = ap_shl_i32(v12, (v2) & 7);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15;
  OUT[16] = q0[0] ^ q1[1]; OUT[17] = q2[0] ^ (q3[1] >> 3); return 0; }
