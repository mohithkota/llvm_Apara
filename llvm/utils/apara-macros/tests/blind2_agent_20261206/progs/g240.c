#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[34]; int nloop = 11, nlim = 20;
static const long long INIT[46] = {(long long)0x86ffed1fc2c43730ULL,28,(long long)0x3fa897b01cc5e966ULL,(long long)0x77e796f25fffb7f0ULL,(long long)0x8b307d9aa83964e7ULL,-133,-45,(long long)0xceeb85af8e872779ULL,-299,(long long)0xa1eaff8383840070ULL,(long long)0xed7d6ddad9bee6d4ULL,67,10,(long long)0xabb2d3de7f30e9e9ULL,(long long)0x2a3a0d4d8914c9d4ULL,(long long)0xe37d56e308517c1cULL,(long long)0x9577669b307773c3ULL,-273,(long long)0x522815c145570ecULL,198,(long long)0x2aff998b5ed0f916ULL,(long long)0x1b25c56e6d90063bULL,(long long)0x4bd2b558d73ea08bULL,(long long)0x6a2b9bcc76b5759eULL,(long long)0xc1b35582d9acb04bULL,250,(long long)0xbd29bbde8ac4d794ULL,-14,(long long)0xe76a9debbbacf4aaULL,(long long)0xb592dd19e432fe1cULL,(long long)0x4ca65ea66e229f49ULL,281,(long long)0xa92185368bd9995dULL,(long long)0xd23a694d169c2e2aULL,(long long)0x1aa6c80c3ff674c4ULL,(long long)0x1b193169b6460742ULL,2,(long long)0x99f3def5918d50caULL,(long long)0xf39d9370179ba278ULL,(long long)0x64c422e25cfb9282ULL,(long long)0xf02799f7d109c753ULL,19,(long long)0x7dde8b3abb6dd7f1ULL,-14,(long long)0xd196f2daf7a3b5ULL,-73};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v15 = ap_cmov_lt_u8(v24, v19, v9);
  for (int i1 = 0; i1 < 8; i1++) {
    v22 = ap_mul_u32(v24, v1);
    v17 = ap_ld_u16((char *)G + ((v20 & 7) * 8 + 0));
    v18 = ap_pack_64_32(v10, v25);
    v10 = ap_add_i32(v22, v17);
    ap_st_u8(H + ((v3 & 7) * 4 / 1) * 1, v21);
    v16 = ap_dot_acc_vu32(v20, v10, v11);
    ;
  }
  v3 = ap_vadd_vi16(v5, v10);
  v25 = ap_shl_i4(v15, (v4) & 7);
  v11 = ap_slice(v26, 46, 33);
  v11 = ap_nor_u32(v20, v26);
  v1 = ap_mul_u8(v27, v15);
  v22 = ap_slice(v12, 39, 39);
  v18 = ap_mul_u4(v7, v16);
  v28 = ap_div_i4(v13, ((v26) & 7) | 1);
  v27 = ap_addi_i32(v2, -32768);
  v25 = ap_xnor_i4(v2, v25);
  for (int i17 = 0; i17 < nloop; i17++) {
    v8 = ap_dot_acc_vu16(v11, v19, v6);
    { ap_u256 w = ap_ld_u256((char *)G + (v0 & 1) * 32); w[3] = v12; ap_st_u256((char *)G + (v0 & 1) * 32, w); v8 = ap_pack_64_16(w); }
    { long long ix = 56; v23 = ap_xor_i64(v5, ap_ldpi_i16((char *)G, &ix, 1)); v12 = ap_add_i64(v8, ix); }
    v24 = ap_xnor_u64(v12, v9);
    v28 = ap_abs_vi4(v16);
    v7 = ap_div_i64(v19, ((v18) & 7) | 1);
    ;
  }
  v11 = ap_shl_i64(v24, (v11) & 7);
  for (int i24 = 0; i24 < nlim; i24++) {
    v19 = ap_ld_u16((char *)G + ((v23 & 7) * 8 + 2));
    v20 = ap_vcast_vu16_from_vi16(v9);
    v11 = ap_addi_u4(v22, 100);
    v10 = ap_shr_i16(v14, (v8) & 7);
    v21 = ap_vcast_vi16_from_vu16(v3);
    ap_st_i16((char *)G + ((v6 & 7) * 8 + 6), v11);
    q1 = ap_ld_u128((char *)G + (v21 & 3) * 16);
    v27 = ap_and_u32(v0, v0);
  }
  v16 = ap_dot_acc_vi4(v0, v24, v7);
  v26 = ap_shl_i8(v10, (v25) & 7);
  q1 = ap_ld_u128((char *)G + (v15 & 3) * 16);
  { long long ix = 72; v19 = ap_xor_i64(v18, ap_ldpi_i16((char *)G, &ix, -1)); v13 = ap_add_i64(v15, ix); }
  for (int i36 = 0; i36 < nloop; i36++) {
    v29 = ap_and_i64(v5, v26);
    v6 = ap_vadd_rep_vu8(v12, v29);
    v22 = ap_shr_i32(v17, (v29) & 7);
    v15 = ap_vmul_vu32(v18, v9);
    v25 = (ap_word)((unsigned long long)(v8) * (unsigned long long)(v17) + 1ULL);
    v5 = ap_vreduce_add_vu16(v8);
    v9 = ap_ld_i16((char *)G + ((v29 & 15) * 8 + 0));
    v1 = ap_slice(v20, 58, 11);
    v23 = ap_and_i4(v13, v28);
    if ((v16 & 1) != 0) { v8 = ap_add_i64(v20, v15); } else { v14 = ap_xor_i64(v4, v22); }
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
