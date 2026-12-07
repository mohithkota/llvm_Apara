#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[28]; int nloop = 38, nlim = 6;
static const long long INIT[40] = {284,-199,8,(long long)0x82ced0003327ea28ULL,(long long)0x65af7d6b03d555f8ULL,(long long)0x5b93f10f8b3d9eb3ULL,(long long)0x7b61d1242992d63aULL,29,(long long)0x8bbc942e042b4b80ULL,-241,104,-220,127,(long long)0x93a68889c77808bdULL,(long long)0x39f5bff69434f65eULL,(long long)0xadb932937046fd44ULL,35,-214,(long long)0x4ad1ca562b7a386eULL,(long long)0xeaa02af67e941e6aULL,(long long)0xcda8e71dc78de9ddULL,194,(long long)0x8ffcee33cbf9ab8cULL,(long long)0x4edb756a0081dcfULL,(long long)0x8466ad000bf2d72cULL,(long long)0x163c1b06fc81190aULL,(long long)0x6d1fe52e503f628dULL,(long long)0x2807e68e6bd7a42cULL,-276,(long long)0xd5871cf3733c24aULL,(long long)0x99737e869a1b8c33ULL,(long long)0x974012fd8d64b8a6ULL,53,(long long)0xa37b1b399208835ULL,230,(long long)0x4f1ae58851271df9ULL,(long long)0x3ee52e13431951f9ULL,-233,(long long)0xace9ae9984f4b11bULL,-92};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v23 = ap_or_u32(v13, v10);
  v2 = ap_nor_i16(v13, v12);
  v14 = ap_cmov_eq_u16(v21, v5, v16);
  v23 = ap_vcast_vu8_from_vi8(v18);
  for (int i4 = 0; i4 < nloop; i4++) {
    v14 = ap_addi_u4(v11, 5);
    v7 = ap_vreduce_add_vi16(v6);
    v19 = ap_vsub_vu16(v19, v10);
    v14 = ap_ld_i16((char *)G + ((v5 & 3) * 8 + 0));
    v19 = (ap_word)((unsigned long long)(v21) * (unsigned long long)(v17) + 305419896ULL);
    v12 = (ap_word)((unsigned long long)(v17) * (unsigned long long)(v23) + 32768ULL);
    v23 = ap_vreduce_max_vu8(v22);
    v22 = (ap_word)((unsigned long long)(v7) * (unsigned long long)(v2) + 32767ULL);
    v2 = ap_and_u64(v1, v22);
    ;
  }
  v6 = ap_ld_i64((char *)G + ((v12 & 7) * 8 + 0));
  v17 = ap_ld_i16((char *)G + ((v11 & 15) * 8 + 6));
  v8 = ap_vreduce_max_vu16(v4);
  v4 = ap_cmov_le_i32(v18, v3, v7);
  for (int i17 = 0; i17 < 33; i17++) {
    v23 = ap_xor_u8(v17, v18);
    v14 = ap_vreduce_min_vi16(v5);
    v19 = ap_cmov_lt_i32(v22, v19, v7);
    v22 = ap_shr_u16(v12, (v9) & 7);
    q1 = ap_ld_u128((char *)G + (v17 & 3) * 16);
    v12 = (ap_word)((unsigned long long)(v14) * (unsigned long long)(v2) + 100ULL);
    v15 = ap_slice(v22, 11, 10);
    v15 = (ap_word)((unsigned long long)(v1) * (unsigned long long)(v21) + 1ULL);
    v22 = ap_vreduce_min_vu32(v17);
    v13 = (ap_word)((unsigned long long)(v2) * (unsigned long long)(v2) + 305419896ULL);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
