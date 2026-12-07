#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[20]; int nloop = 20, nlim = 5;
static const long long INIT[32] = {(long long)0x636c473c87c17e6ULL,(long long)0xe14fbc6e63f23885ULL,(long long)0xd7d8655379f7ef8aULL,(long long)0x999fdaa509f60803ULL,127,-231,-268,-277,-165,(long long)0x862623770260d462ULL,(long long)0xf9191517d977612cULL,(long long)0xe5ef55b09c5df3bbULL,(long long)0x8ae413c72aee9cbbULL,-131,(long long)0x7f6cbfb947560e48ULL,(long long)0x3eacf090e732d683ULL,-223,(long long)0x1fbb701f2a7cd08dULL,-47,(long long)0xb195c7b930e5c445ULL,(long long)0xf2b54c5f858e1841ULL,-245,(long long)0xe87234a2ddba36f6ULL,(long long)0x8bd6556772ed9f07ULL,-211,47,139,28,(long long)0xdc78519514ae8ab2ULL,(long long)0x3ae0afcb0fbfb398ULL,(long long)0x2f8f08007ae2a899ULL,(long long)0x54aa38a026b0c7d8ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_xor_i8(v0, v0);
  v3 = ap_and_i16(v1, v2);
  v2 = ap_add_u64(v3, v0);
  v0 = ap_nand_u8(v2, v3);
  v0 = ap_nor_i8(v0, v1);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_xor_u4(v3, v1);
  v2 = ap_nand_u8(v0, v2);
  v0 = ap_add_i32(v1, v1);
  v0 = ap_xnor_u16(v2, v3);
  v2 = ap_nor_u8(v1, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v5 = ap_slice(v3, 39, 22);
  for (int i1 = 0; i1 < nloop; i1++) {
    v5 = ap_slice(v4, 21, 11);
    v7 = ap_shl_u32(v3, (v7) & 7);
    v8 = ap_vreduce_add_vu8(v5);
    v11 = ap_abs_vu8(v10);
    v2 = ap_pack_64_32(v11, v13);
  }
  v7 = ap_add_i4(v7, v1);
  for (int i7 = 0; i7 < 8; i7++) {
    v5 = ap_ld_u64((char *)G + ((v3 & 15) * 8 + 0));
    v15 = ap_vsub_rep_vi32(v12, v13);
    v14 = ap_shr_i32(v10, (v8) & 7);
    v4 = ap_ld_be64((char *)G + (((v7 & 7) * 8) + 0));
    v2 = ap_mul_u32(v10, v8);
    ap_st_i32((char *)G + ((v14 & 15) * 8 + 0), v15);
    ;
  }
  v6 = ap_vcast_vi32_from_vu32(v4);
  for (int i14 = 0; i14 < 12; i14++) {
    v10 = ap_addi_u32(v1, 0);
    v1 = ap_dot_vi8(v1, v5);
    v1 = ap_dot_acc_vi32(v2, v15, v7);
    v0 = ap_xnor_u4(v3, v12);
    ;
  }
  for (int i18 = 0; i18 < nloop; i18++) {
    if ((v2 & 7) != 1) { v6 = ap_add_i64(v1, v1); } else { v14 = ap_xor_i64(v4, v12); }
    v9 = ap_vreduce_min_vi8(v5);
    v14 = ap_xnor_u64(v2, v10);
    v13 = ap_slice(v9, 51, 1);
    ;
  }
  v5 = (ap_word)((unsigned long long)(v14) * (unsigned long long)(v14) + 100ULL);
  q0 = ap_ld_u128((char *)G + (v2 & 3) * 16);
  v6 = ap_vsub_rep_vu16(v13, v3);
  v0 = ap_cmov_ne_i4(v2, v12, v3);
  v3 = ap_vreduce_max_vu16(v14);
  ap_st_i64((char *)G + ((v15 & 3) * 8 + 0), v7);
  v3 = ap_dot_acc_vi4(v4, v15, v9);
  { long long ix = 126; for (int j = 0; j < 4; j++) { v6 = ap_sub_i64(v11, ap_ldpi_i16((char *)G, &ix, -3)); v5 = ap_add_i32(v7, j); } }
  { long long ix = 126; for (int j = 0; j < 22; j++) { v5 = ap_mul_i64(v7, ap_ldpi_i16((char *)G, &ix, -1)); v14 = ap_add_i32(v9, j); } }
  v3 = ap_cmov_lt_u16(v8, v1, v9);
  v11 = ap_abs_vi4(v10);
  v13 = ap_vcast_vi16_from_vu16(v1);
  for (int i34 = 0; i34 < 8; i34++) {
    v4 = ap_and_i64(v2, v5);
    v7 = ap_addi_u8(v1, 5);
    v11 = ap_slice(v5, 60, 8);
    v4 = ap_xnor_u4(v13, v2);
    ;
  }
  for (int i38 = 0; i38 < nloop; i38++) {
    v13 = ap_cmov_lt_i4(v11, v14, v1);
    v9 = ap_vmul_vu32(v0, v5);
    v10 = ap_or_u4(v8, v0);
    v3 = ap_vreduce_mul_vu32(v14);
    v4 = ap_slice(v7, 25, 14);
    v11 = ap_dot_vi4(v6, v9);
    v10 = v15 ^ ap_set(7, 4885);
    ap_st_i8((char *)G + ((v10 & 3) * 8 + 4), v6);
    v5 = ap_cmov_lt_u16(v9, v10, v5);
    v10 = v9 ^ ap_set(2, 11968);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15;
  OUT[16] = q0[0] ^ q1[1]; OUT[17] = q2[0] ^ (q3[1] >> 3); return 0; }
