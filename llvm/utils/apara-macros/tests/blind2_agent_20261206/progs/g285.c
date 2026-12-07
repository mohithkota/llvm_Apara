#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[34]; int nloop = 33, nlim = 36;
static const long long INIT[46] = {(long long)0x40975b1d17ec17bcULL,(long long)0x745b70e7dc4993b1ULL,(long long)0xd4daf2ca7a55cf77ULL,(long long)0xb5310fe8a322d6b0ULL,-21,(long long)0x1f86d37600a80121ULL,(long long)0x88a6330af5f71bfeULL,(long long)0xec0ab39a3a52871fULL,-89,-8,(long long)0x6eb1a7627f155901ULL,(long long)0xdb04ced96b8e6f5bULL,-200,95,(long long)0xa609e2c3b8e21b38ULL,62,(long long)0x29fcd429a2095241ULL,(long long)0x81e9f0608b75e91cULL,0,(long long)0x35b553125c85772eULL,-90,(long long)0xcd844bac0cbdf317ULL,(long long)0x76cd15903d57a945ULL,(long long)0x9010ae845363a5cULL,(long long)0xce30fe545a4f8f16ULL,(long long)0x970286319ecd51fcULL,(long long)0xfe1346ab56b5b626ULL,(long long)0xbfdb0ccb477b6951ULL,(long long)0xa257f446946c0b19ULL,163,121,(long long)0x1f412926e92388fdULL,(long long)0x8de9fcbbfa0d7a76ULL,(long long)0x4a6296df9e314caaULL,(long long)0x820e457b32d08a9fULL,(long long)0x91f696ec687247bbULL,-178,-1,143,-299,(long long)0x6a42f170f6db1509ULL,(long long)0xa485535bbe11f529ULL,(long long)0x940bdb62d62d0cd3ULL,(long long)0xb7dad73f50c0445ULL,-92,(long long)0x100500e26f38439eULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_mul_u8(v3, v0);
  v1 = ap_mul_u16(v2, v1);
  v1 = ap_nor_u32(v1, v2);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v21 = ap_vreduce_add_vi16(v7);
  v2 = ap_addi_u64(v2, 0);
  for (int i2 = 0; i2 < 16; i2++) {
    v27 = ap_dot_acc_vi8(v14, v10, v22);
    v10 = ap_xor_i8(v25, v7);
    if ((v15 & 7) != 1) { v15 = ap_add_i64(v5, v26); } else { v28 = ap_xor_i64(v27, v25); }
    v20 = ap_addi_i4(v27, 127);
    ap_st_u8((char *)G + ((v6 & 3) * 8 + 0), v16);
    ;
  }
  v6 = ap_shl_i4(v1, (v28) & 7);
  v21 = ap_slice(v0, 32, 9);
  v8 = ap_abs_vu16(v25);
  if ((v17 & 1) != 1) { v0 = ap_add_i64(v0, v17); } else { v8 = ap_xor_i64(v22, v20); }
  v15 = v26 ^ ap_set(7, 18560);
  ap_st_u16((char *)G + ((v13 & 15) * 8 + 0), v13);
  v21 = ap_dot_vi32(v20, v13);
  for (int i14 = 0; i14 < 8; i14++) {
    v3 = ap_nand_i64(v2, v16);
    v29 = ap_ld_i32((char *)G + ((v17 & 7) * 8 + 4));
    v21 = ap_dot_vu8(v0, v0);
    q1 = ap_ld_u128((char *)G + (v15 & 3) * 16);
    v9 = ap_mul_u64(v28, v17);
    v9 = ap_dot_acc_vu16(v3, v19, v1);
    v23 = ap_vcast_vu32_from_vi32(v5);
    v6 = ap_sub_i8(v7, v8);
    v12 = ap_cmov_eq_i16(v24, v8, v5);
    ;
  }
  v9 = ap_dot_vi4(v5, v15);
  q1 = ap_ld_u128((char *)G + (v27 & 3) * 16);
  { long long ix = 0; for (int j = 0; j < 26; j++) { v16 = ap_mul_i64(v27, ap_ldpi_u16((char *)G, &ix, 2)); v15 = ap_xor_i64(v25, j); } }
  { long long ix = 0; for (int j = 0; j < 16; j++) { v17 = ap_add_i64(v17, ap_ldpi_u8((char *)G, &ix, 3)); v18 = ap_xor_i64(v9, j); } }
  { ap_u256 w = ap_ld_u256((char *)G + (v27 & 1) * 32); w[3] = v18; ap_st_u256((char *)G + (v15 & 1) * 32, w); v28 = ap_pack_64_16(w); }
  v28 = ap_vreduce_min_vu8(v23);
  v3 = ap_vcast_vi16_from_vu16(v24);
  { long long ix = 124; for (int j = 0; j < 15; j++) { v29 = ap_sub_i64(v5, ap_ldpi_u32((char *)G, &ix, -2)); v27 = ap_add_i32(v27, j); } }
  { long long ix = 127; for (int j = 0; j < 6; j++) { v13 = ap_mul_i64(v6, ap_ldpi_u8((char *)G, &ix, -2)); v12 = ap_xor_i64(v23, j); } }
  v17 = ap_and_u4(v18, v16);
  v4 = ap_nor_u64(v29, v19);
  { long long ix = 0; for (int j = 0; j < 15; j++) { v11 = ap_sub_i64(v29, ap_ldpi_u32((char *)G, &ix, 2)); v12 = ap_xor_i64(v6, j); } }
  v12 = ap_cmov_le_u32(v16, v17, v8);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
