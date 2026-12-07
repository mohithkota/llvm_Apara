#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[14]; int nloop = 32, nlim = 8;
static volatile const long long INIT[26] = {(long long)0x277a4c28fc377c61ULL,(long long)0x40699a838a1d921cULL,289,268,(long long)0x1cbc456dc694494eULL,(long long)0x5f345ff4c2b90e2dULL,(long long)0xb7895f8ed584a285ULL,-131,232,181,(long long)0x86e4c375520f6f47ULL,(long long)0x4ed31d1aadac7842ULL,-98,-298,(long long)0x10f62c7a263ade4fULL,(long long)0x441f7b7775b0cc56ULL,(long long)0x60af7e14804f0c92ULL,(long long)0x914fe099cdc10bffULL,(long long)0xcd1868510a18d7bfULL,-156,(long long)0x72c76d576ed5ad13ULL,(long long)0x511e86f4f8cba2d2ULL,(long long)0xc4506aeb6540e9c8ULL,266,(long long)0x39bc4628d2296d0bULL,(long long)0x567ae18ac6b1b73ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_sub_u64(v2, v0);
  v0 = ap_xnor_i16(v1, v0);
  v0 = ap_and_i64(v3, v2);
  v0 = ap_add_u64(v1, v2);
  v0 = ap_nand_u32(v3, v2);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < 8; i0++) {
    v7 = ap_nand_i8(v7, v6);
    v6 = ap_vcast_vu32_from_vi32(v6);
    ap_st_u16((char *)G + ((v2 & 3) * 8 + 2), v9);
    v7 = ap_mul_u4(v3, v7);
    v6 = ap_vcast_vu8_from_vi8(v2);
    v3 = ap_xor_u64(v4, v2);
    v5 = ap_shl_u16(v2, (v0) & 7);
    v8 = ap_and_i32(v7, v8);
    v5 = ap_or_u8(v0, v6);
    v2 = ap_ld_u8((char *)G + ((v0 & 3) * 8 + 0));
    ;
  }
  v2 = ap_sub_i64(v8, v1);
  v5 = ap_vreduce_add_vu8(v7);
  for (int i12 = 0; i12 < nlim; i12++) {
    v2 = ap_shr_i4(v5, (v2) & 7);
    v6 = ap_addi_i8(v2, 305419896);
    v2 = ap_vmul_vu8(v3, v7);
    v3 = ap_slice(v7, 10, 0);
    v7 = ap_div_u64(v0, ((v5) & 7) | 1);
    v7 = ap_cmov_eq_u32(v4, v9, v4);
    ;
  }
  for (int i18 = 0; i18 < 33; i18++) {
    v8 = ap_vreduce_max_vu8(v0);
    v9 = ap_ld_u8((char *)G + ((v2 & 15) * 8 + 5));
    v5 = ap_and_u16(v3, v6);
    v8 = ap_nor_i16(v2, v4);
    v2 = ap_cmov_gt_u32(v8, v3, v1);
    v2 = ap_pack_64_32(v2, v4);
    v6 = ap_addi_i8(v4, -1);
    v7 = ap_ld_u8((char *)G + ((v3 & 3) * 8 + 0));
    ap_st_u128((char *)G + (v2 & 3) * 16, q2);
  }
  v9 = ap_vmul_rep_vi32(v5, v6);
  v5 = ap_vmul_rep_vi8(v6, v5);
  v7 = ap_vcast_vi8_from_vu8(v2);
  v6 = ap_vcast_vu8_from_vi8(v8);
  v8 = ap_sub_i32(v9, v4);
  v6 = ap_vreduce_add_vi8(v1);
  v0 = v1 ^ ap_set(0, 48949);
  for (int i34 = 0; i34 < 16; i34++) {
    v7 = ap_addi_i32(v2, 0);
    v9 = ap_ld_u8((char *)G + ((v6 & 7) * 8 + 3));
    v0 = ap_xnor_u64(v5, v0);
    ap_st_u16((char *)G + ((v9 & 15) * 8 + 6), v6);
    v2 = ap_vmul_vu8(v8, v5);
    v0 = ap_vsub_rep_vu16(v8, v7);
  }
  v8 = ap_cmov_ge_i64(v0, v2, v3);
  v7 = ap_mul_u32(v2, v3);
  for (int i42 = 0; i42 < 8; i42++) {
    v7 = (ap_word)((unsigned long long)(v8) * (unsigned long long)(v5) + 0ULL);
    v4 = ap_vmul_vi16(v1, v6);
    v4 = ap_vreduce_min_vi32(v2);
    v9 = ap_slice(v1, 25, 5);
    v1 = ap_vmul_vu32(v1, v2);
    { long long ix = 8; v4 = ap_xor_i64(v9, ap_ldpi_i32((char *)G, &ix, 2)); v1 = ap_add_i64(v0, ix); }
    v4 = ap_div_u4(v5, ((v2) & 7) | 1);
    ;
  }
  v2 = ap_or_i32(v2, v4);
  for (int i50 = 0; i50 < nlim; i50++) {
    v3 = ap_nand_u32(v9, v9);
    v6 = ap_vreduce_max_vi4(v7);
    v2 = ap_vsub_rep_vu16(v2, v4);
    v2 = ap_vadd_rep_vi16(v6, v5);
    v5 = ap_cmov_gt_u4(v6, v4, v2);
    v2 = ap_sub_u16(v5, v5);
    q1[0] = v7; v8 = ap_xor_i64(q1[1], v3);
    v3 = ap_xor_u64(v2, v6);
    v6 = ap_vadd_vu16(v1, v7);
    v6 = ap_vsub_rep_vi32(v6, v6);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9;
  OUT[10] = q0[0] ^ q1[1]; OUT[11] = q2[0] ^ (q3[1] >> 3); return 0; }
