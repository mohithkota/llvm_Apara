#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[10]; int nloop = 15, nlim = 28;
static const long long INIT[22] = {262,(long long)0xe6b9356a97bf2cc1ULL,(long long)0x1bbe955cf833393cULL,(long long)0xf27a98e7cb7a15edULL,(long long)0xdf44420a0757727cULL,(long long)0xffd6542053cf5d54ULL,(long long)0xf91d446417da7dc7ULL,-33,(long long)0xfe530865987452d6ULL,196,(long long)0x89b69ec9ea9e80a4ULL,(long long)0xb262b66264742475ULL,(long long)0x2baee80e621b707ULL,(long long)0x9ff55f41ed916258ULL,(long long)0x22be0291e6ba6394ULL,188,(long long)0x57f42e423c50f93fULL,66,158,146,(long long)0xa2bec6e156750ea3ULL,-179};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_and_u16(v0, v0);
  v1 = ap_xnor_i8(v3, v1);
  v1 = ap_and_i4(v3, v3);
  v1 = ap_or_i64(v3, v0);
  v2 = ap_sub_i32(v1, v0);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_mul_u16(v3, v0);
  v3 = ap_xnor_i64(v1, v3);
  v3 = ap_add_i8(v3, v3);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v1 = ap_vsub_rep_vu8(v3, v4);
  for (int i1 = 0; i1 < nloop; i1++) {
    v3 = ap_ld_u32((char *)G + ((v3 & 3) * 8 + 4));
    v0 = ap_cmov_ne_i4(v1, v1, v2);
    v3 = ap_nor_u8(v0, v4);
    v3 = ap_vreduce_add_vu8(v0);
    v3 = ap_ld_i16((char *)G + ((v5 & 3) * 8 + 6));
    v5 = ap_dot_vi8(v4, v5);
    v0 = ap_pack_64_32(v1, v4);
    v0 = h1(v1, v4);
    v1 = (ap_word)((unsigned long long)(v2) * (unsigned long long)(v3) + 5ULL);
    v4 = ap_div_u32(v3, ((v5) & 7) | 1);
    ;
  }
  v4 = ap_shr_i32(v2, (v2) & 7);
  for (int i12 = 0; i12 < nlim; i12++) {
    v5 = ap_vcast_vu16_from_vi16(v1);
    ap_st_i16((char *)G + ((v2 & 7) * 8 + 0), v0);
    v4 = ap_nand_u64(v3, v2);
    v1 = ap_xor_i64(v2, v0);
  }
  v3 = ap_and_u8(v4, v4);
  v0 = ap_vsub_rep_vu16(v5, v2);
  v0 = ap_vcast_vu32_from_vi32(v0);
  for (int i19 = 0; i19 < nloop; i19++) {
    ap_st_i64((char *)G + ((v5 & 7) * 8 + 0), v4);
    v5 = ap_vreduce_add_vu32(v5);
    v4 = ap_ld_i16((char *)G + ((v4 & 3) * 8 + 4));
    v4 = ap_mul_i8(v5, v1);
    v5 = ap_dot_vi32(v3, v3);
    ;
  }
  for (int i24 = 0; i24 < 8; i24++) {
    v4 = ap_vcast_vi16_from_vu16(v5);
    ap_st_u128((char *)G + (v1 & 3) * 16, q2);
    v5 = ap_add_i32(v1, v1);
    v5 = ap_ld_be32((char *)G + (((v0 & 7) * 8) + 0));
    v2 = ap_cmov_ne_u16(v4, v0, v4);
    v0 = ap_dot_vi4(v0, v3);
    v4 = ap_vadd_vu8(v2, v2);
    v3 = ap_addi_u16(v1, 5);
    v5 = ap_shr_i16(v1, (v4) & 7);
    ;
  }
  v2 = ap_div_u4(v3, ((v0) & 7) | 1);
  v1 = ap_vcast_vu32_from_vi32(v4);
  v3 = ap_dot_acc_vi8(v3, v2, v3);
  { ap_u256 w = ap_ld_u256((char *)G + (v0 & 1) * 32); w[1] = v2; ap_st_u256((char *)G + (v4 & 1) * 32, w); v5 = ap_pack_64_16(w); }
  ap_st_u32((char *)G + ((v0 & 3) * 8 + 4), v2);
  { long long ix = 120; for (int j = 0; j < 15; j++) { v3 = ap_mul_i64(v2, ap_ldpi_i64((char *)G, &ix, -1)); v2 = ap_xor_i64(v1, j); } }
  for (int i39 = 0; i39 < 8; i39++) {
    v1 = ap_vcast_vu32_from_vi32(v2);
    if ((v0 & 7) != 1) { v1 = ap_add_i64(v2, v5); } else { v5 = ap_xor_i64(v1, v0); }
    v0 = ap_dot_acc_vi32(v2, v5, v0);
    v4 = ap_slice(v2, 19, 3);
    v2 = ap_cmov_ne_i8(v0, v2, v1);
    v1 = ap_ld_i32((char *)G + ((v2 & 15) * 8 + 0));
    v1 = ap_and_u4(v3, v2);
    v4 = ap_mul_i16(v2, v3);
    q1[0] = v2; v4 = ap_xor_i64(q2[1], v4);
    v5 = ap_or_i32(v2, v0);
    ;
  }
  v5 = ap_addi_i16(v2, 255);
  v0 = ap_addi_i32(v1, 127);
  for (int i51 = 0; i51 < nlim; i51++) {
    v2 = ap_cmov_ne_i16(v4, v0, v0);
    v4 = ap_cmov_lt_i8(v0, v1, v1);
    v4 = ap_nand_i32(v2, v2);
    v5 = ap_dot_acc_vi32(v0, v1, v4);
    v3 = ap_add_i32(v2, v5);
    q0 = ap_ld_u128((char *)G + (v1 & 3) * 16);
    v4 = ap_xnor_i64(v3, v3);
    v1 = ap_ld_u16((char *)G + ((v2 & 3) * 8 + 0));
    v4 = ap_ld_u16((char *)G + ((v5 & 3) * 8 + 0));
    v3 = ap_vmul_rep_vi32(v4, v3);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5;
  OUT[6] = q0[0] ^ q1[1]; OUT[7] = q2[0] ^ (q3[1] >> 3); return 0; }
