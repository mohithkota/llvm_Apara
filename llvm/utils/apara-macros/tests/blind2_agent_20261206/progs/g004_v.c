#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[14]; int nloop = 1, nlim = 3;
static volatile const long long INIT[26] = {(long long)0x110722311710cf53ULL,(long long)0xeaff1a098ca59966ULL,(long long)0xc3e1b258fd724452ULL,(long long)0x8963dc6e8534f457ULL,(long long)0x2c33be0ac79d6793ULL,-32,(long long)0x6905269ed6f0b09ULL,-34,-102,(long long)0xa08179104a25e466ULL,81,(long long)0x566002249b191bf4ULL,218,(long long)0x793d0e453f508249ULL,(long long)0xef412ed6f1cfd992ULL,260,-293,286,19,220,(long long)0x995253fd6c79a3deULL,(long long)0x294c4ea3738d243aULL,(long long)0xd0060cc54278c261ULL,-217,(long long)0xff5a52f1a05885acULL,(long long)0xa5e333cb88dcf943ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_xor_i16(v1, v0);
  v2 = ap_nand_i64(v1, v2);
  v1 = ap_xnor_i32(v2, v0);
  v1 = ap_or_u64(v1, v0);
  v0 = ap_or_u16(v0, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  q0[1] = v4; v5 = ap_xor_i64(q1[1], v9);
  v4 = ap_and_u16(v2, v4);
  q2[0] = v5; v0 = ap_xor_i64(q3[0], v5);
  v1 = ap_vsub_rep_vi32(v7, v3);
  v0 = ap_add_i4(v2, v9);
  v7 = ap_add_u32(v9, v3);
  v6 = ap_xnor_i64(v3, v7);
  v3 = ap_vadd_vu8(v6, v7);
  ap_st_i64((char *)G + ((v7 & 3) * 8 + 0), v0);
  v3 = ap_addi_i32(v6, -305419896);
  v1 = ap_shr_u64(v9, (v6) & 7);
  v6 = ap_slice(v1, 5, 3);
  q1 = ap_ld_u128((char *)G + (v5 & 3) * 16);
  v4 = ap_abs_vu8(v5);
  q0[1] = v3; v0 = ap_xor_i64(q3[0], v4);
  v9 = ap_mul_u16(v7, v6);
  v2 = ap_add_i32(v0, v9);
  v8 = ap_nor_i32(v0, v3);
  v8 = ap_cmov_ge_u32(v7, v0, v1);
  for (int i19 = 0; i19 < nloop; i19++) {
    v2 = ap_cmov_le_i64(v0, v5, v1);
    v8 = (ap_word)((unsigned long long)(v0) * (unsigned long long)(v4) + 305419896ULL);
    v8 = ap_shl_i8(v7, (v6) & 7);
    v3 = ap_or_u8(v7, v6);
    v5 = ap_sub_u64(v8, v6);
    ;
  }
  v7 = ap_vreduce_min_vi32(v6);
  if (v8 < 0) {
    v7 = ap_mul_u4(v5, v4);
  } else {
    { ap_u256 w = ap_ld_u256((char *)G + (v0 & 1) * 32); w[1] = v0; ap_st_u256((char *)G + (v4 & 1) * 32, w); v1 = ap_pack_64_16(w); }
    v9 = ap_dot_acc_vu32(v7, v8, v1);
    v5 = ap_dot_acc_vu16(v3, v2, v0);
  }
  v7 = ap_cmov_le_u4(v9, v4, v8);
  v2 = ap_cmov_ge_u16(v4, v9, v5);
  v9 = ap_shr_i8(v2, (v9) & 7);
  v5 = ap_ld_be32((char *)G + (((v9 & 7) * 8) + 0));
  v1 = v1 ^ ap_set(6, 23550);
  v0 = ap_vmul_vi16(v9, v0);
  v1 = (ap_word)((unsigned long long)(v5) * (unsigned long long)(v1) + 1ULL);
  { long long ix = 64; v1 = ap_xor_i64(v2, ap_ldpi_u32((char *)G, &ix, -2)); v7 = ap_add_i64(v3, ix); }
  v3 = ap_ld_u8((char *)G + ((v9 & 3) * 8 + 7));
  v8 = ap_addi_u4(v8, 128);
  v4 = ap_vmul_vu8(v7, v6);
  v7 = ap_addi_u32(v8, 32767);
  v0 = ap_vsub_rep_vu8(v2, v8);
  for (int i42 = 0; i42 < nlim; i42++) {
    v9 = ap_ld_i16((char *)G + ((v7 & 3) * 8 + 6));
    if ((v2 & 3) == 1) { v2 = ap_add_i64(v0, v2); } else { v6 = ap_xor_i64(v9, v9); }
    v3 = ap_dot_vu4(v2, v1);
    v1 = ap_xor_i8(v4, v0);
    ap_st_u8((char *)G + ((v9 & 15) * 8 + 2), v2);
    v8 = ap_slice(v5, 16, 2);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9;
  OUT[10] = q0[0] ^ q1[1]; OUT[11] = q2[0] ^ (q3[1] >> 3); return 0; }
