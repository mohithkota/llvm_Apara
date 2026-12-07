#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[28]; int nloop = 36, nlim = 23;
static const long long INIT[40] = {(long long)0x750b79840a35e888ULL,-52,-123,(long long)0x8e56916a518a4444ULL,(long long)0x9a1ac067541b8ee6ULL,(long long)0x4997082c8b7e20bfULL,(long long)0x45fff12fb4d7a20dULL,(long long)0x77eeb71d894a472bULL,113,-79,-156,-276,-289,(long long)0x5e0466a76c3472adULL,(long long)0x723bdd10f425233bULL,(long long)0x7a0e0583f37151c4ULL,-222,(long long)0x4121f6bb4fd3386eULL,239,-71,(long long)0xd346ca86eee02c31ULL,(long long)0xbef23d456d8c72afULL,(long long)0xaaacd1f58e9ecc3ULL,-132,(long long)0x1fa86d1d325c79ULL,-77,-86,(long long)0xd5eea2e33f3f2517ULL,(long long)0x31f1331691129c68ULL,(long long)0xb7667357aa2466feULL,(long long)0x9f5141d70c0aba9dULL,(long long)0x5cdf2e144bab75a8ULL,-278,266,173,(long long)0x9b7fc13700ddeecdULL,188,-281,94,(long long)0x2228a833bd25d55ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_and_i8(v0, v0);
  v2 = ap_or_i64(v2, v0);
  v3 = ap_and_u8(v0, v1);
  v2 = ap_and_u8(v2, v3);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v17 = ap_abs_vi32(v17);
  v7 = ap_nand_i64(v11, v18);
  q3[1] = v16; v5 = ap_xor_i64(q1[0], v7);
  v4 = ap_cmov_gt_i8(v4, v7, v5);
  v21 = ap_xnor_i4(v15, v6);
  { long long ix = 124; for (int j = 0; j < 15; j++) { v3 = ap_xor_i64(v1, ap_ldpi_u32((char *)G, &ix, -2)); v4 = ap_add_i32(v10, j); } }
  v1 = ap_div_u4(v6, ((v15) & 7) | 1);
  ap_st_u64((char *)G + ((v7 & 3) * 8 + 0), v23);
  { long long ix = 0; for (int j = 0; j < 26; j++) { v9 = ap_sub_i64(v14, ap_ldpi_i32((char *)G, &ix, 1)); v3 = ap_xor_i64(v23, j); } }
  { long long ix = 0; for (int j = 0; j < 3; j++) { v10 = ap_mul_i64(v20, ap_ldpi_u8((char *)G, &ix, 1)); v22 = ap_add_i32(v5, j); } }
  ap_st_u128((char *)G + (v20 & 3) * 16, q2);
  v6 = ap_slice(v12, 5, 2);
  v19 = ap_pack_64_32(v1, v7);
  v1 = ap_slice(v16, 18, 2);
  for (int i14 = 0; i14 < nloop; i14++) {
    v8 = ap_vcast_vi16_from_vu16(v4);
    v0 = ap_vmul_rep_vu16(v21, v22);
    v10 = ap_slice(v21, 55, 19);
    v4 = ap_vreduce_min_vi8(v21);
    v4 = ap_pack_64_32(v6, v23);
    v3 = ap_ld_i64((char *)G + ((v4 & 15) * 8 + 0));
    v12 = ap_addi_u64(v1, 65535);
  }
  v13 = ap_shl_u64(v10, (v22) & 7);
  v16 = ap_abs_vu32(v7);
  v16 = ap_add_i8(v9, v10);
  for (int i24 = 0; i24 < nloop; i24++) {
    v13 = ap_addi_i16(v8, 128);
    v23 = ap_slice(v17, 17, 16);
    v5 = ap_shr_u4(v23, (v1) & 7);
    v9 = ap_vadd_vi16(v17, v18);
    v11 = ap_nor_u16(v8, v5);
    v13 = ap_vmul_vi16(v20, v2);
    v7 = ap_add_i4(v19, v1);
    v22 = ap_nand_i64(v2, v15);
    v12 = ap_vmul_vu16(v18, v9);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
