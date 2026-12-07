#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[14]; int nloop = 32, nlim = 26;
static const long long INIT[26] = {(long long)0x6a7418d35ba3584ULL,-79,-78,(long long)0x662da240ddf85703ULL,(long long)0x67d872cf05d4fefaULL,(long long)0x8e0fa1115ee88938ULL,(long long)0xfe0146e1951801abULL,300,67,(long long)0x71943488c2e5148aULL,(long long)0x93e7e34fdbcf3105ULL,268,108,(long long)0x9da1d33d1785b2f1ULL,(long long)0xafd63d0205c5f2d7ULL,-175,(long long)0x59d7a3a9fbddcf4bULL,285,(long long)0xc1981525d89c962cULL,(long long)0x5f018b896d02156fULL,-266,-85,45,23,225,-226};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_nor_u4(v0, v1);
  v1 = ap_nor_i32(v1, v3);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v2 = ap_vmul_rep_vu8(v3, v5);
  for (int i1 = 0; i1 < nlim; i1++) {
    v1 = ap_dot_vu8(v5, v2);
    v0 = ap_slice(v0, 13, 5);
    v8 = (ap_word)((unsigned long long)(v6) * (unsigned long long)(v1) + 305419896ULL);
    v7 = ap_div_i16(v7, ((v9) & 7) | 1);
    v4 = ap_or_u8(v6, v4);
    v7 = ap_mul_i32(v9, v5);
    v4 = ap_addi_i64(v9, 127);
    v1 = ap_vmul_vi8(v1, v4);
  }
  if ((v1 & 3) != 1) { v1 = ap_add_i64(v5, v3); } else { v9 = ap_xor_i64(v3, v7); }
  v8 = ap_vmul_rep_vu8(v6, v1);
  v2 = ap_xor_i32(v2, v7);
  v6 = ap_vsub_vu32(v4, v0);
  v5 = h0(v9, v2);
  v3 = ap_vcast_vi32_from_vu32(v3);
  v5 = ap_mul_i8(v5, v8);
  for (int i16 = 0; i16 < 12; i16++) {
    v6 = ap_and_u16(v3, v8);
    v7 = ap_add_i8(v0, v9);
    v6 = ap_vmul_rep_vu8(v2, v9);
    v4 = ap_vmul_vi16(v3, v6);
    v4 = ap_vadd_rep_vi32(v1, v0);
    v5 = ap_xor_i8(v2, v3);
    v6 = ap_shl_u8(v0, (v7) & 7);
    ;
  }
  for (int i23 = 0; i23 < 8; i23++) {
    v7 = ap_sub_u64(v9, v3);
    v1 = ap_pack_64_32(v2, v1);
    v7 = ap_vcast_vu16_from_vi16(v9);
    v5 = ap_ld_i16((char *)G + ((v1 & 3) * 8 + 0));
    v3 = ap_ld_i64((char *)G + ((v2 & 15) * 8 + 0));
    v7 = ap_cmov_ne_i32(v0, v0, v1);
    v4 = ap_vcast_vu16_from_vi16(v0);
    q0[0] = v1; v1 = ap_xor_i64(q0[0], v1);
    v7 = ap_vsub_vi32(v5, v5);
  }
  v4 = v6 ^ ap_set(3, 32584);
  if ((v4 & 1) != 0) { v0 = ap_add_i64(v8, v7); } else { v7 = ap_xor_i64(v3, v5); }
  v5 = ap_vreduce_min_vi32(v3);
  v8 = (ap_word)((unsigned long long)(v1) * (unsigned long long)(v6) + 32767ULL);
  v3 = (ap_word)((unsigned long long)(v4) * (unsigned long long)(v9) + 0ULL);
  ap_st_u32((char *)G + ((v9 & 7) * 8 + 4), v6);
  v8 = ap_vreduce_min_vu8(v8);
  v4 = ap_shr_u16(v8, (v6) & 7);
  v5 = ap_mul_u16(v6, v4);
  for (int i41 = 0; i41 < nlim; i41++) {
    v0 = v6 ^ ap_set(2, 10294);
    v3 = ap_and_u16(v7, v2);
    v0 = ap_vmul_rep_vu32(v2, v1);
    v6 = ap_dot_acc_vu4(v6, v0, v6);
    v0 = ap_cmov_eq_i16(v2, v0, v1);
    v8 = (ap_word)((unsigned long long)(v5) * (unsigned long long)(v0) + 1ULL);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9;
  OUT[10] = q0[0] ^ q1[1]; OUT[11] = q2[0] ^ (q3[1] >> 3); return 0; }
