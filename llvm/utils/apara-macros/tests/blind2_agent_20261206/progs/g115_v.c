#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[20]; int nloop = 16, nlim = 34;
static volatile const long long INIT[32] = {(long long)0xdf74079ac11a1089ULL,-1,-9,194,(long long)0x24bff2e18d116f51ULL,(long long)0xde50863348df5efeULL,-124,-51,(long long)0x2533c736de74813fULL,(long long)0xfb227c01de26fa61ULL,138,(long long)0x866a3c8d33bf401dULL,(long long)0xf948addb3f47be61ULL,-17,(long long)0x40ce9fb13ba79c6dULL,120,263,188,50,(long long)0x9859d2bfc0f1c684ULL,112,286,155,-108,-161,40,(long long)0x8a19f8cd8dfc98d3ULL,-124,(long long)0x6b161a2214a3e59dULL,-274,(long long)0xf3222dc3ff81406cULL,(long long)0xe68fa25ef3aa17abULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < nlim; i0++) {
    q2 = ap_ld_u128((char *)G + (v13 & 3) * 16);
    v6 = ap_add_u32(v3, v2);
    v10 = ap_shl_i64(v5, (v8) & 7);
    v15 = ap_vsub_rep_vu16(v5, v9);
    v3 = ap_dot_vu8(v4, v1);
    ap_st_i16((char *)G + ((v7 & 7) * 8 + 0), v4);
    v7 = ap_nor_u16(v6, v0);
    v2 = ap_vadd_rep_vu32(v6, v2);
    v10 = ap_ld_u8((char *)G + ((v3 & 3) * 8 + 0));
    v3 = ap_sub_i32(v7, v11);
  }
  for (int i10 = 0; i10 < nlim; i10++) {
    v13 = ap_vmul_vu8(v0, v0);
    v14 = ap_nand_i32(v7, v13);
    v9 = ap_vadd_rep_vi16(v0, v9);
    v7 = ap_vmul_vi8(v14, v4);
    v15 = ap_vadd_rep_vu16(v13, v7);
    v9 = ap_shl_i64(v15, (v7) & 7);
    v2 = ap_vreduce_mul_vu32(v14);
    v9 = ap_addi_i8(v2, -305419896);
  }
  v9 = ap_ld_u16((char *)G + ((v8 & 15) * 8 + 0));
  ap_st_u128((char *)G + (v3 & 3) * 16, q0);
  v9 = ap_vreduce_add_vu8(v10);
  v7 = ap_addi_u32(v8, 255);
  v11 = ap_xnor_u4(v14, v7);
  for (int i23 = 0; i23 < 33; i23++) {
    v4 = ap_addi_i64(v4, 255);
    v12 = ap_div_u64(v15, ((v10) & 7) | 1);
    v3 = ap_ld_u16((char *)G + ((v5 & 3) * 8 + 0));
    v2 = ap_addi_u64(v1, -1);
    ap_st_i32((char *)G + ((v13 & 7) * 8 + 0), v7);
    v12 = ap_cmov_eq_i4(v0, v8, v1);
    v9 = ap_vmul_rep_vi32(v9, v2);
    v9 = v8 ^ ap_set(2, 17588);
    v11 = ap_pack_64_32(v0, v1);
    v5 = ap_add_i4(v14, v5);
    ;
  }
  { long long ix = 0; for (int j = 0; j < 19; j++) { v0 = ap_xor_i64(v5, ap_ldpi_i8((char *)G, &ix, 2)); v3 = ap_add_i32(v11, j); } }
  q0[1] = v1; v1 = ap_xor_i64(q3[1], v8);
  for (int i35 = 0; i35 < nloop; i35++) {
    v3 = ap_vcast_vu32_from_vi32(v15);
    v13 = ap_xor_i64(v10, v2);
    v10 = ap_vreduce_add_vi4(v10);
    v10 = ap_vmul_rep_vi32(v15, v0);
    v6 = (ap_word)((unsigned long long)(v5) * (unsigned long long)(v0) + 100ULL);
    v0 = ap_slice(v9, 50, 1);
    v15 = ap_sub_u64(v3, v10);
  }
  v10 = ap_dot_acc_vi32(v1, v12, v13);
  v10 = ap_div_u32(v4, ((v6) & 7) | 1);
  v6 = ap_addi_i4(v6, -100);
  v13 = ap_ld_i8((char *)G + ((v7 & 7) * 8 + 0));
  v5 = ap_vreduce_min_vi16(v15);
  for (int i47 = 0; i47 < nloop; i47++) {
    v2 = ap_cmov_gt_i64(v11, v6, v5);
    v2 = ap_ld_i8((char *)G + ((v6 & 7) * 8 + 0));
    v2 = ap_dot_vi32(v3, v9);
    v10 = ap_addi_i64(v6, -32768);
    ;
  }
  { long long ix = 0; for (int j = 0; j < 30; j++) { v1 = ap_sub_i64(v13, ap_ldpi_i8((char *)G, &ix, 2)); v9 = ap_xor_i64(v11, j); } }
  v0 = ap_sub_i16(v1, v10);
  { long long ix = 0; for (int j = 0; j < 21; j++) { v10 = ap_xor_i64(v15, ap_ldpi_i8((char *)G, &ix, 2)); v5 = ap_add_i32(v9, j); } }
  v4 = ap_and_u4(v8, v8);
  q3[1] = v8; v7 = ap_xor_i64(q3[1], v14);
  ap_st_u16((char *)G + ((v10 & 3) * 8 + 6), v12);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15;
  OUT[16] = q0[0] ^ q1[1]; OUT[17] = q2[0] ^ (q3[1] >> 3); return 0; }
