#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[14]; int nloop = 4, nlim = 1;
static volatile const long long INIT[26] = {(long long)0x15ceb3a10b3510b0ULL,(long long)0xffc6e35ccfaf0010ULL,(long long)0xa4517d6c6694f229ULL,(long long)0x74007cb47cc661e9ULL,(long long)0x31360a4092b850adULL,112,(long long)0xc24f6aa83bf36a14ULL,(long long)0x852a5fba444adf42ULL,(long long)0xe941aa79e6edaf80ULL,(long long)0xa9b7e3ea1d1d784fULL,(long long)0xd0718c1afdd9a78dULL,(long long)0xd45c39a39ec353c1ULL,(long long)0xedca4eca92d04a3ULL,(long long)0x1607b1c4b0f91306ULL,(long long)0x844dbc0ca65423a9ULL,295,-235,(long long)0x7d1944ff09974b85ULL,-149,292,(long long)0xe18692e295990881ULL,(long long)0x5b507a368eac871fULL,136,(long long)0x99ef936ac3a8db56ULL,(long long)0x50545214b0afb81eULL,206};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_or_i16(v2, v2);
  v1 = ap_xor_i32(v0, v2);
  v2 = ap_or_i4(v3, v2);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v2 = ap_nor_i8(v0, v3);
  v6 = ap_sub_i4(v5, v2);
  v2 = ap_ld_be64((char *)G + (((v9 & 7) * 8) + 0));
  v4 = ap_vadd_vu16(v1, v0);
  if (v1 == -3) {
    v2 = ap_vreduce_add_vi16(v5);
    v4 = ap_vadd_vu16(v5, v5);
    q0[1] = v3; v0 = ap_xor_i64(q0[0], v2);
  } else {
    { ap_u256 w = ap_ld_u256((char *)G + (v7 & 1) * 32); w[0] = v1; ap_st_u256((char *)G + (v3 & 1) * 32, w); v9 = ap_pack_64_16(w); }
    v2 = ap_addi_u16(v6, 1);
  }
  if (v7 < 2) {
    v7 = ap_vcast_vu32_from_vi32(v9);
    v3 = ap_vadd_rep_vi32(v0, v3);
    v3 = ap_sub_i8(v0, v9);
  } else {
    v5 = ap_ld_be64((char *)G + (((v8 & 7) * 8) + 0));
    v3 = ap_xnor_u64(v8, v3);
    v3 = ap_shr_u32(v0, (v4) & 7);
  }
  v5 = ap_ld_be64((char *)G + (((v3 & 7) * 8) + 0));
  v5 = ap_nor_u4(v8, v4);
  q2[0] = v3; v7 = ap_xor_i64(q2[1], v9);
  v9 = ap_shr_u8(v6, (v8) & 7);
  v9 = ap_vcast_vu32_from_vi32(v9);
  v8 = ap_vsub_rep_vu8(v1, v4);
  v9 = ap_abs_vu4(v4);
  v4 = ap_div_u32(v4, ((v6) & 7) | 1);
  v8 = ap_addi_i32(v7, 5);
  v1 = ap_ld_i64((char *)G + ((v5 & 7) * 8 + 0));
  v9 = ap_vsub_vu32(v6, v0);
  v1 = ap_and_i64(v1, v7);
  v4 = v9 ^ ap_set(1, 16559);
  ap_st_i16((char *)G + ((v5 & 3) * 8 + 0), v2);
  v0 = ap_vsub_vi8(v9, v5);
  v5 = (ap_word)((unsigned long long)(v1) * (unsigned long long)(v8) + 1ULL);
  v2 = ap_cmov_gt_u8(v4, v6, v2);
  if ((v1 & 3) == 1) { v2 = ap_add_i64(v5, v3); } else { v1 = ap_xor_i64(v0, v0); }
  v8 = ap_vcast_vu8_from_vi8(v5);
  v7 = ap_addi_u32(v1, 32767);
  v3 = ap_mul_i16(v5, v3);
  v7 = ap_nand_i4(v9, v9);
  v5 = ap_ld_u32((char *)G + ((v9 & 15) * 8 + 4));
  if ((v2 & 7) != 1) { v2 = ap_add_i64(v4, v7); } else { v8 = ap_xor_i64(v8, v8); }
  v2 = ap_xnor_u8(v7, v7);
  v8 = ap_vmul_vi8(v4, v5);
  v1 = ap_mul_i4(v2, v7);
  v9 = ap_nor_u64(v1, v5);
  v1 = ap_xor_u4(v5, v1);
  v5 = ap_and_u16(v9, v5);
  v6 = (ap_word)((unsigned long long)(v5) * (unsigned long long)(v0) + 65535ULL);
  v5 = ap_vcast_vu32_from_vi32(v0);
  for (int i47 = 0; i47 < 2; i47++) {
    v4 = ap_vreduce_max_vu32(v0);
    if ((v4 & 7) != 1) { v4 = ap_add_i64(v6, v7); } else { v7 = ap_xor_i64(v1, v7); }
    ap_st_u64((char *)G + ((v5 & 3) * 8 + 0), v5);
    v7 = ap_vcast_vu32_from_vi32(v5);
    ;
  }
  v8 = ap_dot_acc_vi16(v0, v1, v8);
  v3 = (ap_word)((unsigned long long)(v2) * (unsigned long long)(v6) + 100ULL);
  v3 = ap_ld_i16((char *)G + ((v0 & 7) * 8 + 0));
  v2 = ap_add_i4(v9, v4);
  v5 = ap_and_u4(v1, v6);
  v6 = ap_ld_i16((char *)G + ((v7 & 15) * 8 + 0));
  v2 = ap_vadd_vi16(v5, v9);
  v0 = ap_nor_i32(v4, v1);
  v0 = ap_shl_i32(v6, (v4) & 7);
  v3 = ap_dot_vi4(v3, v3);
  if (v7 < 0) {
    v5 = ap_slice(v8, 10, 6);
  } else {
    v7 = ap_pack_64_32(v9, v5);
    v1 = ap_cmov_ge_i16(v3, v8, v5);
    v3 = ap_cmov_le_i16(v3, v6, v9);
  }
  v4 = ap_shl_u64(v1, (v7) & 7);
  v9 = ap_cmov_ne_i32(v6, v0, v5);
  v1 = (ap_word)((unsigned long long)(v1) * (unsigned long long)(v6) + 32768ULL);
  v7 = v6 ^ ap_set(0, 63890);
  v0 = ap_vcast_vu8_from_vi8(v0);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9;
  OUT[10] = q0[0] ^ q1[1]; OUT[11] = q2[0] ^ (q3[1] >> 3); return 0; }
