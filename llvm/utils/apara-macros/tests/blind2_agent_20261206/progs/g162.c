#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[10]; int nloop = 22, nlim = 32;
static const long long INIT[22] = {(long long)0xc51671a97fde684eULL,1,(long long)0x2eeea35306ab6508ULL,(long long)0x516afe28c9502fccULL,274,(long long)0x463968a93885da1ULL,-19,(long long)0x75ef67c269c73cdeULL,-257,-77,-122,(long long)0x558136f41439aaULL,159,(long long)0x8f911c2539921ba2ULL,(long long)0x66f5aa9637cdb6e7ULL,-48,112,(long long)0xa99011aed11c4cf9ULL,59,-58,(long long)0xb7e0e721ca686491ULL,-269};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_add_i64(v2, v3);
  v3 = ap_and_i32(v3, v2);
  v0 = ap_or_u4(v2, v3);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_mul_i16(v0, v0);
  v2 = ap_and_u4(v3, v1);
  v3 = ap_nand_u8(v3, v0);
  v3 = ap_mul_u32(v0, v1);
  v0 = ap_or_i8(v1, v1);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v2 = ap_mul_u64(v2, v2);
  q1 = ap_ld_u128((char *)G + (v0 & 3) * 16);
  v1 = ap_xnor_u32(v1, v1);
  v5 = ap_nor_i64(v0, v1);
  { long long ix = 40; v3 = ap_xor_i64(v2, ap_ldpi_i32((char *)G, &ix, 3)); v4 = ap_add_i64(v4, ix); }
  v3 = ap_div_u8(v4, ((v1) & 7) | 1);
  ap_st_u32((char *)G + ((v5 & 7) * 8 + 4), v5);
  v5 = ap_dot_vu8(v0, v1);
  v3 = ap_vsub_rep_vu16(v0, v4);
  for (int i9 = 0; i9 < nloop; i9++) {
    v0 = ap_pack_64_32(v2, v2);
    v5 = ap_cmov_gt_u16(v5, v3, v1);
    { ap_u256 w = ap_ld_u256((char *)G + (v4 & 1) * 32); w[2] = v2; ap_st_u256((char *)G + (v2 & 1) * 32, w); v1 = ap_pack_64_16(w); }
    v5 = ap_addi_i32(v1, 127);
    v3 = ap_addi_i8(v5, 100);
  }
  for (int i14 = 0; i14 < nlim; i14++) {
    v2 = ap_vreduce_mul_vi32(v1);
    v3 = ap_addi_i4(v3, 1);
    v1 = ap_dot_vi32(v0, v5);
    v3 = ap_div_u16(v5, ((v0) & 7) | 1);
    v4 = ap_ld_be64((char *)G + (((v0 & 7) * 8) + 0));
    v3 = ap_vreduce_add_vu4(v5);
    v4 = ap_vreduce_min_vi32(v4);
    v0 = ap_cmov_eq_u32(v0, v2, v2);
    v1 = ap_dot_vi32(v1, v1);
    ap_st_i32((char *)G + ((v1 & 7) * 8 + 4), v5);
    ;
  }
  if ((v5 & 15) != 0) { v1 = ap_add_i64(v5, v0); } else { v1 = ap_xor_i64(v1, v4); }
  if ((v4 & 3) == 0) { v1 = ap_add_i64(v2, v3); } else { v3 = ap_xor_i64(v0, v4); }
  v4 = (ap_word)((unsigned long long)(v4) * (unsigned long long)(v2) + 32768ULL);
  v4 = ap_dot_vu32(v5, v0);
  for (int i28 = 0; i28 < nloop; i28++) {
    v2 = ap_ld_be32((char *)G + (((v4 & 7) * 8) + 0));
    v1 = ap_shl_i4(v2, (v4) & 7);
    ap_st_u64((char *)G + ((v5 & 3) * 8 + 0), v0);
    ap_st_u8((char *)G + ((v4 & 3) * 8 + 6), v3);
    v3 = ap_or_i32(v4, v4);
    v1 = ap_vadd_vi16(v3, v0);
    v0 = ap_addi_i16(v3, 100);
  }
  v1 = ap_ld_i64((char *)G + ((v5 & 7) * 8 + 0));
  v5 = ap_cmov_gt_i4(v1, v0, v2);
  { long long ix = 112; v0 = ap_xor_i64(v5, ap_ldpi_u32((char *)G, &ix, -3)); v3 = ap_add_i64(v3, ix); }
  v2 = v4 ^ ap_set(6, 4083);
  v1 = ap_ld_i64((char *)G + ((v5 & 15) * 8 + 0));
  ap_st_u128((char *)G + (v4 & 3) * 16, q2);
  for (int i41 = 0; i41 < nloop; i41++) {
    v5 = (ap_word)((unsigned long long)(v3) * (unsigned long long)(v3) + 5ULL);
    v3 = ap_addi_u8(v1, 100);
    v0 = ap_addi_i32(v2, -100);
    v0 = ap_nor_i4(v2, v0);
    v1 = ap_cmov_ne_i8(v1, v5, v5);
    v4 = ap_vcast_vu8_from_vi8(v1);
    v1 = ap_nand_i16(v4, v1);
    v0 = ap_div_u8(v5, ((v3) & 7) | 1);
    v0 = h0(v0, v5);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5;
  OUT[6] = q0[0] ^ q1[1]; OUT[7] = q2[0] ^ (q3[1] >> 3); return 0; }
