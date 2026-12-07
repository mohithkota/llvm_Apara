#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[34]; int nloop = 19, nlim = 22;
static const long long INIT[46] = {(long long)0x8d6c9c24bd111d2dULL,264,(long long)0xbe87d810d1f09476ULL,73,(long long)0x8f3c081189964b4fULL,(long long)0x5f6a5c9831f46113ULL,(long long)0x798d4913b868730cULL,(long long)0xcb114ae0ce2a17afULL,(long long)0xb6399f3d0f6080adULL,197,(long long)0x536a26484af7129eULL,(long long)0x60ead434ada0a1c7ULL,(long long)0x7e31e61a185db2a7ULL,122,(long long)0xba7e9cb78944a3d5ULL,-237,(long long)0xd7eb2a4a4d476665ULL,15,88,80,(long long)0x10b79cbc813149b7ULL,(long long)0x2b5751f04409a161ULL,-19,-67,-63,(long long)0x81de9aec4085c506ULL,196,(long long)0x69184cd92f4ddd52ULL,(long long)0xb9e106a062cd5a6eULL,-108,(long long)0x83de0ac61f307d9dULL,-197,(long long)0x66ad94781eb0c816ULL,(long long)0x4d3e6dfb92d3268cULL,117,(long long)0xbc59e7f66bf90e0fULL,(long long)0xb78794e5928549d1ULL,(long long)0x3ca9c30815f5043bULL,(long long)0xd8706132ec5ae30cULL,(long long)0x50b0a5ef41beca24ULL,-215,(long long)0xea6481499d116797ULL,(long long)0x3f5e0bff0c7e80bULL,-231,127,(long long)0x9b5b712b9096386eULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < nlim; i0++) {
    v4 = ap_dot_vi8(v20, v24);
    v7 = ap_or_u64(v15, v0);
    v13 = ap_vsub_rep_vu32(v26, v18);
    v23 = ap_cmov_gt_i16(v21, v20, v9);
    v15 = ap_cmov_le_i32(v26, v27, v29);
    v18 = ap_add_i64(v19, v23);
    v0 = (ap_word)((unsigned long long)(v20) * (unsigned long long)(v7) + 100ULL);
    v1 = ap_div_i64(v21, ((v29) & 7) | 1);
  }
  v11 = ap_xnor_u32(v17, v15);
  v8 = ap_ld_be64((char *)G + (((v14 & 7) * 8) + 0));
  v12 = ap_vadd_rep_vi16(v18, v27);
  for (int i11 = 0; i11 < nlim; i11++) {
    v8 = ap_vreduce_min_vi16(v22);
    v4 = ap_cmov_le_i4(v10, v19, v1);
    v9 = ap_addi_i32(v2, 255);
    v15 = ap_and_i32(v21, v1);
    v16 = ap_vmul_rep_vu16(v4, v24);
    v13 = (ap_word)((unsigned long long)(v16) * (unsigned long long)(v4) + 65535ULL);
    v20 = ap_nor_i8(v14, v26);
    v0 = ap_cmov_gt_i64(v18, v15, v1);
    v26 = ap_vreduce_add_vu8(v19);
    v4 = (ap_word)((unsigned long long)(v19) * (unsigned long long)(v23) + 127ULL);
  }
  v28 = ap_vsub_rep_vu32(v2, v20);
  v13 = (ap_word)((unsigned long long)(v2) * (unsigned long long)(v16) + 127ULL);
  for (int i23 = 0; i23 < nlim; i23++) {
    v27 = (ap_word)((unsigned long long)(v25) * (unsigned long long)(v16) + 255ULL);
    v17 = ap_or_i32(v18, v28);
    v12 = ap_cmov_lt_u16(v6, v24, v8);
    v20 = ap_add_u64(v18, v2);
    v27 = ap_cmov_ne_i16(v29, v18, v12);
    v29 = ap_abs_vu16(v7);
    v10 = ap_mul_u8(v6, v3);
    v5 = (ap_word)((unsigned long long)(v27) * (unsigned long long)(v13) + 32768ULL);
    v4 = ap_vadd_vi8(v3, v6);
  }
  v28 = ap_shr_u16(v2, (v15) & 7);
  v2 = ap_vsub_vu16(v14, v3);
  v21 = ap_and_i32(v9, v9);
  v25 = ap_mul_i8(v16, v12);
  for (int i36 = 0; i36 < nlim; i36++) {
    v10 = ap_or_u32(v3, v13);
    v18 = ap_vreduce_max_vi32(v7);
    v14 = ap_cmov_gt_u4(v21, v0, v4);
    v6 = ap_addi_u16(v9, 100);
    v4 = (ap_word)((unsigned long long)(v7) * (unsigned long long)(v20) + 127ULL);
    v0 = ap_cmov_gt_u4(v0, v8, v29);
    v21 = ap_div_u8(v28, ((v16) & 7) | 1);
    v2 = ap_cmov_gt_i8(v26, v10, v5);
    v0 = ap_abs_vi32(v18);
    v23 = ap_shl_u64(v17, (v0) & 7);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
