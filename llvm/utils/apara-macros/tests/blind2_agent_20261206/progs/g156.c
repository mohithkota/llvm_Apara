#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[28]; int nloop = 24, nlim = 22;
static const long long INIT[40] = {(long long)0x28502be1f54188c6ULL,-161,156,(long long)0x26bc6badeda6a5aaULL,(long long)0x3a579f522764517ULL,(long long)0x8930fec60939a82fULL,(long long)0xe4d0e20cc1abb4f6ULL,(long long)0xcf56754a930463b2ULL,-192,(long long)0xcff3f105c70f083ULL,299,(long long)0x7417b790e3fdb2b2ULL,-42,(long long)0x135a049a3fe63ae7ULL,(long long)0xc0a53952cbe022deULL,(long long)0x206509634918ddbcULL,(long long)0x9e7008f06fe5de1dULL,137,(long long)0x946dc3343e831c9bULL,-280,(long long)0xf76b0da22c1d4feeULL,(long long)0x864afb08a456293bULL,47,(long long)0x112563d7608ba8d2ULL,(long long)0x4d9d72bc3b5e78aULL,40,(long long)0xa7569ff0de564f7dULL,-193,5,177,86,222,(long long)0xebb6ca7a3e09e67eULL,297,(long long)0x1f241650476600d5ULL,(long long)0xc33b6222f6dbe759ULL,(long long)0x8a40150137e9cc9dULL,(long long)0x9f16951d2efc1443ULL,282,(long long)0x21c1d32985edd0b1ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_add_i16(v2, v3);
  v1 = ap_and_u8(v2, v1);
  v1 = ap_add_u8(v0, v1);
  v3 = ap_xor_i32(v1, v1);
  v3 = ap_xnor_u4(v1, v3);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < nloop; i0++) {
    v12 = ap_vmul_rep_vi16(v19, v4);
    v12 = ap_mul_u4(v4, v0);
    { long long ix = 32; v3 = ap_xor_i64(v10, ap_ldpi_i16((char *)G, &ix, 1)); v23 = ap_add_i64(v17, ix); }
    v7 = ap_vreduce_min_vi4(v20);
    v4 = ap_dot_vi32(v23, v22);
    v10 = ap_xor_u64(v1, v23);
    ;
  }
  v6 = v0 ^ ap_set(2, 11506);
  v18 = v21 ^ ap_set(3, 28320);
  v15 = ap_dot_vu32(v11, v5);
  v16 = ap_nor_i64(v16, v16);
  for (int i10 = 0; i10 < nlim; i10++) {
    v23 = ap_cmov_ge_u32(v23, v4, v10);
    v19 = ap_dot_acc_vi16(v3, v16, v1);
    q1 = ap_ld_u128((char *)G + (v16 & 3) * 16);
    if ((v6 & 7) == 0) { v1 = ap_add_i64(v0, v7); } else { v18 = ap_xor_i64(v4, v11); }
    ;
  }
  v13 = ap_shr_u64(v13, (v22) & 7);
  v18 = ap_dot_vi8(v8, v4);
  v10 = (ap_word)((unsigned long long)(v18) * (unsigned long long)(v9) + 32768ULL);
  v14 = ap_mul_i4(v18, v2);
  ap_st_u128((char *)G + (v17 & 3) * 16, q0);
  v11 = ap_vreduce_mul_vu32(v3);
  v8 = ap_cmov_gt_i32(v20, v15, v10);
  v13 = ap_pack_64_32(v7, v22);
  q2[0] = v12; v9 = ap_xor_i64(q0[1], v20);
  v13 = ap_xnor_i32(v19, v0);
  v16 = ap_vsub_vi32(v11, v18);
  v13 = ap_dot_vu8(v1, v11);
  v22 = ap_vcast_vi8_from_vu8(v12);
  v23 = ap_xnor_u8(v4, v3);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
