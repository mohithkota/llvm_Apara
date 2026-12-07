#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[20]; int nloop = 26, nlim = 2;
static const long long INIT[32] = {(long long)0xae5e84bafcc147c4ULL,(long long)0x75372bd0393383a2ULL,(long long)0x5c084add466c682cULL,-269,(long long)0xf5f0802588b9a79dULL,(long long)0xa86827676848fa9dULL,-49,213,(long long)0x1bb24372a8dbcda5ULL,-124,246,(long long)0x8870b727815bda1ULL,(long long)0xe54d187883d8de50ULL,-233,(long long)0x32a04b615ee6ee17ULL,92,-292,(long long)0x6e3107eaa552b31aULL,(long long)0xde16817bc161bfa7ULL,(long long)0x13b5fff3a3455aaeULL,(long long)0x3b9c07f157eb0252ULL,-84,(long long)0xb66d407de27671a8ULL,(long long)0x1f404bca549a8740ULL,47,(long long)0x92eb1bc080f84d4ULL,107,-161,(long long)0xfca0dc56a8fa310ULL,28,-214,(long long)0xb2946a06c031bf0bULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_xor_i8(v2, v0);
  v1 = ap_sub_i4(v0, v2);
  v0 = ap_nand_i32(v1, v3);
  v0 = ap_nor_i4(v1, v3);
  v0 = ap_mul_u32(v0, v3);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v5 = ap_vsub_vi16(v6, v15);
  v15 = ap_addi_u16(v3, -32768);
  for (int i2 = 0; i2 < nloop; i2++) {
    v14 = (ap_word)((unsigned long long)(v11) * (unsigned long long)(v0) + 1ULL);
    v3 = ap_div_u16(v7, ((v13) & 7) | 1);
    v5 = ap_ld_i16((char *)G + ((v3 & 7) * 8 + 0));
    q1[0] = v8; v15 = ap_xor_i64(q2[0], v5);
  }
  v8 = ap_addi_i32(v2, -1);
  ap_st_u128((char *)G + (v11 & 3) * 16, q1);
  v1 = ap_vreduce_max_vi32(v7);
  v14 = ap_vreduce_max_vi4(v12);
  v4 = ap_or_i32(v5, v8);
  v14 = ap_and_u64(v5, v1);
  v5 = ap_or_i4(v13, v0);
  v2 = ap_cmov_ne_u4(v11, v3, v6);
  v5 = ap_and_i64(v11, v4);
  v6 = ap_sub_i4(v15, v5);
  v3 = ap_dot_acc_vi32(v2, v7, v9);
  v5 = ap_cmov_le_u16(v0, v0, v0);
  { long long ix = 0; for (int j = 0; j < 13; j++) { v7 = ap_mul_i64(v12, ap_ldpi_u32((char *)G, &ix, 2)); v0 = ap_add_i32(v11, j); } }
  v6 = ap_and_u32(v10, v15);
  v2 = ap_dot_vi32(v8, v6);
  v11 = ap_vreduce_add_vu16(v9);
  v3 = ap_or_u8(v2, v0);
  v11 = ap_vadd_vu16(v13, v15);
  ap_st_i16((char *)G + ((v1 & 7) * 8 + 2), v13);
  v13 = ap_xnor_u64(v8, v7);
  v1 = ap_or_u16(v4, v0);
  v1 = ap_ld_i16((char *)G + ((v13 & 3) * 8 + 0));
  v13 = ap_vreduce_max_vu32(v12);
  ap_st_i8((char *)G + ((v10 & 3) * 8 + 4), v11);
  v1 = (ap_word)((unsigned long long)(v1) * (unsigned long long)(v5) + 305419896ULL);
  v10 = ap_slice(v4, 50, 18);
  v7 = ap_vadd_rep_vu32(v8, v3);
  v11 = (ap_word)((unsigned long long)(v15) * (unsigned long long)(v10) + 32767ULL);
  v5 = ap_cmov_le_u16(v6, v1, v1);
  v3 = ap_vadd_rep_vi32(v14, v4);
  v9 = ap_vmul_rep_vi32(v14, v8);
  for (int i37 = 0; i37 < nloop; i37++) {
    v3 = ap_or_i32(v6, v7);
    v7 = ap_or_u8(v10, v4);
    v8 = ap_ld_i16((char *)G + ((v13 & 7) * 8 + 0));
    v7 = ap_xnor_i16(v0, v13);
    v10 = ap_vmul_vi16(v13, v3);
    v9 = ap_dot_vi16(v14, v2);
    v5 = ap_mul_i8(v9, v10);
    v15 = ap_ld_i64((char *)G + ((v10 & 7) * 8 + 0));
    v13 = ap_vcast_vu8_from_vi8(v12);
    v10 = (ap_word)((unsigned long long)(v1) * (unsigned long long)(v3) + 0ULL);
    ;
  }
  v2 = ap_cmov_le_i16(v4, v9, v11);
  { long long ix = 0; for (int j = 0; j < 28; j++) { v2 = ap_xor_i64(v0, ap_ldpi_i32((char *)G, &ix, 1)); v15 = ap_xor_i64(v0, j); } }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15;
  OUT[16] = q0[0] ^ q1[1]; OUT[17] = q2[0] ^ (q3[1] >> 3); return 0; }
