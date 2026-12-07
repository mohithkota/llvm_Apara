#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[14]; int nloop = 10, nlim = 27;
static const long long INIT[26] = {198,192,214,-299,(long long)0xd3395bc0b59b5822ULL,(long long)0xc5cbae74504db893ULL,-122,(long long)0xe7fd54427a060fc0ULL,(long long)0x73ffb17392e2b408ULL,(long long)0x48a91d609fc13e0ULL,22,199,(long long)0xfc81ffa94d1965c2ULL,(long long)0x65c1b8a0745ab5ffULL,121,(long long)0xd242ca17a10b90f7ULL,30,(long long)0xd0bb072647d1fd08ULL,-151,-94,-228,(long long)0xaaecd8ef2fc537cfULL,(long long)0xcadfdcee27d55d39ULL,-194,(long long)0xec111c887e879e91ULL,-159};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_xnor_u32(v0, v2);
  v2 = ap_xnor_i16(v2, v2);
  v1 = ap_and_u16(v3, v3);
  v1 = ap_sub_i16(v0, v3);
  v2 = ap_and_u32(v0, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v4 = ap_pack_64_32(v3, v5);
  v3 = ap_slice(v8, 50, 12);
  v6 = ap_vadd_vu8(v2, v7);
  for (int i3 = 0; i3 < 33; i3++) {
    v2 = ap_vsub_rep_vu8(v4, v2);
    v9 = ap_xnor_u64(v5, v1);
    q0 = ap_ld_u128((char *)G + (v2 & 3) * 16);
    v2 = ap_sub_u16(v1, v6);
  }
  for (int i7 = 0; i7 < nlim; i7++) {
    v6 = ap_vreduce_add_vu32(v5);
    v5 = ap_and_u64(v0, v9);
    v6 = ap_slice(v3, 0, 0);
    v0 = ap_abs_vi16(v8);
    ap_st_u64((char *)G + ((v6 & 7) * 8 + 0), v5);
    v5 = ap_vcast_vu32_from_vi32(v3);
  }
  v6 = ap_sub_i32(v1, v4);
  v0 = ap_nand_u32(v9, v5);
  v3 = ap_and_u32(v2, v8);
  v7 = ap_nand_u32(v8, v2);
  for (int i17 = 0; i17 < 16; i17++) {
    v1 = ap_nand_i4(v0, v4);
    v3 = h0(v4, v8);
    q0[0] = v8; v4 = ap_xor_i64(q1[0], v5);
    v8 = ap_xnor_i16(v0, v9);
    v4 = ap_vadd_rep_vi8(v5, v4);
    v1 = ap_div_u8(v5, ((v0) & 7) | 1);
    v1 = ap_ld_i16((char *)G + ((v3 & 7) * 8 + 0));
    v5 = ap_ld_u16((char *)G + ((v7 & 3) * 8 + 0));
    q0[1] = v0; v9 = ap_xor_i64(q1[1], v6);
    ;
  }
  v3 = ap_div_i16(v5, ((v3) & 7) | 1);
  for (int i27 = 0; i27 < nloop; i27++) {
    v0 = v3 ^ ap_set(6, 28586);
    v5 = ap_or_i4(v9, v5);
    v5 = ap_vmul_rep_vi32(v9, v8);
    v5 = ap_sub_u16(v5, v8);
    v2 = (ap_word)((unsigned long long)(v1) * (unsigned long long)(v8) + 305419896ULL);
    v9 = ap_div_i32(v2, ((v9) & 7) | 1);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9;
  OUT[10] = q0[0] ^ q1[1]; OUT[11] = q2[0] ^ (q3[1] >> 3); return 0; }
