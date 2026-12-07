#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[10]; int nloop = 33, nlim = 20;
static const long long INIT[22] = {283,(long long)0xccddc263c6eaeeb9ULL,(long long)0x6a792a5c4f025359ULL,(long long)0xb79dc6df53c58546ULL,1,122,(long long)0x5bedc271e96b0ffULL,53,(long long)0x5bf401bbfcb99cfcULL,(long long)0xcda03708ac38c93cULL,100,-237,-259,-247,243,(long long)0xaef446812df0bd58ULL,68,(long long)0x1ed2b3b865544c07ULL,26,(long long)0x5c7662a4e419d99fULL,-290,(long long)0x50bcca758e23db52ULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v3 = ap_mul_u8(v1, v5);
  v5 = ap_dot_vu4(v2, v0);
  q3 = ap_ld_u128((char *)G + (v2 & 3) * 16);
  v0 = ap_nor_u4(v1, v3);
  for (int i4 = 0; i4 < 16; i4++) {
    v4 = ap_vsub_vi32(v4, v3);
    v4 = ap_or_u64(v1, v4);
    q0 = ap_ld_u128((char *)G + (v0 & 3) * 16);
    v5 = ap_add_u64(v1, v4);
    v0 = ap_ld_u16((char *)G + ((v3 & 3) * 8 + 4));
    v5 = ap_addi_i8(v4, -32768);
    v4 = (ap_word)((unsigned long long)(v0) * (unsigned long long)(v3) + 127ULL);
    v2 = ap_vreduce_min_vu16(v4);
    v1 = ap_slice(v3, 14, 2);
    ;
  }
  v0 = ap_add_u64(v4, v2);
  q1 = ap_ld_u128((char *)G + (v1 & 3) * 16);
  for (int i15 = 0; i15 < nlim; i15++) {
    q3 = ap_ld_u128((char *)G + (v1 & 3) * 16);
    v2 = ap_xor_u64(v3, v4);
    v4 = ap_shr_i16(v1, (v5) & 7);
    v3 = ap_shr_u64(v0, (v4) & 7);
    q3[0] = v4; v5 = ap_xor_i64(q2[0], v3);
    v0 = ap_cmov_le_u16(v4, v3, v5);
    v2 = ap_ld_be32((char *)G + (((v4 & 7) * 8) + 0));
  }
  for (int i22 = 0; i22 < nloop; i22++) {
    v4 = ap_shr_i16(v5, (v5) & 7);
    v0 = ap_vreduce_mul_vu32(v5);
    v1 = ap_slice(v4, 0, 0);
    v0 = ap_ld_i8((char *)G + ((v2 & 15) * 8 + 0));
    v0 = ap_dot_vu8(v0, v1);
    v3 = ap_sub_u4(v2, v0);
    v3 = ap_vreduce_min_vu8(v5);
    ap_st_u128((char *)G + (v1 & 3) * 16, q2);
    v1 = (ap_word)((unsigned long long)(v4) * (unsigned long long)(v2) + 1ULL);
    v2 = ap_pack_64_32(v5, v1);
    ;
  }
  v4 = ap_xnor_i8(v5, v3);
  v2 = ap_add_u16(v0, v3);
  v3 = ap_dot_acc_vi16(v1, v5, v4);
  { long long ix = 0; for (int j = 0; j < 27; j++) { v4 = ap_add_i64(v3, ap_ldpi_u8((char *)G, &ix, 3)); v2 = ap_xor_i64(v2, j); } }
  v1 = ap_dot_vu16(v4, v5);
  for (int i37 = 0; i37 < 16; i37++) {
    v0 = ap_div_u32(v1, ((v3) & 7) | 1);
    v2 = ap_pack_64_32(v3, v3);
    v3 = ap_or_u32(v1, v5);
    v0 = ap_dot_vu32(v0, v3);
    v2 = ap_dot_vi4(v2, v4);
    v2 = ap_vsub_rep_vi8(v4, v1);
    v1 = ap_vcast_vi32_from_vu32(v1);
    ;
  }
  { long long ix = 0; for (int j = 0; j < 18; j++) { v1 = ap_add_i64(v5, ap_ldpi_i16((char *)G, &ix, 3)); v5 = ap_add_i32(v5, j); } }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5;
  OUT[6] = q0[0] ^ q1[1]; OUT[7] = q2[0] ^ (q3[1] >> 3); return 0; }
