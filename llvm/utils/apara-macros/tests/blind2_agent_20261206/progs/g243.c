#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[34]; int nloop = 36, nlim = 3;
static const long long INIT[46] = {(long long)0x2a9158df4e69603eULL,(long long)0x1b9ede8c00f27248ULL,(long long)0x92f973f650621f37ULL,-84,(long long)0xa4acb19993afe345ULL,(long long)0x28def7fd83a48e48ULL,281,-109,-74,-193,(long long)0x2787bdecb2267b76ULL,(long long)0x6570a6f533015854ULL,(long long)0x2eddc78726fc500cULL,-203,(long long)0x47b7a2b297e4ff37ULL,173,256,-297,-129,(long long)0x948ed81211a19f4eULL,230,-251,(long long)0xec7caee1ea3c7081ULL,-291,-229,(long long)0x75681152affbc4dcULL,(long long)0x623858be4ad39512ULL,(long long)0x5a201bd2e66323e2ULL,(long long)0x555df0bf188eba66ULL,-125,32,-127,(long long)0xbb7509d7a7255b39ULL,133,104,(long long)0x3cb903c6188b4ed6ULL,124,-219,(long long)0xa677a2607f24a74ULL,216,(long long)0x7d261ff8efaecf5fULL,(long long)0xd56763d675449512ULL,(long long)0xbfea9741cf7759beULL,-300,(long long)0x5578665f5360016bULL,169};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_and_u32(v0, v2);
  v2 = ap_and_u4(v3, v2);
  v0 = ap_sub_u8(v1, v2);
  v3 = ap_or_i64(v3, v3);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < nlim; i0++) {
    v23 = (ap_word)((unsigned long long)(v0) * (unsigned long long)(v10) + 32768ULL);
    v27 = ap_slice(v9, 5, 1);
    v15 = ap_add_i16(v27, v7);
    v26 = ap_vadd_rep_vi32(v25, v26);
    v24 = ap_ld_be64((char *)G + (((v3 & 7) * 8) + 0));
    v9 = ap_nor_i64(v2, v9);
    v4 = ap_addi_i32(v9, 32767);
    ;
  }
  v9 = ap_pack_64_32(v14, v13);
  for (int i8 = 0; i8 < 8; i8++) {
    v5 = ap_cmov_eq_i64(v14, v9, v28);
    v7 = ap_dot_vu32(v28, v1);
    ap_st_u8((char *)G + ((v8 & 3) * 8 + 5), v24);
    v0 = ap_ld_u16((char *)G + ((v19 & 15) * 8 + 0));
    v24 = ap_addi_i4(v1, -305419896);
    v18 = ap_cmov_ne_i8(v17, v26, v27);
    v21 = ap_vmul_rep_vi32(v23, v8);
    v25 = ap_shr_i32(v19, (v0) & 7);
    v5 = ap_vsub_rep_vu16(v8, v0);
    v0 = ap_vcast_vu32_from_vi32(v7);
  }
  { long long ix = 126; for (int j = 0; j < 16; j++) { v17 = ap_add_i64(v0, ap_ldpi_u16((char *)G, &ix, -1)); v2 = ap_xor_i64(v20, j); } }
  for (int i19 = 0; i19 < nloop; i19++) {
    ap_st_u16((char *)G + ((v17 & 7) * 8 + 2), v24);
    if ((v7 & 1) != 0) { v3 = ap_add_i64(v6, v12); } else { v2 = ap_xor_i64(v0, v4); }
    v22 = ap_add_i16(v26, v6);
    v12 = ap_vadd_vu8(v0, v20);
    ;
  }
  v12 = ap_shr_u32(v15, (v1) & 7);
  v15 = ap_pack_64_32(v29, v7);
  v6 = (ap_word)((unsigned long long)(v3) * (unsigned long long)(v9) + 305419896ULL);
  ap_st_u128((char *)G + (v3 & 3) * 16, q2);
  q2[1] = v7; v10 = ap_xor_i64(q0[1], v28);
  v13 = ap_xor_u16(v25, v16);
  v20 = ap_or_u32(v25, v12);
  for (int i30 = 0; i30 < nlim; i30++) {
    ap_st_i16((char *)G + ((v13 & 3) * 8 + 6), v2);
    v7 = ap_vsub_rep_vi32(v10, v27);
    v24 = ap_vcast_vi8_from_vu8(v19);
    v8 = ap_vmul_rep_vu16(v23, v13);
    v27 = ap_cmov_ge_u4(v6, v17, v17);
    v2 = ap_ld_u64((char *)G + ((v2 & 7) * 8 + 0));
  }
  v12 = ap_mul_u64(v17, v23);
  for (int i37 = 0; i37 < 16; i37++) {
    v6 = ap_add_i4(v14, v16);
    v1 = (ap_word)((unsigned long long)(v16) * (unsigned long long)(v26) + 305419896ULL);
    v25 = ap_addi_u8(v25, 0);
    v5 = ap_addi_u32(v0, 65535);
    v10 = ap_addi_i8(v12, -100);
    v6 = ap_xor_u4(v11, v22);
    v18 = ap_ld_u32(H + ((v19 & 7) * 4 / 4) * 4);
    { ap_u256 w = ap_ld_u256((char *)G + (v17 & 1) * 32); w[3] = v21; ap_st_u256((char *)G + (v7 & 1) * 32, w); v16 = ap_pack_64_16(w); }
  }
  v12 = (ap_word)((unsigned long long)(v19) * (unsigned long long)(v2) + 1ULL);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
