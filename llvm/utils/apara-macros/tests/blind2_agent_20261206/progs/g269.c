#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[10]; int nloop = 13, nlim = 39;
static const long long INIT[22] = {(long long)0x30300242d6a8285aULL,(long long)0x803615ebac79b900ULL,-120,-198,101,(long long)0xfe55b98b9e4db46ULL,(long long)0xeffdccc457749d02ULL,-38,(long long)0xd5c0472dd0d7b709ULL,(long long)0x307a23145f94081dULL,-219,201,(long long)0xe40f123359abe70dULL,-191,(long long)0xd61d42f90daeec49ULL,(long long)0xb1d1a66448fbe80dULL,(long long)0xda7e36facf9dad0fULL,(long long)0x84a31f11e2a41d2eULL,(long long)0x273302e2577329e7ULL,152,(long long)0x583d61399dd0af5ULL,273};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v4 = ap_or_u64(v3, v3);
  for (int i1 = 0; i1 < 16; i1++) {
    v5 = ap_slice(v1, 37, 16);
    v0 = ap_cmov_eq_u4(v4, v4, v0);
    v2 = ap_nand_u8(v2, v2);
    v4 = ap_dot_acc_vi32(v3, v0, v3);
    { ap_u256 w = ap_ld_u256((char *)G + (v3 & 1) * 32); w[2] = v3; ap_st_u256((char *)G + (v0 & 1) * 32, w); v4 = ap_pack_64_16(w); }
    v4 = ap_vreduce_min_vi32(v1);
    v4 = ap_vcast_vu32_from_vi32(v4);
    v3 = ap_div_i4(v5, ((v3) & 7) | 1);
    v3 = ap_vreduce_mul_vi32(v5);
  }
  v3 = ap_div_u16(v4, ((v0) & 7) | 1);
  for (int i11 = 0; i11 < 33; i11++) {
    ap_st_u16((char *)G + ((v5 & 7) * 8 + 2), v3);
    v5 = ap_sub_i4(v0, v4);
    q1 = ap_ld_u128((char *)G + (v0 & 3) * 16);
    ap_st_u8((char *)G + ((v5 & 15) * 8 + 4), v1);
    v5 = ap_slice(v1, 52, 6);
    ;
  }
  for (int i16 = 0; i16 < nlim; i16++) {
    v2 = ap_xor_i16(v2, v2);
    v2 = ap_ld_be32((char *)G + (((v4 & 7) * 8) + 0));
    v4 = ap_div_u4(v3, ((v3) & 7) | 1);
    v4 = ap_slice(v4, 49, 20);
    v3 = ap_vmul_vu8(v4, v5);
    v5 = ap_mul_u32(v1, v2);
    v2 = ap_cmov_ge_i32(v2, v5, v1);
    v2 = ap_div_u8(v2, ((v5) & 7) | 1);
    v5 = ap_nand_u8(v4, v3);
    v5 = ap_mul_i8(v2, v3);
  }
  v0 = (ap_word)((unsigned long long)(v0) * (unsigned long long)(v5) + 5ULL);
  v3 = ap_slice(v1, 29, 27);
  v2 = ap_addi_u16(v5, 100);
  q0 = ap_ld_u128((char *)G + (v5 & 3) * 16);
  v2 = ap_dot_acc_vu32(v1, v2, v4);
  v5 = ap_vsub_rep_vu32(v4, v3);
  v0 = ap_slice(v2, 12, 2);
  v5 = ap_mul_u64(v1, v5);
  v3 = ap_slice(v0, 38, 27);
  v5 = ap_ld_be64((char *)G + (((v5 & 7) * 8) + 0));
  v1 = ap_vcast_vu32_from_vi32(v4);
  for (int i37 = 0; i37 < nlim; i37++) {
    v4 = ap_slice(v1, 37, 9);
    v2 = ap_div_u64(v0, ((v2) & 7) | 1);
    v0 = ap_slice(v0, 61, 23);
    v1 = ap_addi_i4(v2, 0);
    v1 = ap_vadd_vi32(v2, v1);
    v0 = ap_dot_vu4(v5, v3);
    v5 = (ap_word)((unsigned long long)(v4) * (unsigned long long)(v0) + 127ULL);
    v2 = ap_slice(v1, 20, 1);
    v3 = ap_vmul_rep_vi16(v0, v0);
    if ((v4 & 3) == 0) { v0 = ap_add_i64(v3, v2); } else { v0 = ap_xor_i64(v3, v2); }
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5;
  OUT[6] = q0[0] ^ q1[1]; OUT[7] = q2[0] ^ (q3[1] >> 3); return 0; }
