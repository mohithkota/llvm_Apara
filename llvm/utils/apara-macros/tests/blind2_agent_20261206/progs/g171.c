#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[34]; int nloop = 35, nlim = 7;
static const long long INIT[46] = {173,-123,(long long)0x524d498b4fb6ec8aULL,(long long)0x235dcc7b2c7d5186ULL,-68,273,-46,(long long)0x2e4124bd1b193a18ULL,(long long)0x9a8e2d4d8f4fbabeULL,24,(long long)0xd941fba454bccb72ULL,(long long)0xb63131311e3300a6ULL,-172,232,(long long)0x6f0803fc9695ca51ULL,-275,(long long)0x21ce4052821e220ULL,(long long)0xa3e036357dca0396ULL,(long long)0xf5704b630feb57dbULL,(long long)0xf863b562fd05b04eULL,7,(long long)0x6ae8efbbaec0f72fULL,119,(long long)0xf541d92757213025ULL,-163,(long long)0xa144052792271023ULL,(long long)0x5235b4c0579c9978ULL,187,(long long)0x85d01f67d66928d1ULL,(long long)0x1d0ac80bb7c0d4dULL,246,-251,(long long)0xc97e74adf91dbcc3ULL,-50,(long long)0xaf09c703b26186aULL,-275,(long long)0x3ebbd9a79a972916ULL,(long long)0x716240892ebd8660ULL,200,(long long)0x717d944b829ec61bULL,(long long)0xbcffb9688e8e10ULL,(long long)0xed642dd9027a0026ULL,(long long)0x5898798780379bd8ULL,58,(long long)0x77e468a42bb4360dULL,-150};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_or_i4(v0, v1);
  v0 = ap_nand_i64(v1, v1);
  v2 = ap_sub_u8(v0, v0);
  v0 = ap_nand_i32(v3, v3);
  v1 = ap_sub_u64(v2, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v0 = ap_xor_i4(v1, v5);
  v0 = ap_vcast_vu32_from_vi32(v7);
  v4 = ap_vsub_rep_vi16(v14, v25);
  v15 = ap_div_i8(v20, ((v11) & 7) | 1);
  for (int i4 = 0; i4 < 33; i4++) {
    v1 = ap_addi_i64(v26, 128);
    v25 = ap_xnor_u32(v27, v11);
    v29 = ap_cmov_gt_i16(v24, v26, v15);
    ap_st_u16((char *)G + ((v1 & 3) * 8 + 2), v12);
  }
  v11 = ap_vcast_vi8_from_vu8(v16);
  v20 = ap_shr_u64(v14, (v1) & 7);
  for (int i10 = 0; i10 < nlim; i10++) {
    v4 = ap_dot_acc_vi8(v2, v15, v26);
    v9 = ap_pack_64_32(v7, v2);
    v20 = ap_vsub_vi32(v15, v0);
    v18 = ap_vreduce_max_vu16(v0);
    v28 = ap_vcast_vi16_from_vu16(v21);
    ap_st_i64((char *)G + ((v29 & 7) * 8 + 0), v26);
    ;
  }
  ap_st_i8((char *)G + ((v10 & 7) * 8 + 4), v20);
  v21 = ap_shl_i32(v14, (v0) & 7);
  v26 = ap_xor_u32(v16, v8);
  { long long ix = 0; for (int j = 0; j < 10; j++) { v5 = ap_mul_i64(v2, ap_ldpi_u16((char *)G, &ix, 1)); v10 = ap_add_i32(v6, j); } }
  v11 = ap_vcast_vi8_from_vu8(v10);
  v7 = ap_vreduce_min_vi32(v23);
  for (int i22 = 0; i22 < 8; i22++) {
    v25 = ap_sub_i64(v22, v11);
    v11 = ap_nand_i4(v8, v14);
    v13 = ap_vmul_vi16(v24, v4);
    q1 = ap_ld_u128((char *)G + (v11 & 3) * 16);
    q0 = ap_ld_u128((char *)G + (v9 & 3) * 16);
    v18 = ap_nor_i16(v4, v18);
    ap_st_i16((char *)G + ((v8 & 15) * 8 + 4), v19);
    v18 = ap_xnor_u4(v20, v17);
  }
  v22 = ap_vmul_vi16(v16, v20);
  v18 = ap_nand_i8(v20, v19);
  ap_st_u8((char *)G + ((v18 & 15) * 8 + 7), v6);
  q2 = ap_ld_u128((char *)G + (v22 & 3) * 16);
  v10 = ap_shr_u64(v0, (v28) & 7);
  v27 = ap_addi_u64(v21, 0);
  for (int i36 = 0; i36 < nloop; i36++) {
    v27 = ap_vmul_rep_vu32(v13, v7);
    q2 = ap_ld_u128((char *)G + (v11 & 3) * 16);
    v15 = ap_ld_be32((char *)G + (((v23 & 7) * 8) + 0));
    v9 = ap_or_u16(v14, v11);
    v29 = ap_or_i32(v28, v0);
    v2 = ap_div_i16(v4, ((v26) & 7) | 1);
    ap_st_u32((char *)G + ((v4 & 3) * 8 + 4), v22);
    v23 = ap_ld_i32((char *)G + ((v21 & 3) * 8 + 0));
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
