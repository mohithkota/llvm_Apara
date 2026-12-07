#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[28]; int nloop = 33, nlim = 16;
static const long long INIT[40] = {(long long)0xe0a453b57167c167ULL,-300,(long long)0x40329294a8dc078dULL,(long long)0xa0c0a0d8a90e7d91ULL,28,(long long)0xea4dc26569a5a1fbULL,283,-168,(long long)0x4ed1c4cad4560627ULL,-51,(long long)0xff9fb98e55533a1fULL,-120,-122,-257,(long long)0x37e9102edcc2e224ULL,87,-227,(long long)0x619733337675ff66ULL,-248,-256,(long long)0xf832825d35d7e193ULL,(long long)0xfd361afcf7431406ULL,134,90,(long long)0xed634bbffc57dc2ULL,(long long)0xa60a595a09c9ee4dULL,100,44,(long long)0x8865ddacaec8b6f7ULL,(long long)0xefa17951ef6d1e8fULL,(long long)0xc4e42e2c0899b7d2ULL,17,35,(long long)0x7767e4df65df3bc3ULL,(long long)0xe0f95008d848938dULL,(long long)0xcbe00b6e6cca34d4ULL,-167,24,(long long)0x8c2e9e8693db64b7ULL,(long long)0x41a1c4ef6e209a54ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_or_i64(v1, v1);
  v1 = ap_mul_u8(v3, v2);
  v0 = ap_mul_u16(v3, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v18 = ap_vcast_vi32_from_vu32(v4);
  if ((v5 & 3) != 0) { v6 = ap_add_i64(v0, v22); } else { v13 = ap_xor_i64(v15, v5); }
  v20 = ap_vcast_vi32_from_vu32(v2);
  v11 = ap_ld_u8((char *)G + ((v18 & 3) * 8 + 0));
  v8 = ap_mul_u64(v3, v22);
  ap_st_i16((char *)G + ((v17 & 7) * 8 + 6), v21);
  v20 = ap_cmov_ne_u32(v6, v9, v18);
  { long long ix = 0; for (int j = 0; j < 6; j++) { v16 = ap_xor_i64(v13, ap_ldpi_u8((char *)G, &ix, 1)); v4 = ap_add_i32(v2, j); } }
  v12 = ap_xnor_u32(v10, v22);
  { long long ix = 0; for (int j = 0; j < 12; j++) { v23 = ap_xor_i64(v1, ap_ldpi_i16((char *)G, &ix, 1)); v1 = ap_xor_i64(v8, j); } }
  v2 = ap_slice(v4, 24, 7);
  ap_st_i32((char *)G + ((v2 & 7) * 8 + 0), v4);
  for (int i12 = 0; i12 < nlim; i12++) {
    v16 = ap_addi_i64(v5, 65535);
    v10 = ap_ld_i64((char *)G + ((v18 & 3) * 8 + 0));
    v0 = ap_nand_u64(v16, v0);
    v21 = ap_addi_u4(v21, 127);
    v13 = ap_xor_u8(v15, v0);
    v2 = ap_addi_u64(v3, 65535);
    v20 = ap_vadd_vu32(v9, v10);
  }
  { long long ix = 0; for (int j = 0; j < 20; j++) { v19 = ap_xor_i64(v23, ap_ldpi_u16((char *)G, &ix, 3)); v1 = ap_xor_i64(v12, j); } }
  v2 = ap_shl_i32(v11, (v15) & 7);
  for (int i21 = 0; i21 < nlim; i21++) {
    v9 = ap_div_i16(v11, ((v12) & 7) | 1);
    v22 = ap_shr_i8(v11, (v12) & 7);
    ap_st_u64((char *)G + ((v5 & 3) * 8 + 0), v19);
    v2 = ap_addi_u8(v21, 305419896);
    v11 = ap_dot_acc_vu4(v5, v2, v11);
    v19 = ap_dot_acc_vi8(v9, v23, v23);
    v8 = ap_shl_i64(v23, (v7) & 7);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
