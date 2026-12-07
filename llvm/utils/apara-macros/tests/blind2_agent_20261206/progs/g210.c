#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[28]; int nloop = 34, nlim = 10;
static const long long INIT[40] = {-4,(long long)0x22bf0230a1357901ULL,(long long)0x7bf5c5e9adadfab8ULL,-173,(long long)0x21640b23733f887bULL,-158,(long long)0x9526650fc749fab8ULL,(long long)0x4852887d12d6ac48ULL,(long long)0x54cef455425577fcULL,-222,(long long)0x8362cdd5512e118dULL,(long long)0xea5ee5f2a536c38eULL,(long long)0x3a317c33a4288d40ULL,(long long)0x3f4a506004f3005cULL,-8,(long long)0xacb867018945c2c3ULL,(long long)0xcc89233d9c8bf41aULL,(long long)0x8b36309da05f36b3ULL,-88,-235,263,(long long)0x878d38ed6a87cfb8ULL,(long long)0x523c459f27510721ULL,(long long)0xd5e2a2b6e925ec03ULL,198,(long long)0x3b2f7aa199e6061aULL,(long long)0xa8e20d21e5e5919ULL,-143,(long long)0xb6cd1e9a443380beULL,(long long)0x9b1a10bd8e0e66ccULL,(long long)0x7b69789cb713225fULL,-283,278,-241,(long long)0xba7e8c6a4a3ca4cdULL,-147,(long long)0xd385297fde14b927ULL,-137,181,142};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v23 = ap_ld_i8((char *)G + ((v23 & 15) * 8 + 0));
  v19 = ap_slice(v10, 41, 38);
  v16 = ap_shr_i16(v16, (v3) & 7);
  v15 = v14 ^ ap_set(6, 13374);
  v20 = ap_xnor_u64(v13, v3);
  v23 = ap_shr_u8(v11, (v7) & 7);
  v13 = ap_vsub_vu8(v3, v2);
  { long long ix = 0; for (int j = 0; j < 29; j++) { v21 = ap_mul_i64(v19, ap_ldpi_u8((char *)G, &ix, 3)); v22 = ap_add_i32(v5, j); } }
  v18 = (ap_word)((unsigned long long)(v21) * (unsigned long long)(v18) + 32768ULL);
  v19 = ap_dot_acc_vi4(v20, v15, v8);
  v1 = ap_vreduce_add_vu32(v11);
  v21 = v6 ^ ap_set(4, 208);
  v20 = ap_addi_u16(v14, -100);
  v10 = ap_cmov_le_u32(v5, v13, v7);
  v7 = ap_div_u8(v21, ((v20) & 7) | 1);
  if ((v6 & 7) != 0) { v11 = ap_add_i64(v12, v2); } else { v22 = ap_xor_i64(v14, v4); }
  { long long ix = 0; for (int j = 0; j < 3; j++) { v15 = ap_xor_i64(v3, ap_ldpi_u16((char *)G, &ix, 2)); v12 = ap_add_i32(v2, j); } }
  v17 = ap_abs_vi4(v16);
  v16 = ap_ld_u32((char *)G + ((v2 & 15) * 8 + 4));
  for (int i19 = 0; i19 < 12; i19++) {
    ap_st_i8((char *)G + ((v1 & 15) * 8 + 6), v20);
    ap_st_i64((char *)G + ((v19 & 7) * 8 + 0), v16);
    ap_st_u32((char *)G + ((v11 & 15) * 8 + 4), v9);
    v15 = ap_add_i16(v18, v22);
    v5 = ap_cmov_gt_i16(v6, v3, v15);
  }
  v10 = ap_vreduce_max_vi4(v9);
  { long long ix = 127; for (int j = 0; j < 8; j++) { v5 = ap_xor_i64(v21, ap_ldpi_u8((char *)G, &ix, -3)); v6 = ap_xor_i64(v16, j); } }
  v18 = ap_or_i4(v10, v3);
  v3 = ap_dot_vi16(v17, v0);
  { int c = 0; while (c < 6 && ap_and_u32(v21, v10) != 0) { v17 = ap_shr_u32(v18, 1); v0 = ap_add_i64(v23, c); c++; } }
  v9 = ap_ld_be32((char *)G + (((v0 & 7) * 8) + 0));
  v20 = ap_cmov_lt_u8(v3, v5, v23);
  v9 = ap_dot_vu32(v8, v5);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
