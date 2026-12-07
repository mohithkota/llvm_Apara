#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[40]; int nloop = 17, nlim = 8;
static const long long INIT[52] = {70,-217,232,(long long)0x443f317a76b77fe8ULL,-290,(long long)0x4ad5c34071c55499ULL,130,(long long)0xa5ff35c556f28dfbULL,29,(long long)0xf312e474346e09c2ULL,(long long)0x7cddefd11ea4a6afULL,292,-286,(long long)0x658e7aa14b3b01f6ULL,34,(long long)0x950e9f8f7e13f723ULL,(long long)0xc7e4f14544edf295ULL,(long long)0x7884ce60376a3b9eULL,(long long)0x9ddb75bfce5538ecULL,(long long)0x6ddf057efb8fadf5ULL,(long long)0xefc52f98a21c8d3cULL,-245,(long long)0xde56d9709f7cb397ULL,(long long)0x95c7ab8b2e669555ULL,(long long)0x7aadbdb157f3930dULL,(long long)0xc2dc2f3ec5144eb6ULL,(long long)0x9b76d4cb9f855f8dULL,-9,-295,(long long)0xb325f23198ae20feULL,-164,(long long)0x706aaedff886fa8ULL,63,(long long)0x2087dac529475850ULL,247,-140,(long long)0x31a8dd17f8d15f5eULL,-13,-30,(long long)0xb31c5937cd076578ULL,228,-102,(long long)0x94171d54539bfb2ULL,(long long)0x3e7a1857e1a9ca7aULL,(long long)0xbabb866956a7e020ULL,(long long)0x7ea4c0b09b764369ULL,(long long)0xadb32c7f1de2bb11ULL,(long long)0x483ec63d7ff7a12eULL,(long long)0xd38786898add199cULL,(long long)0xea9503b7195beb39ULL,(long long)0xd07f92cc8b9e882cULL,(long long)0x9e174413c784034ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_xor_i8(v1, v2);
  v0 = ap_nand_i64(v2, v1);
  v3 = ap_add_u4(v3, v2);
  v1 = ap_nor_i32(v2, v1);
  v3 = ap_nand_i8(v2, v2);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_add_i8(v3, v3);
  v1 = ap_xor_i8(v0, v2);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29], v30 = INIT[30], v31 = INIT[31], v32 = INIT[32], v33 = INIT[33], v34 = INIT[34], v35 = INIT[35];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  { long long ix = 120; for (int j = 0; j < 15; j++) { v35 = ap_sub_i64(v11, ap_ldpi_i64((char *)G, &ix, -1)); v32 = ap_add_i32(v0, j); } }
  v27 = ap_vsub_vi16(v11, v30);
  v32 = ap_nor_u8(v34, v0);
  v20 = ap_vsub_vu8(v0, v34);
  v29 = (ap_word)((unsigned long long)(v22) * (unsigned long long)(v17) + 5ULL);
  v11 = ap_add_u8(v1, v31);
  for (int i6 = 0; i6 < nloop; i6++) {
    v35 = (ap_word)((unsigned long long)(v29) * (unsigned long long)(v10) + 128ULL);
    v11 = ap_mul_u64(v21, v25);
    v12 = ap_div_u64(v23, ((v34) & 7) | 1);
    v6 = ap_cmov_le_i64(v0, v18, v21);
    v10 = (ap_word)((unsigned long long)(v28) * (unsigned long long)(v18) + 32767ULL);
    v26 = ap_shr_i64(v27, (v7) & 7);
  }
  for (int i12 = 0; i12 < 8; i12++) {
    v24 = ap_abs_vi32(v30);
    v7 = ap_ld_be32((char *)G + (((v19 & 7) * 8) + 0));
    v21 = ap_mul_i16(v1, v5);
    v31 = ap_shr_i8(v28, (v2) & 7);
    ap_st_u128((char *)G + (v31 & 3) * 16, q2);
    v8 = ap_addi_u16(v4, -1);
    v30 = ap_vreduce_add_vu8(v30);
    v6 = (ap_word)((unsigned long long)(v22) * (unsigned long long)(v35) + 305419896ULL);
    v2 = ap_nand_u32(v7, v28);
    v23 = (ap_word)((unsigned long long)(v30) * (unsigned long long)(v13) + 1ULL);
  }
  v32 = ap_vadd_rep_vi8(v29, v26);
  v20 = ap_and_i4(v1, v14);
  v9 = (ap_word)((unsigned long long)(v12) * (unsigned long long)(v0) + 305419896ULL);
  v24 = (ap_word)((unsigned long long)(v23) * (unsigned long long)(v15) + 305419896ULL);
  v2 = (ap_word)((unsigned long long)(v2) * (unsigned long long)(v26) + 1ULL);
  v14 = ap_vreduce_max_vi8(v14);
  v6 = (ap_word)((unsigned long long)(v35) * (unsigned long long)(v5) + 1ULL);
  for (int i29 = 0; i29 < 16; i29++) {
    v1 = (ap_word)((unsigned long long)(v14) * (unsigned long long)(v1) + 305419896ULL);
    v34 = ap_xor_u64(v35, v7);
    v23 = ap_vreduce_max_vu4(v6);
    v29 = ap_ld_be32((char *)G + (((v17 & 7) * 8) + 0));
    v12 = ap_cmov_gt_u4(v30, v31, v23);
  }
  v5 = (ap_word)((unsigned long long)(v10) * (unsigned long long)(v11) + 5ULL);
  v21 = ap_cmov_le_i32(v6, v26, v7);
  v33 = ap_addi_i8(v33, -32768);
  v9 = v23 ^ ap_set(6, 15302);
  v3 = ap_xnor_u16(v18, v9);
  v22 = ap_vreduce_add_vu32(v27);
  for (int i40 = 0; i40 < 16; i40++) {
    ap_st_i8((char *)G + ((v0 & 3) * 8 + 4), v19);
    v29 = ap_cmov_ne_u32(v6, v10, v10);
    v29 = ap_cmov_lt_u32(v32, v3, v7);
    v15 = ap_nand_u4(v4, v22);
    v8 = ap_vreduce_add_vi16(v13);
    v2 = ap_cmov_le_u4(v6, v31, v7);
  }
  v13 = (ap_word)((unsigned long long)(v6) * (unsigned long long)(v17) + 305419896ULL);
  v31 = ap_mul_u8(v19, v12);
  v27 = (ap_word)((unsigned long long)(v25) * (unsigned long long)(v14) + 305419896ULL);
  for (int i49 = 0; i49 < nlim; i49++) {
    v25 = ap_sub_i8(v31, v33);
    v27 = ap_cmov_gt_u32(v31, v34, v30);
    v26 = ap_addi_i4(v20, 128);
    v14 = (ap_word)((unsigned long long)(v26) * (unsigned long long)(v13) + 65535ULL);
    v22 = ap_xnor_u8(v35, v6);
    v13 = ap_pack_64_32(v9, v3);
    v14 = ap_slice(v10, 3, 2);
  }
  v32 = (ap_word)((unsigned long long)(v2) * (unsigned long long)(v26) + 255ULL);
  v4 = (ap_word)((unsigned long long)(v22) * (unsigned long long)(v30) + 305419896ULL);
  { long long ix = 127; for (int j = 0; j < 4; j++) { v0 = ap_mul_i64(v7, ap_ldpi_u8((char *)G, &ix, -1)); v26 = ap_add_i32(v2, j); } }
  for (int i59 = 0; i59 < nlim; i59++) {
    v26 = (ap_word)((unsigned long long)(v29) * (unsigned long long)(v7) + 100ULL);
    v32 = ap_cmov_eq_u4(v3, v0, v18);
    v32 = (ap_word)((unsigned long long)(v16) * (unsigned long long)(v5) + 32768ULL);
    v24 = (ap_word)((unsigned long long)(v10) * (unsigned long long)(v16) + 305419896ULL);
    v27 = ap_vreduce_add_vi16(v14);
    v24 = (ap_word)((unsigned long long)(v28) * (unsigned long long)(v16) + 128ULL);
    v21 = ap_cmov_ge_i4(v4, v19, v13);
    v11 = ap_shl_i16(v35, (v27) & 7);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29; OUT[30] = v30; OUT[31] = v31; OUT[32] = v32; OUT[33] = v33; OUT[34] = v34; OUT[35] = v35;
  OUT[36] = q0[0] ^ q1[1]; OUT[37] = q2[0] ^ (q3[1] >> 3); return 0; }
