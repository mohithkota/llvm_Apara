#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[14]; int nloop = 1, nlim = 2;
static volatile const long long INIT[26] = {(long long)0x7311d8a3c2ce6f44ULL,(long long)0xc9e9c616612e7696ULL,(long long)0x741c7a87ce42c82ULL,99,(long long)0xc4647159c324c985ULL,(long long)0x442e3d437204e52dULL,-66,(long long)0xe6c3f3391a2b8f1fULL,(long long)0x6839eb905b6e6e3ULL,-291,90,132,240,(long long)0xf06d3fef701966a0ULL,(long long)0x587fd2803bab6c39ULL,(long long)0xc2cd789a380208a9ULL,(long long)0xed2f89d94a2f20aaULL,(long long)0xea90a8f0d66b829eULL,(long long)0x19999e3fa46d6753ULL,(long long)0xb94067edfe175330ULL,-177,212,132,(long long)0xab99254ae901e35cULL,(long long)0x966baea148beab13ULL,211};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_add_u16(v1, v3);
  v0 = ap_xor_u32(v2, v0);
  v0 = ap_mul_u32(v3, v2);
  v1 = ap_nand_i4(v2, v3);
  v3 = ap_xnor_i32(v0, v1);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_xor_u16(v2, v0);
  v3 = ap_xnor_u32(v1, v3);
  v2 = ap_xor_u64(v1, v3);
  v0 = ap_nor_u4(v0, v2);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v8 = ap_dot_acc_vi16(v4, v0, v1);
  if (v0 != -5) {
    v9 = ap_addi_i8(v2, -100);
    v2 = ap_div_i16(v4, ((v8) & 7) | 1);
  } else {
    v5 = ap_slice(v7, 37, 29);
  }
  v6 = ap_nor_u4(v3, v4);
  if (v8 < 4) {
    v2 = ap_ld_i8((char *)G + ((v0 & 7) * 8 + 0));
    v8 = ap_mul_u16(v6, v8);
  } else {
    v8 = h1(v3, v8);
  }
  v6 = ap_vmul_vu16(v0, v4);
  v1 = ap_add_i64(v1, v4);
  v6 = ap_div_i16(v9, ((v4) & 7) | 1);
  v3 = ap_cmov_le_i4(v9, v7, v2);
  ap_st_i8((char *)G + ((v6 & 3) * 8 + 5), v1);
  v6 = v9 ^ ap_set(3, 64533);
  if (v6 == 3) {
    v0 = ap_nor_i64(v2, v3);
    ap_st_i32((char *)G + ((v5 & 7) * 8 + 0), v4);
  } else {
    v5 = ap_nor_u32(v8, v7);
    v8 = (ap_word)((unsigned long long)(v3) * (unsigned long long)(v1) + 65535ULL);
    v2 = ap_mul_i16(v8, v3);
  }
  v5 = ap_shr_u4(v5, (v1) & 7);
  ap_st_u64((char *)G + ((v2 & 15) * 8 + 0), v5);
  for (int i21 = 0; i21 < nlim; i21++) {
    v6 = ap_ld_u16((char *)G + ((v9 & 15) * 8 + 0));
    v9 = ap_xnor_i32(v1, v4);
    v8 = ap_vsub_rep_vi32(v1, v7);
  }
  if (v0 == -5) {
    v1 = v6 ^ ap_set(1, 5245);
    v1 = ap_nor_i16(v7, v2);
    v2 = ap_pack_64_32(v1, v6);
  } else {
    v3 = ap_ld_u8((char *)G + ((v7 & 7) * 8 + 1));
    v0 = ap_slice(v4, 5, 0);
  }
  v6 = ap_shr_u4(v1, (v1) & 7);
  { ap_u256 w = ap_ld_u256((char *)G + (v7 & 1) * 32); w[0] = v4; ap_st_u256((char *)G + (v3 & 1) * 32, w); v9 = ap_pack_64_16(w); }
  ap_st_u64((char *)G + ((v5 & 7) * 8 + 0), v8);
  v4 = ap_xor_i8(v1, v7);
  if (v9 == -2) {
    { ap_u256 w = ap_ld_u256((char *)G + (v0 & 1) * 32); w[2] = v2; ap_st_u256((char *)G + (v5 & 1) * 32, w); v9 = ap_pack_64_16(w); }
    ap_st_u8((char *)G + ((v3 & 7) * 8 + 1), v8);
  } else {
    v3 = ap_cmov_gt_i8(v0, v3, v6);
    v1 = ap_xnor_i8(v0, v0);
    v7 = ap_div_u4(v7, ((v2) & 7) | 1);
  }
  if (v5 > 3) {
    v5 = ap_mul_i16(v4, v1);
    v4 = ap_vcast_vi32_from_vu32(v2);
    ap_st_i32((char *)G + ((v8 & 15) * 8 + 0), v5);
  } else {
    v6 = ap_ld_i64((char *)G + ((v2 & 7) * 8 + 0));
    v3 = ap_dot_acc_vi4(v4, v1, v7);
    v6 = ap_ld_u8((char *)G + ((v8 & 7) * 8 + 0));
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9;
  OUT[10] = q0[0] ^ q1[1]; OUT[11] = q2[0] ^ (q3[1] >> 3); return 0; }
