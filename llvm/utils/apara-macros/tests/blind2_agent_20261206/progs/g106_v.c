#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[28]; int nloop = 39, nlim = 3;
static volatile const long long INIT[40] = {-35,-108,205,(long long)0xbd87ef0c736d6f2dULL,-72,-16,-160,(long long)0x7da08ee85d62881dULL,(long long)0x594d366349ba623dULL,(long long)0x2dc64ebadd7112adULL,(long long)0x994227a15d9fd0cULL,(long long)0x19a50bd95224f1a6ULL,82,(long long)0x4f7feb318d98a39cULL,208,(long long)0x2748c6853d64472bULL,202,(long long)0x306f0c293ea3d6dfULL,(long long)0x8dc82bf6e44debadULL,(long long)0x50fc619d2190ee67ULL,(long long)0x973ff6a821c39b76ULL,65,(long long)0x893796ef73f4dcf4ULL,(long long)0x6bd462f6a70f669dULL,(long long)0x5e23e7768606ea83ULL,(long long)0x62f521a4ab1afbfaULL,-158,(long long)0xbb3735cf08c94329ULL,(long long)0x10e1321e86d97a6aULL,251,190,(long long)0x38637d92ba86afc2ULL,(long long)0x3288dddd2ca42d4ULL,(long long)0x18291368d4df1c51ULL,-184,(long long)0x4b275d1dcfb23799ULL,(long long)0xa369520520643a46ULL,(long long)0xbc3de64c8b3fc18dULL,-16,39};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < nloop; i0++) {
    v9 = ap_div_i4(v0, ((v15) & 7) | 1);
    v19 = ap_mul_i4(v10, v0);
    v10 = ap_dot_acc_vu8(v3, v1, v8);
    v18 = ap_dot_vi4(v17, v11);
    v11 = ap_cmov_eq_u8(v10, v6, v21);
    v19 = ap_vreduce_min_vu8(v0);
  }
  v4 = ap_xnor_i64(v16, v15);
  v8 = ap_addi_i8(v21, -305419896);
  for (int i8 = 0; i8 < 16; i8++) {
    v4 = ap_div_u4(v2, ((v17) & 7) | 1);
    v18 = ap_slice(v6, 56, 28);
    ap_st_u64((char *)G + ((v3 & 3) * 8 + 0), v18);
    v14 = ap_cmov_le_u32(v14, v21, v2);
    ;
  }
  v7 = ap_and_i8(v0, v20);
  v1 = ap_cmov_eq_u8(v10, v8, v23);
  v12 = ap_sub_i8(v8, v17);
  v16 = ap_or_i32(v6, v16);
  v0 = ap_ld_be32((char *)G + (((v20 & 7) * 8) + 0));
  for (int i17 = 0; i17 < 33; i17++) {
    v18 = ap_ld_i8((char *)G + ((v7 & 3) * 8 + 0));
    v9 = ap_vcast_vi16_from_vu16(v12);
    q0 = ap_ld_u128((char *)G + (v1 & 3) * 16);
    v0 = ap_nand_u64(v10, v11);
    ap_st_i16((char *)G + ((v19 & 3) * 8 + 6), v13);
    v13 = ap_abs_vi16(v16);
    v11 = (ap_word)((unsigned long long)(v17) * (unsigned long long)(v11) + 305419896ULL);
    v3 = ap_dot_acc_vi4(v3, v23, v21);
    v23 = ap_ld_u64((char *)G + ((v5 & 7) * 8 + 0));
    ap_st_u8((char *)G + ((v4 & 15) * 8 + 0), v21);
  }
  v14 = ap_slice(v6, 44, 44);
  { long long ix = 126; for (int j = 0; j < 15; j++) { v14 = ap_xor_i64(v2, ap_ldpi_i16((char *)G, &ix, -1)); v14 = ap_add_i32(v19, j); } }
  for (int i29 = 0; i29 < 33; i29++) {
    ap_st_i64((char *)G + ((v0 & 15) * 8 + 0), v18);
    v21 = ap_pack_64_32(v23, v19);
    v21 = ap_nand_u4(v2, v1);
    v5 = ap_addi_i32(v10, 100);
    v3 = ap_slice(v7, 34, 10);
    v11 = ap_vreduce_max_vi8(v7);
    v14 = ap_mul_u8(v5, v21);
    v5 = ap_shr_u32(v11, (v2) & 7);
    v21 = ap_vmul_rep_vu16(v16, v2);
    v21 = ap_vreduce_add_vu4(v11);
    ;
  }
  v19 = ap_vadd_rep_vi32(v13, v8);
  v21 = ap_pack_64_32(v7, v20);
  v6 = ap_abs_vu8(v2);
  v16 = ap_addi_i8(v5, 127);
  ap_st_i8((char *)G + ((v18 & 3) * 8 + 0), v0);
  v23 = ap_abs_vi32(v16);
  { long long ix = 120; for (int j = 0; j < 11; j++) { v7 = ap_xor_i64(v2, ap_ldpi_i64((char *)G, &ix, -1)); v7 = ap_xor_i64(v8, j); } }
  v19 = ap_vmul_rep_vu8(v2, v22);
  v16 = ap_nand_u32(v10, v17);
  for (int i48 = 0; i48 < nloop; i48++) {
    v15 = ap_or_i32(v18, v7);
    v9 = ap_ld_u64((char *)G + ((v2 & 7) * 8 + 0));
    v17 = ap_add_u4(v8, v1);
    v4 = ap_vcast_vu8_from_vi8(v12);
    v4 = ap_addi_i16(v5, 65535);
    v2 = ap_ld_be64((char *)G + (((v23 & 7) * 8) + 0));
    v10 = ap_vsub_rep_vi16(v13, v17);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
