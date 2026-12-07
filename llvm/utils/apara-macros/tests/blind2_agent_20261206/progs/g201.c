#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[10]; int nloop = 29, nlim = 26;
static const long long INIT[22] = {(long long)0x5380d4e9486574c4ULL,181,-23,(long long)0x8f25e975dd5ab9d2ULL,-158,188,(long long)0x370f24733ac8c59dULL,-107,(long long)0x3d57bf501b83e10eULL,(long long)0x2e45a871f1e4f0bcULL,193,-269,-221,117,(long long)0xc2fa6478d5f5c2f5ULL,271,0,(long long)0x956b817ac30ab425ULL,(long long)0xe4a05c0358e9a4b8ULL,(long long)0x3002af686072feafULL,(long long)0xb5dfa2f370d4c485ULL,(long long)0xf754ca95e15bd88cULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_add_i32(v3, v1);
  v2 = ap_or_u64(v2, v0);
  v3 = ap_and_i64(v0, v1);
  v1 = ap_or_u64(v0, v0);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_and_i4(v2, v3);
  v2 = ap_add_i32(v3, v3);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v3 = ap_add_i16(v0, v0);
  { long long ix = 124; for (int j = 0; j < 15; j++) { v0 = ap_sub_i64(v1, ap_ldpi_i32((char *)G, &ix, -2)); v2 = ap_add_i32(v3, j); } }
  v3 = ap_mul_u8(v1, v3);
  v4 = v5 ^ ap_set(3, 31358);
  for (int i4 = 0; i4 < 8; i4++) {
    v2 = ap_dot_acc_vu16(v2, v5, v4);
    v0 = ap_shl_u32(v4, (v0) & 7);
    v2 = ap_or_u32(v1, v5);
    v3 = ap_dot_vu8(v0, v0);
    v0 = ap_vcast_vu16_from_vi16(v5);
    ;
  }
  v4 = v0 ^ ap_set(4, 13232);
  v0 = ap_ld_i64((char *)G + ((v2 & 7) * 8 + 0));
  q0[1] = v2; v4 = ap_xor_i64(q1[1], v0);
  { long long ix = 0; for (int j = 0; j < 10; j++) { v1 = ap_add_i64(v5, ap_ldpi_i32((char *)G, &ix, 3)); v3 = ap_xor_i64(v4, j); } }
  v5 = ap_dot_acc_vu8(v2, v4, v0);
  v0 = ap_addi_i4(v3, -100);
  { long long ix = 0; for (int j = 0; j < 16; j++) { v1 = ap_xor_i64(v1, ap_ldpi_u16((char *)G, &ix, 3)); v0 = ap_xor_i64(v5, j); } }
  v1 = ap_nand_i32(v0, v0);
  v2 = ap_vreduce_max_vu8(v3);
  v5 = ap_shr_u8(v5, (v5) & 7);
  v0 = ap_div_i8(v4, ((v3) & 7) | 1);
  v4 = ap_cmov_ne_i32(v5, v3, v3);
  v2 = v0 ^ ap_set(6, 46968);
  v4 = ap_mul_u4(v4, v4);
  { long long ix = 0; for (int j = 0; j < 20; j++) { v5 = ap_xor_i64(v4, ap_ldpi_u16((char *)G, &ix, 3)); v1 = ap_add_i32(v2, j); } }
  v5 = ap_ld_i32((char *)G + ((v1 & 15) * 8 + 0));
  for (int i25 = 0; i25 < nlim; i25++) {
    v1 = ap_dot_vi32(v5, v4);
    v3 = ap_cmov_le_i16(v4, v2, v4);
    v5 = ap_vadd_vi32(v1, v2);
    v0 = ap_xor_i4(v5, v1);
    ;
  }
  v4 = ap_ld_u32((char *)G + ((v4 & 15) * 8 + 0));
  ap_st_u64((char *)G + ((v0 & 3) * 8 + 0), v0);
  for (int i31 = 0; i31 < nlim; i31++) {
    v5 = ap_nand_u8(v1, v2);
    v0 = ap_abs_vi4(v4);
    q1 = ap_ld_u128((char *)G + (v1 & 3) * 16);
    v1 = ap_div_i32(v3, ((v5) & 7) | 1);
    v5 = ap_dot_acc_vi4(v0, v5, v3);
    ap_st_u128((char *)G + (v4 & 3) * 16, q2);
    ;
  }
  v1 = ap_ld_u8((char *)G + ((v0 & 7) * 8 + 0));
  v3 = ap_vreduce_max_vi8(v2);
  { ap_u256 w = ap_ld_u256((char *)G + (v0 & 1) * 32); w[2] = v1; ap_st_u256((char *)G + (v0 & 1) * 32, w); v5 = ap_pack_64_16(w); }
  for (int i40 = 0; i40 < nloop; i40++) {
    v1 = h1(v3, v1);
    v4 = ap_vreduce_add_vi32(v3);
    if ((v5 & 15) != 1) { v5 = ap_add_i64(v5, v4); } else { v5 = ap_xor_i64(v2, v1); }
    ap_st_u8(H + ((v5 & 7) * 4 / 1) * 1, v5);
    v5 = ap_add_i32(v3, v1);
    v2 = ap_xor_i16(v5, v4);
    v2 = ap_and_u8(v0, v2);
    v3 = ap_vcast_vu16_from_vi16(v0);
    v3 = (ap_word)((unsigned long long)(v1) * (unsigned long long)(v1) + 32767ULL);
    v1 = ap_vmul_rep_vi32(v1, v1);
    ;
  }
  v2 = ap_nand_u16(v4, v2);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5;
  OUT[6] = q0[0] ^ q1[1]; OUT[7] = q2[0] ^ (q3[1] >> 3); return 0; }
