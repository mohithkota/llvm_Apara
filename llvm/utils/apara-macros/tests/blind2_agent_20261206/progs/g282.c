#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[10]; int nloop = 39, nlim = 24;
static const long long INIT[22] = {-145,(long long)0x51fdfe3136526901ULL,(long long)0xda007670515e1378ULL,(long long)0x71b6822a92dbe38dULL,198,(long long)0x4ae8ed7bc57a06dfULL,(long long)0x557eea98cb655784ULL,51,(long long)0x44d0146d3fec7e8eULL,194,-73,(long long)0x16c5587cd41906cbULL,(long long)0x9eb4ac793a24440dULL,-31,33,(long long)0xb0c3cb6e7e548a28ULL,(long long)0x3b41a1049f18b24cULL,(long long)0xd88f5adda968f6f5ULL,(long long)0x720e2b898f3aabb9ULL,-5,-270,265};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_xnor_u8(v1, v3);
  v3 = ap_or_u64(v2, v0);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_nor_u4(v0, v1);
  v3 = ap_add_i64(v3, v2);
  v0 = ap_and_i8(v3, v1);
  v3 = ap_or_u8(v2, v0);
  v1 = ap_sub_u8(v3, v3);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  ap_st_u16((char *)G + ((v4 & 7) * 8 + 6), v2);
  v5 = ap_vreduce_add_vi8(v1);
  v4 = ap_div_u32(v5, ((v0) & 7) | 1);
  { long long ix = 0; for (int j = 0; j < 5; j++) { v2 = ap_sub_i64(v3, ap_ldpi_i64((char *)G, &ix, 3)); v0 = ap_xor_i64(v3, j); } }
  { long long ix = 126; for (int j = 0; j < 15; j++) { v2 = ap_add_i64(v4, ap_ldpi_u16((char *)G, &ix, -3)); v5 = ap_add_i32(v0, j); } }
  { long long ix = 0; for (int j = 0; j < 7; j++) { v3 = ap_sub_i64(v0, ap_ldpi_u8((char *)G, &ix, 3)); v1 = ap_add_i32(v2, j); } }
  ap_st_u128((char *)G + (v4 & 3) * 16, q2);
  v0 = ap_xor_i32(v1, v3);
  v0 = ap_vreduce_max_vu4(v4);
  v3 = ap_dot_acc_vu32(v1, v5, v3);
  v2 = ap_addi_i32(v5, -1);
  v3 = ap_xor_u16(v0, v1);
  v2 = ap_cmov_gt_u32(v5, v4, v2);
  ap_st_i16((char *)G + ((v1 & 15) * 8 + 2), v0);
  v2 = ap_vreduce_add_vi16(v0);
  for (int i15 = 0; i15 < 12; i15++) {
    v4 = ap_addi_u4(v1, 127);
    v0 = v2 ^ ap_set(4, 62684);
    v3 = ap_xnor_i8(v4, v2);
    v2 = ap_dot_acc_vi8(v2, v3, v0);
    ;
  }
  q0[0] = v5; v3 = ap_xor_i64(q2[0], v1);
  for (int i20 = 0; i20 < nloop; i20++) {
    v4 = ap_slice(v3, 23, 16);
    ap_st_u64((char *)G + ((v2 & 7) * 8 + 0), v3);
    v1 = ap_shr_u16(v0, (v0) & 7);
    v2 = ap_xnor_i32(v5, v3);
    v1 = ap_dot_acc_vi8(v2, v3, v2);
    ap_st_i64((char *)G + ((v2 & 3) * 8 + 0), v1);
    v5 = ap_add_u32(v4, v2);
    ap_st_i8((char *)G + ((v4 & 3) * 8 + 5), v5);
    v3 = ap_ld_u64((char *)G + ((v2 & 7) * 8 + 0));
    ;
  }
  v5 = ap_vreduce_max_vu16(v2);
  v0 = v2 ^ ap_set(3, 35901);
  v3 = ap_div_u4(v4, ((v0) & 7) | 1);
  v5 = ap_vsub_vi8(v1, v5);
  v0 = ap_vreduce_max_vu32(v5);
  v5 = ap_xnor_u32(v4, v0);
  v4 = ap_and_i4(v1, v5);
  ap_st_u128((char *)G + (v3 & 3) * 16, q0);
  v1 = ap_vmul_vi32(v4, v2);
  v2 = ap_shr_i4(v3, (v3) & 7);
  ap_st_u8((char *)G + ((v4 & 7) * 8 + 2), v4);
  for (int i40 = 0; i40 < nlim; i40++) {
    v4 = ap_dot_vu32(v5, v5);
    v0 = ap_addi_u8(v1, 65535);
    v4 = (ap_word)((unsigned long long)(v2) * (unsigned long long)(v4) + 32768ULL);
    ap_st_i8((char *)G + ((v4 & 3) * 8 + 2), v4);
    H[(v2 & 31)] = (unsigned char)(v4);
    v3 = v2 ^ ap_set(3, 16035);
    v4 = ap_xor_i32(v2, v3);
    if ((v3 & 7) == 1) { v0 = ap_add_i64(v3, v3); } else { v4 = ap_xor_i64(v2, v3); }
    v5 = ap_xnor_i8(v3, v0);
    { ap_u256 w = ap_ld_u256((char *)G + (v1 & 1) * 32); w[2] = v5; ap_st_u256((char *)G + (v2 & 1) * 32, w); v3 = ap_pack_64_16(w); }
  }
  for (int i50 = 0; i50 < nlim; i50++) {
    v0 = ap_xor_u4(v0, v3);
    v5 = ap_sub_u64(v3, v5);
    v5 = ap_cmov_ge_i8(v5, v1, v5);
    v5 = ap_vreduce_min_vi32(v3);
    v0 = ap_add_u64(v4, v1);
    v4 = ap_or_u16(v4, v0);
    ;
  }
  for (int i56 = 0; i56 < nloop; i56++) {
    v3 = (ap_word)((unsigned long long)(v4) * (unsigned long long)(v2) + 32768ULL);
    v2 = ap_pack_64_32(v2, v2);
    v4 = ap_ld_i32((char *)G + ((v4 & 15) * 8 + 0));
    if ((v2 & 3) != 1) { v3 = ap_add_i64(v5, v1); } else { v0 = ap_xor_i64(v1, v3); }
    ap_st_u128((char *)G + (v2 & 3) * 16, q2);
    v1 = ap_nor_i64(v3, v0);
    v4 = ap_pack_64_32(v4, v4);
  }
  v5 = ap_abs_vu8(v4);
  { ap_u256 w = ap_ld_u256((char *)G + (v5 & 1) * 32); w[3] = v4; ap_st_u256((char *)G + (v4 & 1) * 32, w); v2 = ap_pack_64_16(w); }
  v0 = ap_vreduce_min_vi32(v0);
  v0 = ap_slice(v0, 50, 22);
  for (int i67 = 0; i67 < nloop; i67++) {
    v4 = ap_vcast_vi32_from_vu32(v1);
    v1 = ap_nand_i64(v2, v0);
    v4 = ap_div_i4(v3, ((v4) & 7) | 1);
    v0 = ap_vmul_vi32(v1, v4);
    v0 = ap_xor_u4(v2, v2);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5;
  OUT[6] = q0[0] ^ q1[1]; OUT[7] = q2[0] ^ (q3[1] >> 3); return 0; }
