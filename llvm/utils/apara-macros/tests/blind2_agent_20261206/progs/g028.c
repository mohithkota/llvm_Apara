#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[10]; int nloop = 2, nlim = 4;
static const long long INIT[22] = {(long long)0x39f5c88e2d94628bULL,(long long)0xc37f0ce876cf29a6ULL,(long long)0x24f1e3cd369cbd3fULL,(long long)0xf488c78dd79e9be5ULL,(long long)0x3383ac783005a658ULL,(long long)0x11cda0b83d693da9ULL,(long long)0xe5db963bfc17ebbeULL,(long long)0xd34787e4fd2fc982ULL,(long long)0xeed09383e76c8be0ULL,(long long)0xb90efd13b0c97126ULL,-23,159,(long long)0xef40e6a303634a7eULL,-34,(long long)0xe8f015e3889b1d83ULL,-174,(long long)0x2ae3dd43e2d939feULL,(long long)0x859e3a811b8817dULL,(long long)0xce751b8dd5f36b01ULL,(long long)0x60a5df0e28d5975dULL,95,-121};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_mul_i64(v1, v3);
  v0 = ap_and_i4(v2, v2);
  v3 = ap_nand_i16(v3, v1);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_nor_i32(v3, v2);
  v2 = ap_and_i4(v0, v3);
  v2 = ap_nand_i16(v0, v3);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v1 = ap_sub_u64(v0, v5);
  ap_st_u64((char *)G + ((v0 & 3) * 8 + 0), v1);
  ap_st_u64((char *)G + ((v4 & 7) * 8 + 0), v5);
  v3 = ap_vcast_vu16_from_vi16(v5);
  for (int i4 = 0; i4 < 2; i4++) {
    v4 = ap_cmov_lt_u32(v0, v2, v0);
    v3 = ap_slice(v3, 50, 18);
    q1[0] = v3; v1 = ap_xor_i64(q0[0], v2);
    v1 = ap_vreduce_add_vi32(v4);
  }
  v3 = ap_vreduce_mul_vi32(v0);
  for (int i9 = 0; i9 < nlim; i9++) {
    v0 = ap_shr_i32(v2, (v5) & 7);
    v2 = ap_cmov_eq_i32(v4, v0, v0);
    v1 = ap_vsub_rep_vi8(v4, v1);
    v3 = ap_dot_vu32(v5, v4);
  }
  v3 = ap_shr_i32(v0, (v2) & 7);
  v2 = ap_dot_vu8(v2, v4);
  v0 = ap_nor_u4(v4, v2);
  if ((v5 & 7) != 0) { v2 = ap_add_i64(v4, v1); } else { v2 = ap_xor_i64(v4, v3); }
  for (int i17 = 0; i17 < nloop; i17++) {
    v2 = ap_dot_vi8(v5, v4);
    v0 = ap_ld_u8((char *)G + ((v2 & 3) * 8 + 6));
    ;
  }
  v4 = ap_vreduce_min_vu4(v1);
  if ((v1 & 15) != 1) { v0 = ap_add_i64(v4, v3); } else { v3 = ap_xor_i64(v3, v4); }
  v3 = ap_sub_u8(v1, v1);
  q2 = ap_ld_u128((char *)G + (v2 & 3) * 16);
  v5 = ap_addi_i4(v2, 32767);
  v3 = ap_nand_u8(v2, v5);
  v2 = ap_cmov_lt_i8(v3, v0, v2);
  v0 = ap_or_i16(v5, v1);
  v0 = ap_slice(v1, 6, 1);
  v0 = ap_nor_i64(v0, v4);
  v0 = ap_ld_i64((char *)G + ((v4 & 15) * 8 + 0));
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5;
  OUT[6] = q0[0] ^ q1[1]; OUT[7] = q2[0] ^ (q3[1] >> 3); return 0; }
