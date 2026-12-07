#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[10]; int nloop = 27, nlim = 19;
static const long long INIT[22] = {(long long)0x391662287b4e9617ULL,(long long)0x70f95174b86036f7ULL,(long long)0x428de3fc66ff59dULL,(long long)0x122b2b6f6b188d17ULL,227,(long long)0x3ffad69fb320b8d1ULL,(long long)0x704372f6f8b23a6dULL,-99,-236,115,(long long)0x6343a1b0829d606dULL,218,3,(long long)0xa507b89f2d6a86ceULL,-121,233,(long long)0x9db89d945fa7afb5ULL,-136,-96,(long long)0xbd6b8b5e8cb40990ULL,255,(long long)0x32cdc7211682117fULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v5 = ap_add_u32(v1, v2);
  v3 = ap_vadd_rep_vu8(v0, v2);
  v5 = ap_div_i64(v3, ((v4) & 7) | 1);
  for (int i3 = 0; i3 < nlim; i3++) {
    v0 = ap_xnor_u64(v3, v1);
    v3 = ap_and_i16(v3, v1);
    v0 = ap_vcast_vu32_from_vi32(v0);
    v1 = ap_or_i8(v5, v0);
    ;
  }
  ap_st_u16((char *)G + ((v4 & 3) * 8 + 2), v3);
  for (int i8 = 0; i8 < 16; i8++) {
    v4 = ap_abs_vu8(v0);
    v4 = ap_dot_vu16(v1, v4);
    v5 = ap_dot_acc_vi4(v0, v5, v3);
    v4 = ap_ld_be32((char *)G + (((v5 & 7) * 8) + 0));
    v1 = ap_add_u32(v4, v0);
    v3 = ap_dot_vu4(v5, v1);
    v0 = ap_pack_64_32(v5, v0);
  }
  { long long ix = 0; for (int j = 0; j < 7; j++) { v1 = ap_xor_i64(v2, ap_ldpi_i64((char *)G, &ix, 2)); v3 = ap_xor_i64(v2, j); } }
  for (int i16 = 0; i16 < nlim; i16++) {
    if ((v2 & 7) != 0) { v5 = ap_add_i64(v0, v4); } else { v4 = ap_xor_i64(v4, v5); }
    v2 = ap_slice(v4, 57, 16);
    v5 = ap_xor_u4(v2, v5);
    v5 = ap_vadd_vi16(v2, v0);
    v0 = ap_vsub_vu16(v4, v1);
    v4 = ap_vcast_vu8_from_vi8(v5);
  }
  for (int i22 = 0; i22 < nlim; i22++) {
    v5 = ap_vreduce_min_vi32(v5);
    q3 = ap_ld_u128((char *)G + (v3 & 3) * 16);
    v5 = ap_dot_acc_vu32(v3, v4, v0);
    { long long ix = 40; v5 = ap_xor_i64(v3, ap_ldpi_u32((char *)G, &ix, 3)); v4 = ap_add_i64(v2, ix); }
    v4 = ap_addi_i8(v2, 5);
    { ap_u256 w = ap_ld_u256((char *)G + (v5 & 1) * 32); w[0] = v3; ap_st_u256((char *)G + (v1 & 1) * 32, w); v5 = ap_pack_64_16(w); }
  }
  v1 = ap_ld_u64((char *)G + ((v0 & 3) * 8 + 0));
  for (int i29 = 0; i29 < nloop; i29++) {
    v0 = ap_shl_i16(v1, (v4) & 7);
    ap_st_u128((char *)G + (v2 & 3) * 16, q2);
    v2 = ap_pack_64_32(v5, v5);
    v5 = ap_ld_i32((char *)G + ((v0 & 3) * 8 + 0));
    v2 = (ap_word)((unsigned long long)(v5) * (unsigned long long)(v2) + 65535ULL);
  }
  v4 = ap_shl_u32(v1, (v1) & 7);
  { long long ix = 124; for (int j = 0; j < 4; j++) { v3 = ap_xor_i64(v3, ap_ldpi_i32((char *)G, &ix, -2)); v0 = ap_xor_i64(v3, j); } }
  for (int i36 = 0; i36 < nlim; i36++) {
    q2[1] = v3; v1 = ap_xor_i64(q1[0], v5);
    ap_st_u16((char *)G + ((v2 & 7) * 8 + 6), v4);
    v1 = ap_cmov_le_i8(v0, v1, v4);
    v3 = ap_nand_u32(v5, v5);
    v2 = ap_abs_vi4(v3);
    v4 = (ap_word)((unsigned long long)(v1) * (unsigned long long)(v5) + 100ULL);
    v5 = ap_ld_i64((char *)G + ((v3 & 15) * 8 + 0));
    v4 = ap_vadd_rep_vi8(v5, v2);
    v1 = ap_slice(v4, 55, 12);
    v3 = ap_addi_u4(v2, 65535);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5;
  OUT[6] = q0[0] ^ q1[1]; OUT[7] = q2[0] ^ (q3[1] >> 3); return 0; }
