#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[28]; int nloop = 3, nlim = 2;
static const long long INIT[40] = {(long long)0x4120ac1510bc09c5ULL,41,(long long)0xd09b0bf1d58af959ULL,(long long)0xe8e0e2373f725d53ULL,(long long)0x124327d2d2437577ULL,286,135,-247,58,(long long)0xd0e93b1df9744fc0ULL,-41,(long long)0x567c2d5ff0b169d0ULL,-68,236,(long long)0x64563cfdf9c84f80ULL,-262,243,(long long)0xb5214bbc75a68481ULL,(long long)0xff4ecdd78a50099aULL,(long long)0xf7de75daf9b970f8ULL,162,54,288,(long long)0xff225de94ed3977bULL,(long long)0x77b5acf2d0d8533dULL,(long long)0x282fcf215c661e05ULL,-119,(long long)0x84367925e0f778bcULL,(long long)0x2b8236053fce7edeULL,(long long)0x7d38035abc302211ULL,(long long)0x569f3c8555a79857ULL,102,(long long)0x4d4dadec1d4386fbULL,(long long)0xb201daaf8e4fa7c5ULL,7,(long long)0x8362532648e6646eULL,(long long)0xe82d995e05c20268ULL,(long long)0xc5fb78cbe2743da2ULL,(long long)0xe5000a028ae94a13ULL,-177};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_add_u4(v1, v2);
  v1 = ap_xnor_u8(v3, v3);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_add_u64(v1, v1);
  v1 = ap_xor_u8(v0, v2);
  v3 = ap_sub_i8(v2, v1);
  v0 = ap_nand_i8(v1, v2);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v13 = ap_shr_i32(v9, (v21) & 7);
  v7 = ap_ld_i32((char *)G + ((v18 & 15) * 8 + 0));
  v13 = ap_cmov_gt_i8(v10, v9, v1);
  v6 = ap_vmul_vi8(v5, v17);
  q1[1] = v1; v18 = ap_xor_i64(q3[0], v7);
  v17 = ap_dot_acc_vi8(v14, v11, v10);
  v0 = ap_and_i16(v11, v7);
  v15 = ap_vcast_vu16_from_vi16(v10);
  for (int i8 = 0; i8 < nloop; i8++) {
    v1 = (ap_word)((unsigned long long)(v22) * (unsigned long long)(v20) + 1ULL);
    v2 = ap_nand_u32(v14, v3);
    v21 = ap_slice(v18, 17, 9);
    v15 = ap_ld_u16((char *)G + ((v10 & 15) * 8 + 0));
    v15 = ap_shr_i64(v6, (v19) & 7);
    v19 = ap_ld_i64((char *)G + ((v16 & 15) * 8 + 0));
  }
  v9 = ap_vcast_vi8_from_vu8(v22);
  v8 = ap_nor_u16(v13, v8);
  for (int i16 = 0; i16 < nloop; i16++) {
    v7 = ap_vreduce_add_vi4(v8);
    q0 = ap_ld_u128((char *)G + (v4 & 3) * 16);
    if ((v9 & 15) != 1) { v17 = ap_add_i64(v1, v5); } else { v20 = ap_xor_i64(v1, v14); }
    { ap_u256 w = ap_ld_u256((char *)G + (v3 & 1) * 32); w[0] = v7; ap_st_u256((char *)G + (v17 & 1) * 32, w); v10 = ap_pack_64_16(w); }
    v4 = ap_pack_64_32(v3, v23);
    v23 = (ap_word)((unsigned long long)(v7) * (unsigned long long)(v0) + 305419896ULL);
  }
  v20 = ap_vcast_vu16_from_vi16(v2);
  v3 = ap_vadd_vu32(v5, v19);
  v9 = ap_add_u32(v15, v20);
  v20 = ap_sub_u16(v4, v10);
  { ap_u256 w = ap_ld_u256((char *)G + (v23 & 1) * 32); w[1] = v18; ap_st_u256((char *)G + (v10 & 1) * 32, w); v8 = ap_pack_64_16(w); }
  v4 = ap_vsub_rep_vu8(v2, v13);
  v18 = ap_vmul_rep_vu32(v12, v10);
  ap_st_i16((char *)G + ((v3 & 3) * 8 + 6), v6);
  v16 = ap_or_u16(v23, v12);
  v3 = ap_xor_i8(v2, v15);
  v0 = ap_xnor_u32(v0, v20);
  v0 = ap_addi_u16(v9, -32768);
  v17 = ap_ld_i16((char *)G + ((v17 & 15) * 8 + 6));
  v7 = ap_vsub_rep_vi32(v0, v23);
  v21 = ap_pack_64_32(v14, v0);
  if ((v16 & 15) == 0) { v23 = ap_add_i64(v21, v17); } else { v13 = ap_xor_i64(v17, v1); }
  v4 = ap_div_u64(v4, ((v16) & 7) | 1);
  v14 = ap_abs_vi4(v15);
  v6 = ap_slice(v23, 49, 10);
  v19 = ap_ld_i64((char *)G + ((v9 & 7) * 8 + 0));
  v18 = ap_nor_u16(v21, v6);
  if (v8 < -5) {
    v12 = ap_ld_u16((char *)G + ((v13 & 15) * 8 + 6));
  } else {
    v2 = ap_vmul_vu32(v22, v14);
  }
  v21 = ap_vmul_rep_vu8(v22, v1);
  v17 = ap_nor_i64(v22, v15);
  v15 = ap_vcast_vi8_from_vu8(v2);
  v8 = ap_addi_i16(v18, 65535);
  v21 = ap_dot_acc_vu32(v12, v13, v21);
  v7 = ap_dot_vi8(v15, v0);
  v18 = ap_vadd_vu16(v23, v12);
  v8 = ap_vcast_vi32_from_vu32(v18);
  if ((v19 & 15) != 0) { v13 = ap_add_i64(v23, v3); } else { v11 = ap_xor_i64(v6, v6); }
  v7 = ap_nand_i4(v1, v23);
  if ((v1 & 15) == 0) { v15 = ap_add_i64(v13, v1); } else { v3 = ap_xor_i64(v7, v13); }
  v17 = ap_dot_acc_vu32(v21, v0, v22);
  v21 = ap_ld_u8((char *)G + ((v0 & 7) * 8 + 4));
  v3 = ap_and_u4(v17, v15);
  v14 = ap_shl_u8(v14, (v6) & 7);
  v22 = ap_xnor_u64(v23, v7);
  for (int i61 = 0; i61 < nloop; i61++) {
    ap_st_i32((char *)G + ((v6 & 7) * 8 + 0), v3);
    v3 = ap_mul_i8(v5, v23);
    v5 = v16 ^ ap_set(3, 39025);
    v5 = ap_cmov_eq_u4(v23, v3, v0);
  }
  v9 = ap_and_i4(v0, v3);
  v12 = ap_shr_u8(v4, (v15) & 7);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
