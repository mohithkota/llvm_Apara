#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[34]; int nloop = 19, nlim = 15;
static const long long INIT[46] = {-238,219,133,-290,(long long)0xffd151221606882eULL,71,(long long)0x1efe29bc43215560ULL,203,-211,(long long)0xda858535ac483d6aULL,(long long)0x5fcf379b87beb4f7ULL,(long long)0x39fdbff6468664b3ULL,147,(long long)0x9df497f93d5e9b3fULL,-68,(long long)0x8a352a5c5f3af9b3ULL,104,-193,208,(long long)0x28645b9173dcb5d0ULL,(long long)0x337108bcc6dfb1c7ULL,(long long)0x30cdbe23f04d8478ULL,(long long)0xcecfa4f824781df0ULL,47,-248,(long long)0xc6c0483540dece65ULL,17,-245,(long long)0x811613c9987e8a66ULL,(long long)0xbd62a848d75eefc5ULL,(long long)0x85c59094b3dd9706ULL,235,-174,(long long)0xdf7f742f42b082d7ULL,(long long)0xe4fbd195c9d488e7ULL,-205,(long long)0xac33197297e45ba9ULL,(long long)0xbd619fe18e73b004ULL,(long long)0xc70616b3370d5207ULL,-210,(long long)0xc7ed13bee2e29d73ULL,-177,(long long)0xc0c9e39a54cde018ULL,(long long)0x9641891c63a8ec2ULL,(long long)0x1625d1483f57b543ULL,285};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_and_i32(v3, v0);
  v0 = ap_sub_i32(v0, v3);
  v1 = ap_and_u16(v3, v1);
  v3 = ap_nand_u32(v1, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  ap_st_u8((char *)G + ((v2 & 15) * 8 + 2), v9);
  for (int i1 = 0; i1 < nloop; i1++) {
    v17 = ap_dot_acc_vi32(v22, v7, v22);
    { int c = 0; while (c < 6 && ap_and_u8(v16, v21) != 0) { v19 = ap_shr_u8(v23, 1); v26 = ap_add_i64(v24, c); c++; } }
    v4 = ap_nand_i8(v23, v10);
    v22 = ap_nor_u16(v9, v27);
    v24 = h0(v14, v2);
    v25 = ap_and_i32(v17, v1);
  }
  v13 = ap_vreduce_min_vi8(v0);
  v26 = ap_vreduce_max_vi32(v8);
  q1 = ap_ld_u128((char *)G + (v19 & 3) * 16);
  { long long ix = 0; for (int j = 0; j < 21; j++) { v17 = ap_sub_i64(v16, ap_ldpi_u16((char *)G, &ix, 1)); v6 = ap_add_i32(v4, j); } }
  v20 = ap_vadd_vi32(v29, v29);
  v29 = ap_slice(v20, 2, 0);
  for (int i13 = 0; i13 < nloop; i13++) {
    v10 = ap_dot_vu4(v2, v26);
    v16 = (ap_word)((unsigned long long)(v27) * (unsigned long long)(v24) + 65535ULL);
    v14 = ap_xnor_u8(v17, v16);
    v26 = ap_cmov_lt_i64(v18, v28, v16);
    v27 = ap_shl_i32(v10, (v1) & 7);
    v17 = (ap_word)((unsigned long long)(v3) * (unsigned long long)(v8) + 128ULL);
    v29 = ap_cmov_ne_i4(v24, v5, v26);
  }
  for (int i20 = 0; i20 < nlim; i20++) {
    v2 = ap_and_i16(v6, v11);
    v8 = ap_xnor_i4(v8, v4);
    if ((v21 & 1) != 0) { v6 = ap_add_i64(v27, v4); } else { v6 = ap_xor_i64(v5, v27); }
    v6 = ap_div_u64(v19, ((v5) & 7) | 1);
    v4 = ap_addi_i16(v24, 100);
    v2 = ap_slice(v20, 11, 6);
    v10 = ap_nor_i64(v17, v16);
    v10 = (ap_word)((unsigned long long)(v29) * (unsigned long long)(v11) + 100ULL);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
