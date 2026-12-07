#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[10]; int nloop = 28, nlim = 14;
static const long long INIT[22] = {-76,-111,(long long)0x86ed4999ea9d29b3ULL,(long long)0x316a4c1981ce6fd2ULL,(long long)0x463fe60c3e70f105ULL,143,12,(long long)0xaf3c4c3a1e842766ULL,10,(long long)0x58793358cc0aafc6ULL,(long long)0x19c97aeface4ee10ULL,-90,(long long)0x18454e6f3075e69aULL,(long long)0x8408e0a68f2410a6ULL,-204,(long long)0x11d654b1ee4398b7ULL,(long long)0xc0ad62415b813875ULL,(long long)0xd01fd5f7a7d3dd9eULL,-126,-123,-179,(long long)0x1bddfeb113cd69b6ULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v1 = ap_slice(v4, 51, 14);
  { long long ix = 8; v5 = ap_xor_i64(v0, ap_ldpi_i32((char *)G, &ix, 1)); v0 = ap_add_i64(v4, ix); }
  v5 = ap_ld_u16((char *)G + ((v5 & 15) * 8 + 4));
  v1 = ap_cmov_lt_i4(v5, v5, v4);
  v5 = (ap_word)((unsigned long long)(v5) * (unsigned long long)(v0) + 0ULL);
  v1 = ap_vreduce_add_vu4(v0);
  v2 = ap_slice(v3, 25, 5);
  for (int i7 = 0; i7 < nloop; i7++) {
    v1 = ap_cmov_eq_i32(v5, v2, v1);
    v4 = ap_vsub_vi8(v2, v3);
    v4 = ap_slice(v1, 0, 0);
    v1 = ap_sub_i4(v4, v5);
    v1 = ap_slice(v1, 9, 7);
    ap_st_u8((char *)G + ((v4 & 7) * 8 + 3), v5);
  }
  ap_st_u16((char *)G + ((v5 & 15) * 8 + 4), v4);
  v5 = ap_cmov_ge_i8(v4, v0, v1);
  v3 = ap_addi_i8(v1, 127);
  v4 = v4 ^ ap_set(0, 46993);
  v4 = ap_vcast_vi16_from_vu16(v0);
  for (int i18 = 0; i18 < nloop; i18++) {
    v0 = ap_or_u8(v5, v0);
    v4 = ap_abs_vi16(v4);
    v5 = ap_xnor_i8(v2, v0);
    v5 = ap_mul_u64(v0, v2);
    v1 = ap_or_u16(v4, v3);
    v0 = ap_cmov_ne_u16(v3, v0, v5);
  }
  for (int i24 = 0; i24 < nloop; i24++) {
    v5 = ap_shr_u8(v2, (v3) & 7);
    v3 = ap_cmov_ge_i64(v2, v3, v1);
    v3 = ap_nor_i4(v5, v3);
    v0 = ap_dot_acc_vi32(v4, v5, v4);
    v0 = ap_addi_u8(v3, -32768);
    v5 = ap_dot_vu16(v1, v3);
    v5 = ap_dot_vi32(v5, v2);
    v3 = ap_xnor_i4(v2, v0);
    v1 = ap_div_i64(v3, ((v5) & 7) | 1);
    v5 = ap_ld_be32(H + ((v5 & 7) * 4));
    ;
  }
  v1 = ap_sub_u16(v0, v2);
  for (int i35 = 0; i35 < nlim; i35++) {
    v4 = ap_and_u32(v3, v2);
    v3 = ap_sub_i16(v0, v2);
    q1 = ap_ld_u128((char *)G + (v0 & 3) * 16);
    v0 = ap_or_u32(v1, v0);
    v0 = (ap_word)((unsigned long long)(v2) * (unsigned long long)(v1) + 100ULL);
    v0 = ap_sub_u8(v3, v3);
    v1 = ap_addi_u16(v3, 1);
    v5 = ap_vadd_rep_vi32(v1, v5);
    v3 = ap_addi_i32(v0, -1);
    ;
  }
  v3 = ap_shr_u16(v4, (v0) & 7);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5;
  OUT[6] = q0[0] ^ q1[1]; OUT[7] = q2[0] ^ (q3[1] >> 3); return 0; }
