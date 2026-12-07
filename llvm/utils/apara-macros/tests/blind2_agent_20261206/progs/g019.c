#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[10]; int nloop = 1, nlim = 4;
static const long long INIT[22] = {(long long)0xff2f650458e00e8cULL,(long long)0x25f45a8295af4c65ULL,(long long)0x42ac030c1b901e78ULL,(long long)0x4495ce11f7cf5a6cULL,33,-277,(long long)0xe10fadcb339e15b1ULL,(long long)0x1d27ffa333da7327ULL,(long long)0xddb860ca6378c977ULL,-200,(long long)0x943fb835196f8d86ULL,105,(long long)0x4c8e9782fd3d028cULL,(long long)0xd5745df48096cb87ULL,(long long)0xf433c645a31733c3ULL,(long long)0x8b95a17fc65244fbULL,(long long)0xcd2d6a7e1b936545ULL,(long long)0x2377965c310705f4ULL,(long long)0x1ac9cf1b7e4917c1ULL,(long long)0x1c7cbc1754408ebULL,191,(long long)0x7aedf4ae852a2f46ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_xor_u8(v1, v0);
  v2 = ap_add_u16(v3, v3);
  v2 = ap_mul_u16(v2, v3);
  v0 = ap_mul_u16(v3, v2);
  v3 = ap_sub_i32(v2, v3);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_nand_u32(v3, v0);
  v3 = ap_or_i8(v0, v1);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v5 = ap_ld_i64((char *)G + ((v4 & 7) * 8 + 0));
  v0 = ap_vsub_vu32(v3, v4);
  q0[1] = v2; v1 = ap_xor_i64(q2[1], v0);
  for (int i3 = 0; i3 < 3; i3++) {
    v3 = ap_or_u32(v4, v1);
    { long long ix = 32; v5 = ap_xor_i64(v5, ap_ldpi_u16((char *)G, &ix, 3)); v5 = ap_add_i64(v4, ix); }
    v4 = ap_div_u32(v3, ((v3) & 7) | 1);
  }
  v3 = ap_addi_i4(v0, 255);
  v5 = ap_nand_u8(v2, v2);
  v5 = ap_vreduce_add_vu8(v4);
  v2 = ap_cmov_eq_u4(v3, v2, v3);
  v2 = ap_vmul_vi32(v0, v1);
  { ap_u256 w = ap_ld_u256((char *)G + (v1 & 1) * 32); w[3] = v5; ap_st_u256((char *)G + (v5 & 1) * 32, w); v4 = ap_pack_64_16(w); }
  if (v4 > -5) {
    v1 = ap_vmul_rep_vu32(v4, v2);
    v0 = ap_addi_u32(v2, 5);
    v4 = ap_or_i8(v3, v1);
  } else {
    v2 = ap_pack_64_32(v4, v3);
  }
  v2 = ap_shl_i32(v1, (v2) & 7);
  v0 = ap_dot_acc_vu32(v4, v3, v0);
  v3 = ap_cmov_gt_u16(v4, v2, v3);
  q0[1] = v0; v4 = ap_xor_i64(q1[1], v4);
  if ((v3 & 3) == 0) { v3 = ap_add_i64(v1, v5); } else { v4 = ap_xor_i64(v3, v0); }
  v4 = ap_vadd_vu16(v5, v0);
  v5 = ap_ld_i16((char *)G + ((v1 & 7) * 8 + 2));
  v3 = ap_addi_u16(v0, -1);
  if (v3 > -1) {
    if ((v3 & 7) == 1) { v1 = ap_add_i64(v0, v4); } else { v2 = ap_xor_i64(v0, v0); }
    v3 = ap_sub_u32(v0, v0);
    v2 = ap_nor_u16(v2, v2);
  } else {
    ap_st_u128((char *)G + (v0 & 3) * 16, q0);
    v5 = ap_mul_i8(v2, v3);
  }
  v0 = ap_vcast_vu16_from_vi16(v4);
  if ((v1 & 1) == 1) { v4 = ap_add_i64(v3, v2); } else { v0 = ap_xor_i64(v1, v4); }
  v5 = ap_nand_i32(v4, v1);
  v0 = ap_slice(v1, 21, 17);
  v4 = ap_nand_u32(v3, v1);
  { long long ix = 96; v4 = ap_xor_i64(v1, ap_ldpi_u16((char *)G, &ix, -1)); v2 = ap_add_i64(v4, ix); }
  v0 = ap_slice(v5, 24, 0);
  v3 = ap_div_u8(v1, ((v5) & 7) | 1);
  ap_st_i16((char *)G + ((v5 & 15) * 8 + 6), v4);
  ap_st_u64((char *)G + ((v4 & 7) * 8 + 0), v3);
  v0 = ap_vmul_vu16(v3, v1);
  v5 = ap_dot_vu16(v3, v4);
  ap_st_i16((char *)G + ((v5 & 3) * 8 + 4), v5);
  v4 = ap_vadd_vu32(v4, v3);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5;
  OUT[6] = q0[0] ^ q1[1]; OUT[7] = q2[0] ^ (q3[1] >> 3); return 0; }
