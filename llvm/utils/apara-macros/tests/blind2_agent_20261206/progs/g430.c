#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[34]; int nloop = 17, nlim = 1;
static const long long INIT[46] = {(long long)0x74a977a1369770c1ULL,(long long)0xe95bc3ead17b8ec7ULL,-107,(long long)0xe87af9f8f377d61fULL,(long long)0x67af641afe660b33ULL,(long long)0x3603b0f62412e493ULL,(long long)0xd095591754c800b8ULL,142,(long long)0x2b2f06ef2c1dd619ULL,(long long)0xde5a71ea9e73cb5fULL,(long long)0x708feeda2916933fULL,-239,(long long)0xa8cc3e8307a4c086ULL,26,-164,-9,(long long)0xc6c11778e720d1a4ULL,(long long)0xff960cfd962f6188ULL,176,-272,(long long)0x7cf089ad87c75ef7ULL,-213,(long long)0x85962404eb16f67dULL,(long long)0xb8e5b17e0ef9806cULL,51,-63,(long long)0x409a7df4a05778bfULL,(long long)0x797b81f84bf57719ULL,267,80,(long long)0x4b45684202647135ULL,(long long)0x9a7ef6c826045da8ULL,(long long)0x14e8ef1c26d4737aULL,-140,-178,(long long)0xe22deea1a4fe0bf7ULL,(long long)0x2a3128185ca500ceULL,149,(long long)0x63c06d1a6fabe72dULL,(long long)0xaacafa06ad75652eULL,(long long)0x253b8363caf2a621ULL,(long long)0xa76da589762513b5ULL,85,(long long)0xb14d234b42185715ULL,(long long)0x1bdb94fe46f66ff7ULL,(long long)0xd4aebf0abeda598dULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_mul_i16(v1, v2);
  v2 = ap_sub_i4(v1, v0);
  v2 = ap_mul_i8(v0, v0);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_sub_i16(v0, v3);
  v3 = ap_add_i8(v2, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < 12; i0++) {
    v11 = ap_cmov_ne_i8(v29, v19, v2);
    v6 = (ap_word)((unsigned long long)(v12) * (unsigned long long)(v18) + 305419896ULL);
    v1 = ap_vadd_vu32(v9, v24);
    v5 = ap_or_u8(v17, v17);
    v21 = (ap_word)((unsigned long long)(v2) * (unsigned long long)(v22) + 100ULL);
    q1 = ap_ld_u128((char *)G + (v22 & 3) * 16);
    v19 = ap_nand_u64(v21, v21);
    v28 = ap_vmul_vu32(v0, v9);
  }
  v25 = ap_vmul_rep_vi8(v8, v16);
  v8 = ap_cmov_ne_i4(v7, v17, v4);
  v16 = ap_vsub_vu16(v27, v20);
  v8 = ap_vreduce_max_vu16(v21);
  v2 = ap_cmov_eq_u8(v20, v25, v11);
  for (int i13 = 0; i13 < 16; i13++) {
    v11 = ap_vsub_vi8(v15, v17);
    v21 = ap_vreduce_max_vu8(v5);
    v5 = (ap_word)((unsigned long long)(v15) * (unsigned long long)(v23) + 65535ULL);
    v7 = ap_vsub_vu16(v11, v12);
    v4 = ap_cmov_ne_u16(v23, v20, v17);
    v21 = ap_abs_vu4(v17);
    v8 = ap_dot_vi4(v22, v0);
    v2 = ap_cmov_eq_i32(v27, v20, v8);
    ;
  }
  { long long ix = 126; for (int j = 0; j < 10; j++) { v21 = ap_xor_i64(v20, ap_ldpi_i16((char *)G, &ix, -1)); v3 = ap_xor_i64(v25, j); } }
  { ap_u256 w = ap_ld_u256((char *)G + (v21 & 1) * 32); w[1] = v9; ap_st_u256((char *)G + (v9 & 1) * 32, w); v13 = ap_pack_64_16(w); }
  v28 = ap_cmov_ne_u4(v15, v5, v8);
  for (int i24 = 0; i24 < 8; i24++) {
    v8 = ap_vcast_vi8_from_vu8(v17);
    v9 = ap_vadd_vu16(v10, v0);
    v16 = ap_div_i8(v2, ((v25) & 7) | 1);
    v9 = (ap_word)((unsigned long long)(v18) * (unsigned long long)(v22) + 32768ULL);
    v22 = ap_ld_be32(H + ((v28 & 7) * 4));
    v17 = ap_cmov_le_u4(v18, v14, v20);
    v18 = ap_sub_i16(v24, v1);
    v7 = ap_cmov_ne_i64(v21, v23, v24);
    ;
  }
  ap_st_u128((char *)G + (v1 & 3) * 16, q1);
  { long long ix = 126; for (int j = 0; j < 5; j++) { v27 = ap_xor_i64(v0, ap_ldpi_i16((char *)G, &ix, -3)); v7 = ap_add_i32(v16, j); } }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
