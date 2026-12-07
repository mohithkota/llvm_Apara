#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[20]; int nloop = 21, nlim = 14;
static const long long INIT[32] = {(long long)0x253357a67a71c485ULL,(long long)0xd74e0a37177de88eULL,40,(long long)0xee2cc3abe6fb99bbULL,105,(long long)0xcda800bed3522345ULL,(long long)0x22a1e2c1d4bc230fULL,(long long)0x1699b6a7f2c019a8ULL,192,(long long)0xe67c4ba034ddcb1ULL,(long long)0x9188c1d024097ceaULL,-22,205,(long long)0x8d4e0ce894784ccfULL,-271,167,(long long)0xc57bd76f08d6251bULL,(long long)0xc6c8720232e60a26ULL,(long long)0x1e6acd6149f46115ULL,(long long)0xf603f9d4455fc2e0ULL,212,0,-226,-173,(long long)0x9355af26f6736d27ULL,-25,(long long)0x11cf35f110f5d8c4ULL,(long long)0x5af33c17c7e8e447ULL,135,-272,(long long)0xfb1836fa2dcd6576ULL,(long long)0xbbdb6088d41c22e2ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_nor_u8(v2, v1);
  v3 = ap_add_i8(v3, v0);
  v2 = ap_xor_i64(v0, v3);
  v0 = ap_nor_i16(v0, v3);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v8 = ap_vreduce_max_vi32(v13);
  for (int i1 = 0; i1 < nloop; i1++) {
    v0 = ap_add_u64(v8, v0);
    v5 = ap_abs_vi8(v12);
    v8 = ap_mul_u32(v5, v9);
    v4 = (ap_word)((unsigned long long)(v15) * (unsigned long long)(v9) + 1ULL);
    v14 = ap_slice(v14, 9, 2);
    v2 = ap_shr_u16(v2, (v12) & 7);
  }
  v2 = ap_vmul_vu16(v2, v13);
  v6 = ap_slice(v6, 50, 7);
  v6 = ap_shl_u16(v12, (v4) & 7);
  for (int i10 = 0; i10 < 33; i10++) {
    v11 = ap_dot_vi32(v8, v1);
    q2 = ap_ld_u128((char *)G + (v6 & 3) * 16);
    v3 = (ap_word)((unsigned long long)(v5) * (unsigned long long)(v13) + 100ULL);
    v9 = ap_ld_i64((char *)G + ((v14 & 3) * 8 + 0));
    v6 = ap_vsub_vi8(v3, v9);
    v14 = ap_nor_i64(v8, v13);
    v1 = ap_vreduce_min_vu16(v6);
    v15 = ap_abs_vi4(v10);
    v7 = v12 ^ ap_set(6, 40661);
    v2 = ap_pack_64_32(v15, v1);
    ;
  }
  for (int i20 = 0; i20 < 8; i20++) {
    v11 = ap_vadd_vu8(v10, v2);
    v11 = ap_div_i16(v11, ((v13) & 7) | 1);
    q3[1] = v13; v10 = ap_xor_i64(q3[0], v13);
    v0 = ap_mul_u16(v5, v9);
  }
  v11 = ap_nand_i4(v1, v10);
  { long long ix = 124; for (int j = 0; j < 15; j++) { v5 = ap_mul_i64(v13, ap_ldpi_i32((char *)G, &ix, -2)); v8 = ap_add_i32(v0, j); } }
  v14 = ap_ld_be64((char *)G + (((v14 & 7) * 8) + 0));
  { long long ix = 0; for (int j = 0; j < 10; j++) { v13 = ap_mul_i64(v9, ap_ldpi_u32((char *)G, &ix, 3)); v3 = ap_xor_i64(v5, j); } }
  v0 = ap_vreduce_add_vu32(v5);
  for (int i29 = 0; i29 < 33; i29++) {
    v7 = ap_addi_i16(v10, 1);
    v9 = ap_addi_i4(v12, 100);
    v6 = ap_vsub_rep_vi32(v12, v4);
    v7 = ap_vreduce_mul_vi32(v0);
    v6 = ap_nor_i64(v8, v6);
    v5 = ap_slice(v15, 54, 46);
  }
  for (int i35 = 0; i35 < nloop; i35++) {
    v6 = ap_div_i64(v6, ((v10) & 7) | 1);
    v10 = ap_shr_u64(v14, (v13) & 7);
    v10 = ap_dot_vu16(v10, v13);
    v12 = (ap_word)((unsigned long long)(v7) * (unsigned long long)(v9) + 128ULL);
    v14 = ap_div_u16(v7, ((v5) & 7) | 1);
    v3 = ap_div_u16(v2, ((v12) & 7) | 1);
    if ((v15 & 7) != 1) { v6 = ap_add_i64(v14, v3); } else { v12 = ap_xor_i64(v11, v13); }
    v14 = ap_nor_i64(v0, v4);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15;
  OUT[16] = q0[0] ^ q1[1]; OUT[17] = q2[0] ^ (q3[1] >> 3); return 0; }
