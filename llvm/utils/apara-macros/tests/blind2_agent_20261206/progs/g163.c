#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[34]; int nloop = 38, nlim = 37;
static const long long INIT[46] = {(long long)0xe5abe120dd26ccd7ULL,-79,(long long)0xd4ba1fbc5d024404ULL,(long long)0x9c115b252d649627ULL,(long long)0x56fb25b9118e6fc7ULL,(long long)0xef26ecc5f674b9feULL,-225,(long long)0x9c657cf711a43d90ULL,(long long)0x2858d87c718401ffULL,(long long)0xa8898147a1f3d005ULL,-234,(long long)0x7c28ebcf58eb3791ULL,(long long)0xf2a1a70dfad9d512ULL,-113,(long long)0xaa9203f305a8440bULL,225,(long long)0xd339d56a97bbc8f6ULL,(long long)0x12a34974ad8a8338ULL,(long long)0x1ecce6e522943d98ULL,(long long)0xfe8d233ba902121eULL,-278,101,-192,(long long)0x2095ee8efed00411ULL,62,(long long)0xd5a63351587892afULL,(long long)0xadec7bd0c8b93d24ULL,(long long)0xbeeaa0ce4f2879a0ULL,(long long)0xd5c444ead858c9dfULL,(long long)0x3c5938438695ad64ULL,-146,-282,(long long)0xc3b93cfb71780466ULL,(long long)0xb435d8b363e148e8ULL,(long long)0x1301466dc0b665f3ULL,-293,-242,(long long)0xa42136e4582c39ccULL,(long long)0x4ae10b583732c84ULL,156,211,-94,(long long)0x50cfb28afe2b01f9ULL,(long long)0x11e03cccb05c17f9ULL,(long long)0x3073084cc52ce3f7ULL,(long long)0x8d24febaa60ee682ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_xnor_i8(v3, v1);
  v1 = ap_add_u32(v3, v0);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_xor_i4(v2, v2);
  v3 = ap_nor_i8(v0, v1);
  v2 = ap_xor_i32(v1, v2);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v6 = ap_div_u64(v7, ((v5) & 7) | 1);
  v0 = ap_pack_64_32(v16, v13);
  v27 = ap_ld_be64((char *)G + (((v3 & 7) * 8) + 0));
  { long long ix = 127; for (int j = 0; j < 28; j++) { v12 = ap_mul_i64(v27, ap_ldpi_u8((char *)G, &ix, -3)); v26 = ap_add_i32(v20, j); } }
  { long long ix = 126; for (int j = 0; j < 19; j++) { v17 = ap_sub_i64(v9, ap_ldpi_u16((char *)G, &ix, -2)); v0 = ap_add_i32(v10, j); } }
  v22 = ap_ld_be32((char *)G + (((v12 & 7) * 8) + 0));
  { long long ix = 0; for (int j = 0; j < 17; j++) { v9 = ap_xor_i64(v13, ap_ldpi_u8((char *)G, &ix, 2)); v10 = ap_add_i32(v26, j); } }
  { long long ix = 112; v17 = ap_xor_i64(v15, ap_ldpi_u8((char *)G, &ix, -2)); v10 = ap_add_i64(v27, ix); }
  v8 = ap_cmov_gt_u4(v18, v13, v19);
  v5 = ap_ld_i8((char *)G + ((v29 & 7) * 8 + 0));
  v24 = h1(v15, v6);
  v8 = ap_vmul_vi16(v11, v23);
  q3 = ap_ld_u128((char *)G + (v11 & 3) * 16);
  for (int i13 = 0; i13 < nloop; i13++) {
    v26 = ap_div_i4(v11, ((v25) & 7) | 1);
    q0 = ap_ld_u128((char *)G + (v0 & 3) * 16);
    v19 = ap_addi_i4(v6, 32767);
    v13 = ap_ld_u32((char *)G + ((v1 & 15) * 8 + 4));
    ;
  }
  v4 = ap_div_i32(v13, ((v14) & 7) | 1);
  { long long ix = 0; for (int j = 0; j < 6; j++) { v29 = ap_sub_i64(v21, ap_ldpi_u32((char *)G, &ix, 2)); v14 = ap_add_i32(v0, j); } }
  q0[0] = v7; v5 = ap_xor_i64(q1[0], v10);
  v12 = ap_nand_i64(v0, v9);
  v15 = ap_or_u4(v0, v4);
  { long long ix = 0; for (int j = 0; j < 29; j++) { v25 = ap_sub_i64(v23, ap_ldpi_u8((char *)G, &ix, 1)); v13 = ap_xor_i64(v8, j); } }
  v14 = ap_dot_vi16(v2, v23);
  ap_st_i16((char *)G + ((v1 & 3) * 8 + 4), v13);
  v3 = ap_div_i16(v4, ((v17) & 7) | 1);
  v9 = ap_abs_vi32(v20);
  v26 = ap_abs_vi4(v17);
  v5 = ap_nor_u64(v17, v21);
  for (int i29 = 0; i29 < nloop; i29++) {
    ap_st_i32((char *)G + ((v9 & 7) * 8 + 0), v18);
    v11 = ap_sub_i8(v13, v28);
    v13 = ap_abs_vi4(v24);
    q1 = ap_ld_u128((char *)G + (v27 & 3) * 16);
    v7 = ap_dot_acc_vu32(v25, v3, v1);
    v15 = ap_and_i16(v12, v24);
    if ((v0 & 1) == 1) { v17 = ap_add_i64(v16, v19); } else { v11 = ap_xor_i64(v5, v2); }
    v24 = ap_vmul_rep_vi32(v20, v17);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
