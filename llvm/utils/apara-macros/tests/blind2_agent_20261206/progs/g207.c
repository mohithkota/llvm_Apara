#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[34]; int nloop = 23, nlim = 10;
static const long long INIT[46] = {(long long)0x58bba895f3cc61e0ULL,(long long)0xd94204357c3a652aULL,(long long)0x5dfc38e7508645b0ULL,(long long)0x5313795210d1fdb0ULL,(long long)0x33c064d675e65d40ULL,(long long)0x30dd26e6d21031dcULL,(long long)0x1af5ddf0d6f1bc8dULL,(long long)0xc9ef37fc828fce0bULL,(long long)0x57ce44ad19f17fcaULL,-40,(long long)0x2087286fc170e751ULL,(long long)0x5d5572470ed09e49ULL,(long long)0xa12374015e7f7d03ULL,(long long)0x5d7b18a3b7a1ca3eULL,(long long)0x5e878499e3bdcc53ULL,-87,-67,224,-10,(long long)0x500dd6ba95d5caefULL,(long long)0x7fa94a4087677d89ULL,(long long)0xe794ccbba4784f0bULL,(long long)0x47e35af1961e9a8aULL,61,(long long)0xfb18900b511fdbd4ULL,(long long)0x7df5a971151e5494ULL,142,264,(long long)0xddb4c0f2a0cd2003ULL,-9,(long long)0x679feb2a05f74704ULL,(long long)0xa45f311b4c7179a1ULL,(long long)0xe19af22f6461e976ULL,(long long)0x532d8eb6a4fc182bULL,(long long)0xb13a6d012cd838f4ULL,145,(long long)0x3505f6404c262a07ULL,(long long)0x8254cb157948e92bULL,(long long)0x269545ecde5fc7b8ULL,(long long)0x68b5a09064040bb7ULL,(long long)0x3b4b8fdd1d8fe9fdULL,(long long)0xd7d923a6f9f5e254ULL,37,(long long)0x291da513130597aULL,-180,(long long)0x2c4ef532af38e1bfULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_xnor_i16(v1, v1);
  v2 = ap_mul_i4(v0, v2);
  v1 = ap_nor_i8(v0, v0);
  v3 = ap_mul_u4(v1, v1);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_nand_i64(v1, v3);
  v3 = ap_xor_u32(v3, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  { long long ix = 126; for (int j = 0; j < 18; j++) { v7 = ap_add_i64(v0, ap_ldpi_u16((char *)G, &ix, -2)); v3 = ap_xor_i64(v3, j); } }
  { long long ix = 0; for (int j = 0; j < 8; j++) { v27 = ap_add_i64(v9, ap_ldpi_i8((char *)G, &ix, 3)); v18 = ap_add_i32(v16, j); } }
  { long long ix = 0; for (int j = 0; j < 15; j++) { v29 = ap_sub_i64(v28, ap_ldpi_u32((char *)G, &ix, 2)); v0 = ap_add_i32(v22, j); } }
  v23 = ap_mul_u8(v25, v13);
  v24 = ap_slice(v8, 56, 41);
  v17 = ap_ld_u64((char *)G + ((v6 & 15) * 8 + 0));
  v27 = ap_ld_i32((char *)G + ((v5 & 7) * 8 + 4));
  for (int i7 = 0; i7 < 16; i7++) {
    v18 = ap_nor_u16(v4, v15);
    q2 = ap_ld_u128((char *)G + (v8 & 3) * 16);
    v27 = ap_nand_i16(v16, v2);
    v11 = ap_cmov_ne_i64(v29, v28, v3);
    if ((v27 & 1) != 0) { v25 = ap_add_i64(v15, v19); } else { v10 = ap_xor_i64(v11, v17); }
    v11 = ap_vadd_vi8(v12, v7);
    v11 = v17 ^ ap_set(1, 40430);
    v19 = ap_add_i64(v4, v14);
    v26 = ap_vcast_vi16_from_vu16(v11);
    v25 = ap_xnor_u16(v23, v4);
    ;
  }
  ap_st_u128((char *)G + (v17 & 3) * 16, q0);
  v17 = (ap_word)((unsigned long long)(v20) * (unsigned long long)(v11) + 128ULL);
  v7 = ap_addi_u16(v9, -100);
  v22 = ap_ld_be64((char *)G + (((v27 & 7) * 8) + 0));
  v24 = ap_and_i16(v12, v28);
  v8 = ap_vreduce_max_vu16(v13);
  v22 = ap_dot_acc_vu32(v28, v22, v12);
  v10 = ap_and_i64(v24, v1);
  if ((v10 & 1) == 1) { v21 = ap_add_i64(v2, v26); } else { v9 = ap_xor_i64(v12, v5); }
  v24 = ap_cmov_ne_i32(v25, v8, v0);
  v17 = ap_xnor_i32(v9, v7);
  v23 = ap_div_i8(v21, ((v14) & 7) | 1);
  v12 = ap_nor_i32(v5, v15);
  v10 = ap_xor_u4(v8, v28);
  for (int i31 = 0; i31 < nloop; i31++) {
    v22 = ap_xor_i64(v3, v16);
    v2 = ap_ld_u16((char *)G + ((v13 & 15) * 8 + 0));
    v6 = ap_abs_vi32(v5);
    v8 = (ap_word)((unsigned long long)(v9) * (unsigned long long)(v26) + 65535ULL);
    v5 = ap_cmov_lt_u4(v3, v20, v18);
    ;
  }
  v20 = ap_vsub_vu32(v11, v24);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
