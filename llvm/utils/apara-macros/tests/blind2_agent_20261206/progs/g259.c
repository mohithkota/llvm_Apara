#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[10]; int nloop = 14, nlim = 27;
static const long long INIT[22] = {(long long)0xa799c4537e7a7b88ULL,-217,-251,(long long)0x1530888fc6bc1106ULL,282,(long long)0x2284244223cbd679ULL,(long long)0xeb74a40e78ac80d8ULL,(long long)0x7f070dee281873bfULL,(long long)0x3215efc2db6f3cabULL,191,-230,(long long)0xfeabe1bb63ff3a41ULL,216,(long long)0xf224b497ccf25b64ULL,(long long)0xed5ccef7a5befd27ULL,-238,(long long)0xa2b8dc991b10db1dULL,(long long)0x959f5f3f4f5b4890ULL,-90,-296,-261,(long long)0xbc205fef84d483adULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_sub_u16(v0, v3);
  v3 = ap_xor_u8(v0, v2);
  v3 = ap_sub_i16(v0, v1);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_or_i64(v3, v2);
  v3 = ap_or_u8(v3, v3);
  v3 = ap_sub_u8(v0, v2);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < 16; i0++) {
    v4 = ap_ld_i32((char *)G + ((v4 & 15) * 8 + 0));
    v3 = (ap_word)((unsigned long long)(v1) * (unsigned long long)(v1) + 65535ULL);
    H[(v0 & 31)] = (unsigned char)(v4);
    v3 = ap_or_i4(v1, v0);
    v0 = ap_vmul_vi16(v5, v1);
    v4 = ap_addi_u32(v2, 128);
    v4 = ap_shl_u8(v1, (v5) & 7);
    v3 = ap_dot_acc_vi16(v2, v2, v2);
    v3 = ap_and_u64(v3, v1);
    v2 = (ap_word)((unsigned long long)(v3) * (unsigned long long)(v5) + 32767ULL);
    ;
  }
  q0[1] = v1; v5 = ap_xor_i64(q2[0], v0);
  v1 = h1(v1, v1);
  v4 = ap_or_u32(v3, v0);
  for (int i13 = 0; i13 < 12; i13++) {
    ap_st_i16((char *)G + ((v4 & 7) * 8 + 4), v0);
    if ((v3 & 7) != 0) { v4 = ap_add_i64(v0, v5); } else { v2 = ap_xor_i64(v4, v1); }
    v3 = ap_addi_i64(v0, 128);
    v5 = ap_slice(v1, 57, 20);
    ap_st_u64((char *)G + ((v2 & 15) * 8 + 0), v5);
    ;
  }
  for (int i18 = 0; i18 < nlim; i18++) {
    v4 = ap_cmov_eq_i32(v2, v4, v3);
    v5 = ap_and_u8(v2, v2);
    v3 = ap_vreduce_min_vi8(v4);
    v5 = h0(v3, v1);
    v0 = ap_vcast_vi16_from_vu16(v3);
  }
  ap_st_i64((char *)G + ((v3 & 7) * 8 + 0), v2);
  v3 = ap_cmov_le_u32(v3, v1, v5);
  v3 = (ap_word)((unsigned long long)(v1) * (unsigned long long)(v1) + 32768ULL);
  for (int i26 = 0; i26 < 16; i26++) {
    v2 = ap_vsub_vi16(v2, v3);
    v4 = ap_shl_i16(v2, (v4) & 7);
    v2 = ap_nor_i64(v1, v3);
    v2 = ap_add_i4(v3, v1);
    v5 = ap_vcast_vu16_from_vi16(v3);
    v1 = ap_nor_i8(v3, v4);
    v2 = v0 ^ ap_set(6, 53620);
    ;
  }
  for (int i33 = 0; i33 < 16; i33++) {
    v0 = ap_addi_i32(v0, -100);
    v1 = ap_xnor_i16(v2, v0);
    v4 = ap_xor_u32(v5, v0);
    v1 = ap_vcast_vi32_from_vu32(v5);
    ;
  }
  v1 = ap_slice(v5, 61, 58);
  v3 = ap_nor_i64(v1, v5);
  v1 = ap_and_i16(v3, v2);
  { long long ix = 0; for (int j = 0; j < 18; j++) { v0 = ap_mul_i64(v2, ap_ldpi_i32((char *)G, &ix, 1)); v2 = ap_xor_i64(v3, j); } }
  { long long ix = 126; for (int j = 0; j < 6; j++) { v0 = ap_xor_i64(v1, ap_ldpi_u16((char *)G, &ix, -3)); v1 = ap_add_i32(v2, j); } }
  q2 = ap_ld_u128((char *)G + (v5 & 3) * 16);
  { long long ix = 126; for (int j = 0; j < 7; j++) { v1 = ap_mul_i64(v0, ap_ldpi_u16((char *)G, &ix, -3)); v0 = ap_xor_i64(v2, j); } }
  v1 = ap_vcast_vu16_from_vi16(v1);
  { long long ix = 0; for (int j = 0; j < 29; j++) { v2 = ap_xor_i64(v4, ap_ldpi_i8((char *)G, &ix, 2)); v4 = ap_xor_i64(v1, j); } }
  v1 = ap_and_u4(v4, v4);
  v3 = ap_vreduce_min_vu16(v4);
  for (int i48 = 0; i48 < 16; i48++) {
    v4 = ap_nand_u8(v1, v1);
    v4 = ap_nor_i64(v1, v2);
    v3 = ap_pack_64_32(v3, v1);
    v5 = ap_vcast_vi8_from_vu8(v2);
    v4 = ap_nor_i64(v3, v2);
    v5 = ap_cmov_gt_u16(v0, v1, v3);
    v5 = v4 ^ ap_set(4, 29474);
    ;
  }
  for (int i55 = 0; i55 < nloop; i55++) {
    v0 = ap_xnor_u4(v5, v3);
    ap_st_i16((char *)G + ((v4 & 15) * 8 + 4), v0);
    q0[0] = v3; v4 = ap_xor_i64(q3[1], v5);
    v4 = ap_ld_i64((char *)G + ((v5 & 3) * 8 + 0));
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5;
  OUT[6] = q0[0] ^ q1[1]; OUT[7] = q2[0] ^ (q3[1] >> 3); return 0; }
