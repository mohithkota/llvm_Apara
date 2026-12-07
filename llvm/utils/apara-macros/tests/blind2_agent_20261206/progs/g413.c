#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[40]; int nloop = 20, nlim = 5;
static const long long INIT[52] = {(long long)0x4ae75504bd912cd5ULL,(long long)0x24034b668fda7a54ULL,(long long)0x4720f4a871f2ec93ULL,(long long)0x40625db7771e1207ULL,(long long)0x92d30ba658d702c4ULL,(long long)0xf1bd17a3c338aca6ULL,-16,35,(long long)0xd41440275124cbcfULL,(long long)0x7612335515ecf948ULL,(long long)0x7fd621b253ad1d8dULL,-10,(long long)0xe173d61ec719d860ULL,(long long)0xf6aefe360e542751ULL,38,(long long)0xedb2d5a4135af5d2ULL,(long long)0x7f3462d0e84f25bcULL,-136,(long long)0x59f66d5c721596ddULL,(long long)0xcba28d098fbfd1f0ULL,(long long)0x5479b2f3ddc09956ULL,(long long)0x90f76b714db95046ULL,162,(long long)0x4655570e5454c6afULL,(long long)0xf12d389cbb099b0aULL,157,(long long)0x5ec36fbe3e676c10ULL,(long long)0xcc5f4ebda8cc1f10ULL,-133,101,(long long)0xe07c106619f7de61ULL,-45,98,(long long)0xc3429c3873d02402ULL,-33,(long long)0xd310336606a8d53ULL,-102,(long long)0xbb2b78ea7588f773ULL,(long long)0xf71d9cb9b4815754ULL,(long long)0xa943a0c907d0b138ULL,(long long)0xeb5a176dfa47f3eeULL,(long long)0xb095d47c941cec9bULL,(long long)0x24b835164490b5ebULL,(long long)0xd44a91448a0662eeULL,(long long)0xd21bd45076cc1f00ULL,130,(long long)0x6297d97473444fb1ULL,-205,(long long)0x26f7ee2e667f4f61ULL,-112,(long long)0xf300d9f94f587e8aULL,(long long)0x88605a932cd1b584ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_and_u8(v1, v0);
  v3 = ap_add_i16(v2, v1);
  v2 = ap_and_i64(v1, v3);
  v0 = ap_add_i64(v2, v0);
  v2 = ap_or_i16(v0, v3);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29], v30 = INIT[30], v31 = INIT[31], v32 = INIT[32], v33 = INIT[33], v34 = INIT[34], v35 = INIT[35];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < nlim; i0++) {
    v14 = ap_cmov_ne_i8(v22, v0, v7);
    v25 = ap_vsub_vu32(v29, v27);
    v25 = ap_shl_u32(v28, (v26) & 7);
    v3 = (ap_word)((unsigned long long)(v34) * (unsigned long long)(v0) + 65535ULL);
    v26 = ap_addi_i4(v11, 1);
    v34 = ap_xor_i32(v4, v22);
    v16 = (ap_word)((unsigned long long)(v14) * (unsigned long long)(v25) + 127ULL);
    v7 = ap_cmov_eq_u16(v7, v4, v30);
    v18 = v26 ^ ap_set(3, 62398);
    v29 = ap_vsub_rep_vi32(v11, v9);
  }
  v34 = (ap_word)((unsigned long long)(v29) * (unsigned long long)(v18) + 255ULL);
  v32 = ap_vmul_rep_vi32(v2, v34);
  for (int i12 = 0; i12 < nlim; i12++) {
    v20 = ap_cmov_gt_i4(v17, v35, v27);
    v1 = ap_slice(v5, 63, 18);
    { ap_u256 w = ap_ld_u256((char *)G + (v15 & 1) * 32); w[0] = v1; ap_st_u256((char *)G + (v14 & 1) * 32, w); v21 = ap_pack_64_16(w); }
    v32 = ap_cmov_ne_u32(v1, v26, v11);
    v27 = ap_vsub_vi8(v16, v6);
    v19 = ap_vsub_rep_vu32(v12, v4);
  }
  v22 = ap_dot_vu32(v1, v11);
  { long long ix = 0; for (int j = 0; j < 15; j++) { v14 = ap_sub_i64(v31, ap_ldpi_i32((char *)G, &ix, 2)); v3 = ap_add_i32(v23, j); } }
  v4 = ap_dot_vi32(v15, v24);
  v3 = (ap_word)((unsigned long long)(v22) * (unsigned long long)(v13) + 100ULL);
  for (int i22 = 0; i22 < nlim; i22++) {
    v6 = ap_ld_be32((char *)G + (((v13 & 7) * 8) + 0));
    v24 = ap_abs_vu8(v30);
    ap_st_i64((char *)G + ((v9 & 3) * 8 + 0), v0);
    v13 = ap_xnor_u16(v33, v6);
    v5 = ap_vmul_rep_vi32(v25, v13);
    ap_st_u64((char *)G + ((v5 & 7) * 8 + 0), v10);
    v29 = ap_addi_u32(v24, 5);
    v14 = ap_vreduce_min_vu8(v12);
    v34 = ap_vreduce_min_vi32(v12);
    ;
  }
  v0 = ap_shl_i32(v26, (v20) & 7);
  { long long ix = 0; for (int j = 0; j < 7; j++) { v23 = ap_mul_i64(v20, ap_ldpi_i64((char *)G, &ix, 2)); v21 = ap_add_i32(v16, j); } }
  v23 = ap_vsub_rep_vi32(v10, v14);
  v9 = ap_dot_vi16(v33, v28);
  v11 = ap_shr_i64(v25, (v27) & 7);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29; OUT[30] = v30; OUT[31] = v31; OUT[32] = v32; OUT[33] = v33; OUT[34] = v34; OUT[35] = v35;
  OUT[36] = q0[0] ^ q1[1]; OUT[37] = q2[0] ^ (q3[1] >> 3); return 0; }
