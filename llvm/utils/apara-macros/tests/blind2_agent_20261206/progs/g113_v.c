#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[10]; int nloop = 26, nlim = 1;
static volatile const long long INIT[22] = {(long long)0x3d19e971590cbabcULL,(long long)0xda82306307f9a4d3ULL,(long long)0x9938ab0720525804ULL,(long long)0x480e96bbf3bd66fdULL,(long long)0x650de01256ba3d7cULL,(long long)0xf3ba6168625ccc28ULL,(long long)0x9cd8688da34b180ULL,(long long)0xf7cd45782c680e4cULL,-75,205,-132,(long long)0x47180f99ab2516b1ULL,-103,-264,(long long)0xb5c1a70108c1ae6cULL,(long long)0x4d8e4ddbbf9bc6aaULL,(long long)0xd526881c9db41d88ULL,(long long)0xea340fd0075c3f84ULL,183,228,(long long)0x9a0199f5a9f22395ULL,-186};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_xor_u32(v2, v1);
  v1 = ap_sub_u64(v1, v1);
  v1 = ap_sub_i16(v2, v2);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_mul_i16(v1, v3);
  v0 = ap_or_i64(v2, v1);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < nlim; i0++) {
    v3 = ap_vadd_rep_vu8(v4, v2);
    v2 = ap_cmov_gt_u16(v3, v1, v1);
    v1 = ap_slice(v3, 30, 15);
    v4 = ap_nand_u16(v4, v5);
    { ap_u256 w = ap_ld_u256((char *)G + (v2 & 1) * 32); w[3] = v3; ap_st_u256((char *)G + (v0 & 1) * 32, w); v2 = ap_pack_64_16(w); }
  }
  v2 = ap_ld_u64((char *)G + ((v5 & 3) * 8 + 0));
  v3 = ap_addi_i4(v2, 1);
  for (int i7 = 0; i7 < 12; i7++) {
    v5 = ap_or_i16(v5, v3);
    v2 = ap_dot_vi4(v2, v1);
    v2 = h1(v2, v1);
    v4 = (ap_word)((unsigned long long)(v0) * (unsigned long long)(v1) + 305419896ULL);
    v5 = ap_nor_i64(v4, v2);
  }
  v3 = ap_nor_i16(v3, v3);
  { long long ix = 126; for (int j = 0; j < 4; j++) { v5 = ap_add_i64(v2, ap_ldpi_i16((char *)G, &ix, -1)); v3 = ap_xor_i64(v5, j); } }
  { long long ix = 0; for (int j = 0; j < 10; j++) { v5 = ap_xor_i64(v2, ap_ldpi_i32((char *)G, &ix, 3)); v4 = ap_add_i32(v3, j); } }
  for (int i15 = 0; i15 < nlim; i15++) {
    v4 = ap_vmul_vi8(v4, v0);
    v2 = ap_cmov_gt_i8(v1, v0, v0);
    ap_st_u8((char *)G + ((v3 & 15) * 8 + 3), v5);
    v3 = ap_and_u8(v1, v4);
    v3 = ap_sub_i4(v2, v2);
    v5 = ap_vadd_rep_vi8(v3, v1);
    v2 = ap_div_u8(v2, ((v4) & 7) | 1);
    if ((v2 & 7) == 0) { v5 = ap_add_i64(v3, v4); } else { v4 = ap_xor_i64(v2, v4); }
    ;
  }
  v3 = ap_xnor_i8(v3, v5);
  for (int i24 = 0; i24 < 8; i24++) {
    v0 = ap_vsub_vu16(v2, v4);
    v0 = ap_addi_i64(v4, 65535);
    v3 = ap_div_u16(v2, ((v5) & 7) | 1);
    v1 = ap_vsub_rep_vi8(v2, v5);
    ap_st_i64((char *)G + ((v1 & 3) * 8 + 0), v3);
  }
  for (int i29 = 0; i29 < nloop; i29++) {
    ap_st_u128((char *)G + (v3 & 3) * 16, q2);
    v5 = ap_ld_u8((char *)G + ((v4 & 3) * 8 + 1));
    v5 = ap_ld_i16((char *)G + ((v1 & 3) * 8 + 0));
    v0 = ap_xor_i8(v0, v0);
    if ((v3 & 3) == 1) { v0 = ap_add_i64(v1, v0); } else { v5 = ap_xor_i64(v1, v0); }
    ;
  }
  v0 = ap_vcast_vi32_from_vu32(v0);
  { long long ix = 0; for (int j = 0; j < 3; j++) { v4 = ap_sub_i64(v2, ap_ldpi_i64((char *)G, &ix, 3)); v3 = ap_add_i32(v5, j); } }
  v3 = ap_shl_i64(v3, (v4) & 7);
  v1 = ap_addi_u32(v3, -100);
  v5 = ap_ld_be32((char *)G + (((v0 & 7) * 8) + 0));
  v0 = ap_vcast_vu16_from_vi16(v4);
  v2 = ap_or_u16(v2, v2);
  v2 = ap_or_u4(v4, v4);
  v2 = ap_addi_i8(v5, 0);
  v5 = ap_add_i8(v1, v2);
  v5 = ap_and_u32(v2, v5);
  v0 = ap_nor_u16(v0, v0);
  v4 = (ap_word)((unsigned long long)(v2) * (unsigned long long)(v0) + 128ULL);
  for (int i47 = 0; i47 < nlim; i47++) {
    v1 = ap_dot_vu32(v1, v2);
    v3 = ap_xnor_i64(v1, v3);
    { ap_u256 w = ap_ld_u256((char *)G + (v3 & 1) * 32); w[2] = v0; ap_st_u256((char *)G + (v2 & 1) * 32, w); v5 = ap_pack_64_16(w); }
    v2 = ap_cmov_eq_u4(v5, v4, v2);
    v2 = ap_addi_u16(v2, 127);
    v3 = ap_abs_vu32(v2);
    v1 = ap_vadd_rep_vi32(v5, v0);
    v0 = ap_or_i64(v1, v2);
    v2 = ap_vadd_rep_vi8(v1, v2);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5;
  OUT[6] = q0[0] ^ q1[1]; OUT[7] = q2[0] ^ (q3[1] >> 3); return 0; }
