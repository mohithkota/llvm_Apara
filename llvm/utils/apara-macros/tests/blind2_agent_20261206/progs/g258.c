#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[10]; int nloop = 36, nlim = 12;
static const long long INIT[22] = {(long long)0xdfc37bc63a9f6d58ULL,(long long)0x5aad0432618b786aULL,(long long)0xc3a57ecd49d91980ULL,(long long)0x8a665be2fba36b44ULL,-84,-178,(long long)0x35d02e1129f0d5a3ULL,(long long)0xfa8071a96eccf5c0ULL,-52,-197,-11,(long long)0xfdc532f1a074da7cULL,(long long)0xa94fed4d709e7665ULL,(long long)0x6c34f0055505ba32ULL,(long long)0x7e9c75327a251addULL,(long long)0xdcd9c1d032d2ac9fULL,(long long)0x9536409d28d7df0fULL,(long long)0xb0b939850e27a58fULL,42,170,53,(long long)0x41d422a27c74850eULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v2 = ap_ld_i16((char *)G + ((v0 & 15) * 8 + 0));
  for (int i1 = 0; i1 < nlim; i1++) {
    v1 = ap_and_u32(v5, v3);
    { ap_u256 w = ap_ld_u256((char *)G + (v4 & 1) * 32); w[2] = v2; ap_st_u256((char *)G + (v2 & 1) * 32, w); v1 = ap_pack_64_16(w); }
    v1 = ap_slice(v4, 30, 4);
    v2 = ap_xor_u32(v3, v1);
    v1 = ap_cmov_ge_i64(v5, v0, v0);
  }
  v3 = ap_and_u8(v3, v3);
  v3 = ap_nor_i32(v2, v1);
  v2 = ap_ld_be32((char *)G + (((v2 & 7) * 8) + 0));
  for (int i9 = 0; i9 < nloop; i9++) {
    v0 = ap_dot_acc_vi32(v0, v4, v1);
    v0 = ap_nor_i8(v5, v5);
    v1 = ap_vsub_rep_vi16(v1, v1);
    v2 = ap_pack_64_32(v3, v2);
    v5 = ap_xnor_i8(v0, v2);
    v3 = ap_slice(v5, 11, 1);
    ;
  }
  { ap_u256 w = ap_ld_u256((char *)G + (v0 & 1) * 32); w[1] = v3; ap_st_u256((char *)G + (v3 & 1) * 32, w); v2 = ap_pack_64_16(w); }
  { long long ix = 120; for (int j = 0; j < 5; j++) { v3 = ap_xor_i64(v2, ap_ldpi_i64((char *)G, &ix, -3)); v5 = ap_add_i32(v1, j); } }
  v4 = ap_dot_acc_vi4(v2, v0, v2);
  v2 = ap_dot_vu4(v1, v1);
  for (int i19 = 0; i19 < nloop; i19++) {
    v2 = ap_dot_acc_vi32(v5, v0, v2);
    v2 = ap_dot_vu4(v4, v0);
    v2 = ap_ld_i64((char *)G + ((v0 & 15) * 8 + 0));
    v2 = ap_addi_u32(v4, 32767);
    v1 = ap_dot_acc_vi8(v2, v2, v0);
    v5 = ap_div_i16(v2, ((v3) & 7) | 1);
    ;
  }
  for (int i25 = 0; i25 < 12; i25++) {
    v3 = ap_dot_vu32(v3, v0);
    v4 = ap_vreduce_min_vu8(v4);
    { long long ix = 16; v2 = ap_xor_i64(v2, ap_ldpi_i16((char *)G, &ix, 2)); v3 = ap_add_i64(v5, ix); }
    v5 = ap_vreduce_max_vu32(v1);
    v4 = ap_div_u16(v3, ((v0) & 7) | 1);
    v4 = ap_cmov_ne_i64(v1, v3, v5);
    ;
  }
  v3 = ap_abs_vu8(v5);
  ap_st_u64((char *)G + ((v4 & 3) * 8 + 0), v5);
  v5 = ap_ld_be64((char *)G + (((v2 & 7) * 8) + 0));
  for (int i34 = 0; i34 < nlim; i34++) {
    ap_st_u32((char *)G + ((v5 & 3) * 8 + 4), v3);
    q1[1] = v4; v5 = ap_xor_i64(q3[1], v5);
    v5 = (ap_word)((unsigned long long)(v0) * (unsigned long long)(v4) + 1ULL);
    ap_st_i16((char *)G + ((v2 & 15) * 8 + 4), v4);
    v2 = ap_vcast_vu8_from_vi8(v0);
    v2 = ap_vreduce_add_vi4(v3);
    v5 = (ap_word)((unsigned long long)(v5) * (unsigned long long)(v0) + 305419896ULL);
    v0 = ap_cmov_le_i16(v2, v1, v3);
  }
  v1 = ap_dot_vi32(v5, v3);
  v5 = ap_div_u8(v2, ((v0) & 7) | 1);
  v5 = ap_xnor_i16(v0, v2);
  for (int i45 = 0; i45 < nloop; i45++) {
    v4 = ap_vreduce_max_vu32(v5);
    v3 = ap_dot_vi16(v1, v5);
    v2 = ap_cmov_ge_u16(v4, v3, v0);
    v1 = ap_ld_u16((char *)G + ((v0 & 7) * 8 + 6));
    v3 = ap_shr_i4(v2, (v2) & 7);
    v0 = ap_dot_vu32(v2, v4);
    v0 = ap_ld_be32((char *)G + (((v1 & 7) * 8) + 0));
    v0 = ap_and_u64(v2, v3);
    v4 = ap_add_i8(v5, v0);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5;
  OUT[6] = q0[0] ^ q1[1]; OUT[7] = q2[0] ^ (q3[1] >> 3); return 0; }
