#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[28]; int nloop = 40, nlim = 23;
static const long long INIT[40] = {(long long)0x1769cf2b4b0fc6b9ULL,-300,(long long)0x7ba966a7b695ae37ULL,171,135,(long long)0x9a8016af5666ddf6ULL,23,-131,257,-137,(long long)0x98e0617799cad667ULL,(long long)0x8dbd67b951f2a4caULL,(long long)0xa6909c431514f19dULL,-191,70,-94,167,(long long)0x33ddefb1286fca5bULL,(long long)0xe8d28a4efc54101aULL,(long long)0x43170bc1d23beab1ULL,32,82,(long long)0x5bdf8bfd99ecf710ULL,(long long)0x9bf3c2c004da7e6ULL,(long long)0xfd2fdbc4b3e8c421ULL,(long long)0x2244b3536a587675ULL,-95,-109,(long long)0x6a17c70db16e9e66ULL,(long long)0x4001fa4353267c5eULL,132,(long long)0xa3f309a63022fc64ULL,-208,(long long)0x25b27af379bb8725ULL,(long long)0xa35ad5c9e80b19a0ULL,-233,(long long)0xb16edd786109f74cULL,(long long)0x7e2b709b5cb656eaULL,113,-97};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_add_i64(v2, v0);
  v2 = ap_and_i16(v2, v2);
  v2 = ap_nand_u32(v1, v2);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_xnor_u64(v2, v1);
  v2 = ap_or_i32(v3, v1);
  v3 = ap_nor_u4(v2, v1);
  v0 = ap_and_u64(v3, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < nloop; i0++) {
    v15 = (ap_word)((unsigned long long)(v13) * (unsigned long long)(v3) + 128ULL);
    v23 = ap_xnor_u8(v3, v7);
    v17 = (ap_word)((unsigned long long)(v22) * (unsigned long long)(v0) + 127ULL);
    v16 = (ap_word)((unsigned long long)(v21) * (unsigned long long)(v14) + 305419896ULL);
    v15 = ap_div_i32(v0, ((v19) & 7) | 1);
    v20 = (ap_word)((unsigned long long)(v18) * (unsigned long long)(v8) + 100ULL);
    v14 = ap_xor_u64(v10, v4);
  }
  v7 = ap_cmov_eq_i16(v17, v11, v20);
  v17 = (ap_word)((unsigned long long)(v19) * (unsigned long long)(v19) + 32767ULL);
  v3 = ap_vreduce_max_vu32(v8);
  v1 = ap_or_i16(v2, v15);
  for (int i11 = 0; i11 < nloop; i11++) {
    v17 = ap_ld_u8((char *)G + ((v3 & 15) * 8 + 0));
    v12 = (ap_word)((unsigned long long)(v18) * (unsigned long long)(v3) + 100ULL);
    v8 = ap_xnor_i16(v6, v19);
    v13 = ap_vreduce_add_vu32(v6);
  }
  { long long ix = 0; for (int j = 0; j < 16; j++) { v12 = ap_mul_i64(v8, ap_ldpi_i16((char *)G, &ix, 2)); v16 = ap_xor_i64(v7, j); } }
  v17 = (ap_word)((unsigned long long)(v2) * (unsigned long long)(v1) + 100ULL);
  for (int i17 = 0; i17 < nloop; i17++) {
    v1 = ap_cmov_gt_i64(v4, v4, v18);
    { ap_u256 w = ap_ld_u256((char *)G + (v12 & 1) * 32); w[2] = v1; ap_st_u256((char *)G + (v11 & 1) * 32, w); v14 = ap_pack_64_16(w); }
    v4 = ap_cmov_lt_u16(v18, v9, v15);
    v12 = ap_vreduce_add_vi8(v0);
    v6 = ap_nand_i16(v19, v6);
  }
  v11 = ap_addi_u16(v8, 0);
  v12 = (ap_word)((unsigned long long)(v9) * (unsigned long long)(v10) + 100ULL);
  v10 = (ap_word)((unsigned long long)(v11) * (unsigned long long)(v20) + 127ULL);
  v1 = (ap_word)((unsigned long long)(v2) * (unsigned long long)(v8) + 127ULL);
  v1 = ap_div_u4(v13, ((v21) & 7) | 1);
  v23 = ap_cmov_ne_i8(v15, v19, v9);
  v0 = ap_or_u64(v16, v20);
  v21 = ap_shr_u32(v1, (v0) & 7);
  { long long ix = 0; for (int j = 0; j < 8; j++) { v1 = ap_sub_i64(v14, ap_ldpi_u32((char *)G, &ix, 2)); v17 = ap_xor_i64(v1, j); } }
  v13 = (ap_word)((unsigned long long)(v14) * (unsigned long long)(v20) + 127ULL);
  v23 = ap_shr_u16(v9, (v2) & 7);
  for (int i33 = 0; i33 < nloop; i33++) {
    v7 = ap_vreduce_min_vu4(v16);
    v3 = (ap_word)((unsigned long long)(v2) * (unsigned long long)(v18) + 65535ULL);
    v11 = (ap_word)((unsigned long long)(v3) * (unsigned long long)(v4) + 65535ULL);
    v20 = (ap_word)((unsigned long long)(v17) * (unsigned long long)(v10) + 100ULL);
    v15 = ap_cmov_ne_u32(v2, v14, v12);
    v22 = ap_cmov_ge_i4(v12, v1, v2);
  }
  v5 = ap_vmul_vu16(v18, v12);
  v16 = (ap_word)((unsigned long long)(v14) * (unsigned long long)(v16) + 255ULL);
  v11 = ap_div_u8(v15, ((v3) & 7) | 1);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
