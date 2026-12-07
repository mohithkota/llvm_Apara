#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[28]; int nloop = 12, nlim = 36;
static const long long INIT[40] = {214,(long long)0x9844c43941e40688ULL,210,(long long)0x74e2313a7c33eeb3ULL,-19,-115,259,-110,(long long)0x778986048ed6e4b0ULL,(long long)0x59b3ab0dc24bcc61ULL,177,(long long)0x78e234d158e79420ULL,-189,(long long)0x9ff0fd20b429c64ULL,-65,(long long)0x5d59245c31882f4aULL,95,(long long)0x5123302544549261ULL,(long long)0xd2fcebe011c8deebULL,66,158,-277,(long long)0x53e575a8f6f79bfdULL,(long long)0xac439e4780501f42ULL,101,(long long)0x20e878441d48e1c1ULL,296,(long long)0x1f16d3054f2f5b7fULL,(long long)0xf8e5d820c3c23ee8ULL,238,(long long)0x7572efef0a89f736ULL,-239,-33,280,131,(long long)0xb5c1cead8cd6a9dbULL,-67,(long long)0x3109d68d9971c4bfULL,(long long)0xae1a40b1b086c42aULL,(long long)0x41ac2a0cb0b1ec58ULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  { long long ix = 124; for (int j = 0; j < 12; j++) { v19 = ap_sub_i64(v18, ap_ldpi_i32((char *)G, &ix, -2)); v0 = ap_xor_i64(v1, j); } }
  { long long ix = 0; for (int j = 0; j < 19; j++) { v21 = ap_mul_i64(v17, ap_ldpi_u32((char *)G, &ix, 1)); v19 = ap_add_i32(v13, j); } }
  for (int i2 = 0; i2 < nlim; i2++) {
    ap_st_u16((char *)G + ((v22 & 7) * 8 + 6), v22);
    v1 = ap_abs_vu16(v14);
    v4 = (ap_word)((unsigned long long)(v14) * (unsigned long long)(v23) + 305419896ULL);
    v17 = ap_dot_vu8(v11, v9);
    ;
  }
  v12 = ap_dot_acc_vi4(v3, v23, v7);
  v16 = ap_dot_vi32(v16, v7);
  v0 = ap_slice(v21, 36, 24);
  v12 = ap_vmul_vi16(v4, v11);
  v10 = ap_shr_i64(v14, (v6) & 7);
  v6 = ap_xor_u32(v19, v0);
  v2 = ap_slice(v21, 1, 0);
  v3 = ap_vsub_rep_vu8(v18, v15);
  v23 = ap_ld_be32((char *)G + (((v10 & 7) * 8) + 0));
  { long long ix = 127; for (int j = 0; j < 29; j++) { v6 = ap_xor_i64(v17, ap_ldpi_i8((char *)G, &ix, -2)); v21 = ap_xor_i64(v4, j); } }
  q3 = ap_ld_u128((char *)G + (v8 & 3) * 16);
  v5 = ap_ld_i16((char *)G + ((v10 & 15) * 8 + 0));
  v22 = ap_dot_acc_vi32(v17, v20, v16);
  v8 = ap_vsub_rep_vi16(v10, v7);
  for (int i20 = 0; i20 < nloop; i20++) {
    v16 = ap_vcast_vu8_from_vi8(v21);
    v3 = ap_vreduce_add_vu8(v0);
    v17 = ap_xor_u4(v13, v2);
    { long long ix = 72; v2 = ap_xor_i64(v21, ap_ldpi_u16((char *)G, &ix, -1)); v12 = ap_add_i64(v7, ix); }
    v17 = ap_nand_i16(v8, v22);
    v16 = (ap_word)((unsigned long long)(v15) * (unsigned long long)(v17) + 100ULL);
    ap_st_i8((char *)G + ((v19 & 15) * 8 + 2), v23);
    v4 = ap_nor_i8(v1, v21);
  }
  v10 = ap_cmov_lt_i64(v11, v13, v10);
  v21 = ap_addi_i64(v22, 255);
  for (int i30 = 0; i30 < nloop; i30++) {
    v18 = ap_vsub_vu8(v20, v15);
    v3 = ap_vreduce_add_vi4(v13);
    v11 = ap_vreduce_max_vu8(v21);
    v15 = ap_shl_i8(v0, (v18) & 7);
    v19 = ap_nand_u8(v12, v16);
    v3 = ap_div_u8(v12, ((v15) & 7) | 1);
    v4 = ap_nor_u16(v9, v21);
  }
  for (int i37 = 0; i37 < nlim; i37++) {
    v13 = ap_shr_u64(v12, (v11) & 7);
    q0[0] = v9; v5 = ap_xor_i64(q1[0], v15);
    v12 = ap_addi_i16(v13, 255);
    v11 = ap_vsub_rep_vu16(v13, v21);
    v15 = ap_addi_u8(v3, 65535);
    v15 = ap_ld_u8((char *)G + ((v17 & 3) * 8 + 7));
    v15 = ap_vcast_vi8_from_vu8(v7);
    v18 = ap_dot_acc_vu32(v8, v12, v10);
    v19 = ap_vreduce_max_vi32(v4);
    v17 = ap_nor_i32(v14, v7);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
