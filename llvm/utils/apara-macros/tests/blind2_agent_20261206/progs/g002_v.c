#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[10]; int nloop = 1, nlim = 2;
static volatile const long long INIT[22] = {15,(long long)0x9b575bd13653f8ddULL,(long long)0x288bc781ae662675ULL,102,221,257,214,(long long)0xdefc044a09325626ULL,(long long)0xee8d7ee9770348a0ULL,(long long)0x6c71c4a66148a86fULL,238,(long long)0x3c7295782d6c797fULL,(long long)0x533c91352d3d854eULL,(long long)0x829e07b0829a48d4ULL,(long long)0xacaab39e83844b40ULL,(long long)0xe4c11ab2fec3f6b3ULL,(long long)0xbc01bfce6a27e0dfULL,(long long)0xc34c769fe89204e2ULL,(long long)0x5a91c89b97eeab64ULL,(long long)0xf63f23d0dbe53fcaULL,(long long)0xc1066932f4767f26ULL,(long long)0x761ebfd2bd143fa9ULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v3 = ap_vreduce_min_vu32(v3);
  v5 = ap_vcast_vi32_from_vu32(v3);
  v5 = ap_addi_u4(v1, 32767);
  v2 = ap_ld_be64((char *)G + (((v5 & 7) * 8) + 0));
  v4 = ap_cmov_ne_u32(v4, v3, v2);
  v2 = ap_vreduce_add_vu8(v5);
  for (int i6 = 0; i6 < 2; i6++) {
    v4 = ap_add_i64(v1, v5);
    ap_st_i16((char *)G + ((v4 & 3) * 8 + 4), v1);
  }
  v2 = ap_add_i4(v2, v1);
  v0 = ap_sub_i8(v0, v5);
  v5 = ap_vsub_vi16(v1, v4);
  v1 = ap_vsub_vi8(v0, v0);
  v2 = ap_cmov_lt_i8(v3, v0, v2);
  v5 = (ap_word)((unsigned long long)(v0) * (unsigned long long)(v2) + 305419896ULL);
  v1 = ap_slice(v0, 19, 15);
  v3 = ap_shl_i4(v1, (v4) & 7);
  v1 = ap_vmul_vu16(v2, v2);
  { ap_u256 w = ap_ld_u256((char *)G + (v5 & 1) * 32); w[0] = v5; ap_st_u256((char *)G + (v4 & 1) * 32, w); v1 = ap_pack_64_16(w); }
  v1 = ap_addi_i16(v1, 1);
  v1 = ap_addi_i4(v1, 65535);
  v1 = ap_addi_u64(v4, 305419896);
  v5 = ap_vcast_vi16_from_vu16(v3);
  v1 = (ap_word)((unsigned long long)(v0) * (unsigned long long)(v3) + 127ULL);
  v0 = ap_dot_vi8(v0, v1);
  v5 = ap_add_u32(v3, v3);
  v1 = ap_slice(v5, 27, 21);
  v4 = ap_vsub_rep_vi8(v0, v3);
  v3 = ap_cmov_ne_i8(v2, v0, v4);
  v5 = ap_xor_i64(v2, v2);
  for (int i29 = 0; i29 < nlim; i29++) {
    v3 = ap_and_i4(v0, v3);
    v4 = ap_slice(v4, 59, 13);
    ;
  }
  v1 = ap_vadd_vu32(v3, v1);
  if (v2 != 2) {
    v3 = (ap_word)((unsigned long long)(v0) * (unsigned long long)(v2) + 1ULL);
  } else {
    v1 = ap_xor_u8(v5, v0);
  }
  for (int i34 = 0; i34 < nlim; i34++) {
    v2 = ap_vcast_vu16_from_vi16(v2);
    q1[1] = v2; v3 = ap_xor_i64(q3[1], v3);
  }
  v4 = ap_addi_u16(v2, 255);
  v0 = v4 ^ ap_set(1, 9327);
  v1 = ap_nor_i64(v3, v0);
  v5 = ap_ld_be32((char *)G + (((v1 & 7) * 8) + 0));
  v5 = ap_vmul_rep_vu32(v2, v3);
  v4 = ap_div_i16(v3, ((v0) & 7) | 1);
  v2 = ap_addi_u32(v1, -1);
  v2 = ap_vcast_vu16_from_vi16(v4);
  v1 = ap_abs_vi4(v3);
  v3 = ap_vreduce_min_vu16(v5);
  v5 = ap_vmul_vu16(v5, v5);
  if (v5 < 3) {
    v2 = ap_nor_i4(v3, v4);
    v5 = ap_vcast_vu16_from_vi16(v1);
    v1 = ap_ld_i8((char *)G + ((v1 & 15) * 8 + 6));
  } else {
    v2 = ap_vsub_vu16(v5, v4);
  }
  v3 = ap_vreduce_add_vi16(v3);
  v1 = ap_cmov_ne_u16(v0, v2, v0);
  v3 = ap_dot_acc_vi8(v5, v2, v3);
  v4 = ap_dot_acc_vi4(v2, v1, v3);
  v1 = ap_slice(v3, 17, 1);
  v4 = ap_vreduce_max_vu4(v3);
  v4 = ap_vadd_rep_vu16(v3, v1);
  v3 = ap_div_i16(v5, ((v4) & 7) | 1);
  v2 = ap_div_i64(v2, ((v2) & 7) | 1);
  v1 = ap_ld_u32((char *)G + ((v4 & 15) * 8 + 0));
  v5 = ap_dot_acc_vi16(v0, v2, v0);
  v0 = ap_vreduce_mul_vi32(v0);
  if ((v2 & 3) != 1) { v0 = ap_add_i64(v2, v3); } else { v2 = ap_xor_i64(v1, v3); }
  v5 = ap_div_i16(v3, ((v5) & 7) | 1);
  v0 = ap_div_i16(v1, ((v3) & 7) | 1);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5;
  OUT[6] = q0[0] ^ q1[1]; OUT[7] = q2[0] ^ (q3[1] >> 3); return 0; }
