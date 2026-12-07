#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[10]; int nloop = 25, nlim = 29;
static const long long INIT[22] = {95,(long long)0x93ab225cb3e655ebULL,(long long)0x9282be31f9006433ULL,(long long)0x371629bc0f0dbf3ULL,(long long)0x7dc8fa462e109ba0ULL,135,-103,(long long)0x69cd80505ee3f7acULL,(long long)0x8f5ceee6600fce2bULL,-99,(long long)0x7c446ee2f2397b42ULL,(long long)0x545c349a1f0a4c9dULL,-91,(long long)0x7c1dd1402cd6f3f2ULL,(long long)0x566d68450974ce37ULL,(long long)0x62e100c5c81baceeULL,-194,(long long)0xabbf0e3abd55b301ULL,(long long)0xe5ea0b6b3939281dULL,(long long)0xc862f739eb4ac35eULL,-75,72};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v0 = ap_cmov_lt_u4(v4, v0, v5);
  ap_st_i64((char *)G + ((v0 & 15) * 8 + 0), v4);
  v5 = ap_ld_u8((char *)G + ((v2 & 15) * 8 + 1));
  v0 = ap_xor_i64(v5, v0);
  v1 = ap_dot_acc_vu8(v4, v2, v1);
  { long long ix = 0; for (int j = 0; j < 24; j++) { v1 = ap_add_i64(v3, ap_ldpi_i16((char *)G, &ix, 2)); v5 = ap_add_i32(v3, j); } }
  v3 = ap_vadd_vi8(v5, v5);
  v4 = ap_addi_i8(v2, -1);
  q1 = ap_ld_u128((char *)G + (v5 & 3) * 16);
  v0 = ap_abs_vu16(v2);
  for (int i10 = 0; i10 < nloop; i10++) {
    v2 = ap_div_u32(v5, ((v1) & 7) | 1);
    v1 = ap_slice(v2, 42, 4);
    q1[1] = v1; v5 = ap_xor_i64(q1[1], v0);
    v2 = ap_vcast_vu8_from_vi8(v5);
    v5 = ap_ld_i64((char *)G + ((v4 & 7) * 8 + 0));
    if ((v0 & 3) != 1) { v0 = ap_add_i64(v1, v5); } else { v3 = ap_xor_i64(v5, v3); }
    v3 = ap_or_i4(v0, v0);
    v2 = ap_xnor_u8(v1, v2);
    ;
  }
  for (int i18 = 0; i18 < nlim; i18++) {
    v4 = ap_vcast_vu16_from_vi16(v5);
    v5 = ap_slice(v3, 51, 2);
    v2 = ap_ld_be64((char *)G + (((v3 & 7) * 8) + 0));
    v4 = ap_dot_acc_vi32(v4, v1, v3);
    v2 = ap_shr_u64(v5, (v4) & 7);
    v1 = ap_xnor_u16(v3, v0);
    v4 = ap_vsub_vi8(v0, v0);
    v2 = ap_xor_i32(v3, v1);
    v1 = ap_add_i64(v2, v5);
    ;
  }
  v1 = ap_nor_i64(v4, v3);
  for (int i28 = 0; i28 < 16; i28++) {
    v0 = ap_or_u32(v5, v0);
    v1 = ap_and_i32(v4, v1);
    v3 = ap_addi_i64(v3, -100);
    v2 = ap_and_u4(v1, v2);
    v3 = ap_vsub_rep_vi32(v1, v2);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5;
  OUT[6] = q0[0] ^ q1[1]; OUT[7] = q2[0] ^ (q3[1] >> 3); return 0; }
