#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[10]; int nloop = 38, nlim = 4;
static const long long INIT[22] = {-68,(long long)0xedb4ed42e956c8abULL,-166,(long long)0x406f935353fa1efdULL,(long long)0x20aae0da1aa294ccULL,128,-101,(long long)0x60b4360a4024f66cULL,(long long)0x19443315b5ca2fd0ULL,124,111,223,-207,(long long)0xcf3ac5990d39534dULL,164,(long long)0x2f75945c16320eabULL,151,208,(long long)0xd704c2bbde30d172ULL,(long long)0x897a7510e0ce4e43ULL,(long long)0xb2cf3135074319c5ULL,(long long)0xee0795a8c59fc2e5ULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v2 = ap_vcast_vu16_from_vi16(v1);
  v2 = ap_nand_u64(v4, v0);
  v3 = ap_xnor_u32(v1, v1);
  for (int i3 = 0; i3 < nloop; i3++) {
    if ((v1 & 3) != 0) { v2 = ap_add_i64(v5, v5); } else { v3 = ap_xor_i64(v5, v2); }
    v0 = ap_abs_vu16(v3);
    v0 = ap_dot_vi8(v0, v1);
    v5 = ap_shl_u32(v0, (v5) & 7);
    ap_st_u8((char *)G + ((v3 & 7) * 8 + 6), v3);
    v2 = ap_xor_i4(v5, v4);
    v3 = ap_vmul_vu8(v4, v4);
    v0 = ap_dot_acc_vi8(v0, v3, v5);
  }
  v0 = ap_xor_u16(v4, v0);
  q1 = ap_ld_u128((char *)G + (v5 & 3) * 16);
  ap_st_i16((char *)G + ((v2 & 7) * 8 + 4), v4);
  if ((v3 & 1) == 0) { v4 = ap_add_i64(v5, v3); } else { v2 = ap_xor_i64(v3, v0); }
  v5 = ap_vreduce_max_vu4(v4);
  v1 = ap_abs_vi8(v0);
  v1 = ap_vadd_rep_vu8(v0, v1);
  v4 = ap_shr_i8(v4, (v1) & 7);
  v4 = ap_vsub_rep_vu32(v0, v4);
  for (int i20 = 0; i20 < 16; i20++) {
    v1 = ap_dot_vi16(v0, v3);
    v0 = ap_addi_i4(v4, 32767);
    v4 = ap_ld_u64((char *)G + ((v3 & 7) * 8 + 0));
    v3 = ap_vmul_rep_vu32(v3, v4);
    v4 = ap_vcast_vi32_from_vu32(v5);
    v0 = ap_dot_vi16(v2, v5);
    v0 = ap_addi_u32(v3, 0);
    v0 = ap_shl_i8(v5, (v3) & 7);
    v2 = ap_xor_u64(v1, v0);
    v2 = ap_vcast_vu8_from_vi8(v5);
    ;
  }
  v4 = ap_dot_vi16(v3, v4);
  v4 = ap_cmov_eq_i16(v5, v2, v2);
  for (int i32 = 0; i32 < nlim; i32++) {
    v0 = ap_slice(v1, 12, 7);
    v3 = ap_vreduce_min_vu4(v0);
    v2 = (ap_word)((unsigned long long)(v1) * (unsigned long long)(v3) + 32767ULL);
    v5 = ap_shl_u8(v4, (v1) & 7);
    v1 = (ap_word)((unsigned long long)(v3) * (unsigned long long)(v2) + 32767ULL);
    v3 = ap_vcast_vu32_from_vi32(v5);
  }
  v2 = ap_xor_i32(v2, v1);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5;
  OUT[6] = q0[0] ^ q1[1]; OUT[7] = q2[0] ^ (q3[1] >> 3); return 0; }
