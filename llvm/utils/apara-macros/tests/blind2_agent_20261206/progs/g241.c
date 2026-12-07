#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[34]; int nloop = 31, nlim = 4;
static const long long INIT[46] = {(long long)0xdf3f82fca646f34bULL,(long long)0xa11fb46b2a23096eULL,(long long)0xbd36b7194474d9b1ULL,(long long)0xa41e14a9236e03f1ULL,-128,-61,(long long)0xf6ebc8ec801cde02ULL,(long long)0x5b47113d892d2fb1ULL,(long long)0xf129a3010debbaf4ULL,-201,-164,(long long)0xe7a8391c2c901744ULL,50,(long long)0xc7cc9390878ce71ULL,(long long)0x1b065b9169b44caULL,(long long)0x8eefb5f7b7757d13ULL,55,237,-117,(long long)0x7b11a5c792a34884ULL,-13,(long long)0x7cef2b305a43f90eULL,(long long)0x1c5e494d76902b64ULL,(long long)0x550f5106b0e2dd24ULL,(long long)0xfcb01b445b352f8eULL,-40,188,-176,-90,(long long)0x6ac13db8c109283dULL,221,29,-172,(long long)0x17c3745f445601cULL,(long long)0xc88659917c0c2459ULL,(long long)0x9d3ef72f39044217ULL,(long long)0x724ff33d5c9b257eULL,(long long)0x6150a03216477e6cULL,(long long)0x610afb3de1a65aaeULL,(long long)0xd4879b4a325172b4ULL,(long long)0x1e25bde93ab8475fULL,-38,95,(long long)0xb4c0769c9fc6fb60ULL,233,(long long)0xe94ff69fbc8e4410ULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v12 = ap_add_i8(v24, v5);
  for (int i1 = 0; i1 < nloop; i1++) {
    v11 = ap_nand_i64(v11, v29);
    v11 = ap_vadd_rep_vi8(v15, v25);
    v4 = ap_ld_be32((char *)G + (((v9 & 7) * 8) + 0));
    v7 = ap_addi_i4(v28, 128);
    v23 = ap_vmul_vi8(v10, v0);
    v2 = ap_vsub_vu16(v11, v18);
    v21 = ap_slice(v27, 56, 31);
    v3 = ap_cmov_eq_i32(v4, v21, v3);
  }
  { long long ix = 0; for (int j = 0; j < 30; j++) { v4 = ap_xor_i64(v13, ap_ldpi_i8((char *)G, &ix, 1)); v8 = ap_add_i32(v23, j); } }
  v9 = ap_nand_i32(v7, v25);
  { long long ix = 127; for (int j = 0; j < 16; j++) { v11 = ap_add_i64(v5, ap_ldpi_u8((char *)G, &ix, -1)); v1 = ap_xor_i64(v26, j); } }
  for (int i12 = 0; i12 < 16; i12++) {
    v15 = ap_slice(v20, 10, 5);
    { ap_u256 w = ap_ld_u256((char *)G + (v15 & 1) * 32); w[3] = v10; ap_st_u256((char *)G + (v11 & 1) * 32, w); v11 = ap_pack_64_16(w); }
    v28 = ap_div_i64(v2, ((v23) & 7) | 1);
    v12 = ap_slice(v26, 12, 12);
    q2 = ap_ld_u128((char *)G + (v20 & 3) * 16);
    ;
  }
  v3 = ap_shr_i8(v5, (v29) & 7);
  v0 = ap_shl_u16(v2, (v24) & 7);
  v19 = ap_shl_i16(v5, (v22) & 7);
  v10 = ap_dot_acc_vi8(v13, v22, v3);
  v0 = ap_vadd_rep_vi16(v2, v21);
  for (int i22 = 0; i22 < nloop; i22++) {
    v21 = ap_and_u4(v17, v0);
    ap_st_u8((char *)G + ((v9 & 3) * 8 + 3), v8);
    v20 = ap_shr_u64(v3, (v1) & 7);
    v25 = ap_vcast_vu8_from_vi8(v23);
    v21 = ap_ld_u32((char *)G + ((v0 & 15) * 8 + 0));
    v9 = ap_vcast_vu32_from_vi32(v9);
  }
  for (int i28 = 0; i28 < 16; i28++) {
    v16 = ap_vreduce_add_vu8(v3);
    v24 = ap_div_i4(v28, ((v10) & 7) | 1);
    v10 = ap_ld_be32((char *)G + (((v13 & 7) * 8) + 0));
    v23 = ap_vreduce_add_vi16(v23);
    v6 = ap_xnor_u32(v12, v24);
  }
  v20 = v20 ^ ap_set(4, 32618);
  v12 = (ap_word)((unsigned long long)(v12) * (unsigned long long)(v4) + 1ULL);
  for (int i35 = 0; i35 < 33; i35++) {
    v14 = ap_vreduce_max_vu8(v9);
    v19 = ap_addi_i64(v21, 128);
    v7 = ap_pack_64_32(v9, v0);
    v26 = ap_div_i8(v26, ((v25) & 7) | 1);
  }
  for (int i39 = 0; i39 < nloop; i39++) {
    v29 = ap_sub_i8(v7, v8);
    v15 = (ap_word)((unsigned long long)(v1) * (unsigned long long)(v9) + 1ULL);
    v9 = ap_ld_i8((char *)G + ((v20 & 7) * 8 + 0));
    v0 = ap_slice(v0, 43, 3);
    ap_st_u128((char *)G + (v27 & 3) * 16, q2);
    q0[1] = v25; v23 = ap_xor_i64(q3[1], v8);
    v0 = ap_div_u8(v23, ((v8) & 7) | 1);
    v20 = ap_vreduce_max_vi16(v21);
    v20 = ap_slice(v8, 13, 10);
    v11 = ap_addi_u8(v27, 5);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
