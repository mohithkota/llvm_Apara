#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[34]; int nloop = 3, nlim = 4;
static const long long INIT[46] = {-5,(long long)0x58043666ed60f364ULL,(long long)0xf94ecf6804c66342ULL,(long long)0x71d81316d8f089c7ULL,57,(long long)0x544cefd37f75b7e0ULL,255,(long long)0x33080f0ebaff0221ULL,(long long)0x382db6962ba1ae10ULL,(long long)0xac9d32b76876a0d1ULL,276,(long long)0xac811eaf8b2b5909ULL,(long long)0x830b46ac473d0ab8ULL,120,183,(long long)0x4e9d2c57c0983b6dULL,182,(long long)0xd933a5c99e321a50ULL,-199,76,-30,(long long)0xcd4cd58f57368a18ULL,(long long)0x29cee26c65da283bULL,(long long)0x6d0e7b78a7c4c9c1ULL,(long long)0x9e12e819ef6ee5c7ULL,28,-90,-285,-278,(long long)0xe90ff1b26a12de8fULL,(long long)0x269926f06fba26bfULL,(long long)0xf5afaf22026db6cfULL,-251,15,(long long)0xa0bcf6ddf0e1eb8eULL,(long long)0xf2edfb370efbee9cULL,(long long)0x223f437c3cef810ULL,(long long)0x72f8658bb73f1927ULL,(long long)0x71612ef10d75ca1ULL,-37,(long long)0x31e92aaa207acc68ULL,(long long)0xd810258a2a5b85b5ULL,(long long)0x60dae1e4c894f7d2ULL,-94,(long long)0xe052b669de4b37acULL,(long long)0x555aee98f17cb3a8ULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v19 = (ap_word)((unsigned long long)(v3) * (unsigned long long)(v25) + 65535ULL);
  v28 = ap_shr_i4(v10, (v13) & 7);
  ap_st_u8((char *)G + ((v13 & 15) * 8 + 1), v13);
  for (int i3 = 0; i3 < nlim; i3++) {
    v4 = ap_slice(v5, 49, 8);
    v20 = ap_shr_u8(v16, (v2) & 7);
    ;
  }
  v14 = ap_ld_be32((char *)G + (((v18 & 7) * 8) + 0));
  q1 = ap_ld_u128((char *)G + (v27 & 3) * 16);
  v1 = ap_slice(v20, 21, 5);
  v9 = ap_slice(v1, 59, 44);
  if (v9 < 0) {
    v3 = ap_mul_i32(v25, v8);
  } else {
    q0 = ap_ld_u128((char *)G + (v4 & 3) * 16);
    v7 = ap_vadd_rep_vi16(v29, v20);
  }
  v9 = ap_dot_vu8(v6, v21);
  if (v5 > 5) {
    v6 = ap_sub_i32(v4, v1);
    v24 = ap_div_u4(v21, ((v10) & 7) | 1);
  } else {
    v25 = ap_sub_u4(v23, v23);
    v21 = ap_vmul_rep_vi8(v11, v9);
    v3 = ap_ld_be64((char *)G + (((v4 & 7) * 8) + 0));
  }
  v10 = ap_ld_i32((char *)G + ((v14 & 3) * 8 + 0));
  v22 = (ap_word)((unsigned long long)(v24) * (unsigned long long)(v6) + 5ULL);
  v26 = ap_vsub_rep_vu16(v1, v6);
  v10 = ap_addi_u4(v16, 100);
  v28 = ap_dot_acc_vu4(v7, v26, v7);
  v15 = ap_addi_i32(v20, 100);
  v24 = ap_sub_u8(v4, v0);
  v19 = ap_vcast_vu32_from_vi32(v20);
  v7 = ap_cmov_eq_i64(v2, v21, v25);
  for (int i27 = 0; i27 < nlim; i27++) {
    v17 = ap_xor_i16(v14, v5);
    v1 = ap_mul_i4(v16, v12);
    v16 = ap_add_i8(v21, v12);
  }
  if ((v19 & 7) == 0) { v23 = ap_add_i64(v8, v23); } else { v8 = ap_xor_i64(v23, v0); }
  v24 = ap_or_i8(v27, v22);
  for (int i32 = 0; i32 < 3; i32++) {
    v21 = ap_dot_vi16(v6, v10);
    { ap_u256 w = ap_ld_u256((char *)G + (v21 & 1) * 32); w[1] = v6; ap_st_u256((char *)G + (v24 & 1) * 32, w); v10 = ap_pack_64_16(w); }
    v0 = ap_and_i32(v12, v5);
    v8 = ap_vadd_vu16(v18, v23);
    v7 = ap_pack_64_32(v24, v14);
    v11 = ap_vreduce_add_vi16(v25);
  }
  if (v18 == -5) {
    q0[1] = v2; v7 = ap_xor_i64(q2[0], v4);
    v19 = ap_nand_i32(v26, v0);
  } else {
    v8 = ap_ld_i64((char *)G + ((v23 & 15) * 8 + 0));
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
