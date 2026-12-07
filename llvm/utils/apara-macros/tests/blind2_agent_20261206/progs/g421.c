#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[40]; int nloop = 25, nlim = 31;
static const long long INIT[52] = {-14,(long long)0xd2e713e0da23f150ULL,(long long)0x3f706c4598fe22c3ULL,(long long)0x4878fccd1fdf53ebULL,-274,(long long)0xa09f23037e6f44feULL,(long long)0x86cde51b7f2bcdc2ULL,(long long)0x507925fad485060aULL,(long long)0x351ba140b5654d0ULL,(long long)0xe146da7081af5851ULL,(long long)0x818fd8d403dc9fa4ULL,(long long)0x8b5f4fc51523520dULL,15,(long long)0x7c48ac92215bc5b7ULL,(long long)0x76b4ebeeff94e40dULL,30,255,(long long)0x4d92f8db4f3593bbULL,(long long)0x2dcd863a312475bfULL,(long long)0x1d37ce48fc5b58e4ULL,(long long)0x2e22e15eda397bb8ULL,(long long)0x11720905aa77f2f1ULL,(long long)0x190ddd73b2b4a884ULL,(long long)0x5abfd3cf545c7ee8ULL,(long long)0x4089b306d05efbaULL,(long long)0x2c556a74749734b2ULL,(long long)0xbcf22d47b0618ebfULL,-276,(long long)0xc72b8ad9acfb6685ULL,119,(long long)0xe66b3785e882565fULL,-113,(long long)0x592624822a72a7ceULL,(long long)0x1168967b36cbdd4cULL,-216,(long long)0x5d2d41f7e46079aeULL,(long long)0xfbd49485f92d88d6ULL,(long long)0xdde986610442fc69ULL,-234,-48,150,(long long)0xd5375ca4bb2bcb21ULL,196,(long long)0x6acb17462fa5df4bULL,-132,(long long)0x7522c01c3875b3dfULL,(long long)0x8a32b5403f41d2ULL,-72,(long long)0x98168427a26a793aULL,(long long)0x79032f20dddbecaaULL,-285,(long long)0xaac71d969da0b861ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_nand_u4(v0, v2);
  v2 = ap_xnor_u8(v2, v0);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_nand_u4(v3, v1);
  v1 = ap_nand_u64(v2, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29], v30 = INIT[30], v31 = INIT[31], v32 = INIT[32], v33 = INIT[33], v34 = INIT[34], v35 = INIT[35];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v4 = ap_vmul_rep_vu8(v5, v13);
  v17 = ap_vsub_rep_vu8(v3, v25);
  v23 = ap_ld_i32((char *)G + ((v12 & 15) * 8 + 0));
  ap_st_u64((char *)G + ((v30 & 3) * 8 + 0), v10);
  for (int i4 = 0; i4 < 8; i4++) {
    v25 = ap_cmov_lt_i32(v33, v8, v14);
    v3 = ap_vmul_rep_vu8(v0, v34);
    v8 = ap_shr_u16(v0, (v1) & 7);
    v9 = ap_cmov_le_i8(v3, v18, v33);
    v31 = ap_cmov_ge_u32(v32, v15, v11);
    v2 = ap_cmov_ne_u16(v33, v12, v11);
    v19 = ap_vreduce_max_vu8(v2);
    ;
  }
  v8 = ap_vreduce_min_vu16(v10);
  for (int i12 = 0; i12 < nlim; i12++) {
    v17 = (ap_word)((unsigned long long)(v0) * (unsigned long long)(v34) + 1ULL);
    v2 = (ap_word)((unsigned long long)(v5) * (unsigned long long)(v21) + 255ULL);
    v6 = ap_abs_vu4(v13);
    v27 = ap_abs_vi32(v13);
    ;
  }
  for (int i16 = 0; i16 < nloop; i16++) {
    v15 = ap_shr_i4(v24, (v35) & 7);
    v5 = (ap_word)((unsigned long long)(v24) * (unsigned long long)(v22) + 0ULL);
    v7 = ap_cmov_ne_u32(v19, v33, v16);
    v25 = ap_cmov_ne_i8(v4, v3, v8);
    v0 = ap_cmov_eq_i16(v29, v28, v20);
    v30 = (ap_word)((unsigned long long)(v21) * (unsigned long long)(v15) + 100ULL);
    v23 = ap_sub_u32(v0, v7);
    v4 = (ap_word)((unsigned long long)(v26) * (unsigned long long)(v17) + 1ULL);
    v15 = ap_vreduce_min_vi8(v19);
    v26 = ap_vreduce_add_vu4(v12);
  }
  v25 = ap_nand_i32(v9, v15);
  v1 = ap_div_u16(v4, ((v4) & 7) | 1);
  v13 = ap_and_i16(v10, v17);
  v12 = ap_cmov_ge_i16(v9, v26, v25);
  v31 = ap_cmov_ne_i16(v29, v30, v21);
  v35 = ap_ld_i16((char *)G + ((v10 & 15) * 8 + 6));
  v26 = ap_cmov_gt_u4(v9, v24, v12);
  v20 = ap_cmov_eq_u4(v20, v34, v13);
  v25 = (ap_word)((unsigned long long)(v22) * (unsigned long long)(v7) + 305419896ULL);
  for (int i35 = 0; i35 < 33; i35++) {
    v11 = ap_div_u4(v16, ((v9) & 7) | 1);
    v18 = ap_vreduce_max_vi32(v19);
    v17 = ap_mul_i8(v3, v18);
    v11 = ap_vmul_vu8(v24, v18);
    v12 = ap_xnor_u64(v24, v30);
    ;
  }
  v30 = ap_addi_i16(v3, 32767);
  v17 = (ap_word)((unsigned long long)(v32) * (unsigned long long)(v25) + 32767ULL);
  for (int i42 = 0; i42 < nlim; i42++) {
    v28 = ap_cmov_ne_i8(v27, v2, v21);
    v3 = ap_cmov_ne_i32(v23, v13, v27);
    v7 = ap_vmul_rep_vi8(v12, v7);
    v16 = ap_xnor_u4(v12, v10);
    v34 = ap_cmov_eq_u8(v24, v34, v26);
    v35 = ap_nor_u32(v5, v7);
    v35 = ap_addi_i32(v2, 0);
    v22 = ap_addi_i8(v7, 128);
  }
  ap_st_i32((char *)G + ((v28 & 3) * 8 + 0), v26);
  for (int i51 = 0; i51 < 16; i51++) {
    v12 = ap_abs_vu32(v23);
    ap_st_i32((char *)G + ((v32 & 3) * 8 + 0), v27);
    v14 = ap_or_i8(v32, v22);
    v22 = ap_mul_i32(v7, v0);
    v5 = ap_xnor_i32(v1, v34);
  }
  v24 = ap_vreduce_max_vi8(v23);
  for (int i57 = 0; i57 < nloop; i57++) {
    v24 = (ap_word)((unsigned long long)(v9) * (unsigned long long)(v2) + 100ULL);
    v17 = ap_nand_i64(v12, v3);
    v22 = ap_cmov_gt_u4(v10, v11, v7);
    v10 = ap_cmov_eq_i64(v14, v35, v23);
    v16 = ap_add_i32(v23, v11);
    v23 = (ap_word)((unsigned long long)(v27) * (unsigned long long)(v28) + 32768ULL);
    v6 = ap_xor_u8(v7, v33);
    ;
  }
  for (int i64 = 0; i64 < nlim; i64++) {
    v14 = (ap_word)((unsigned long long)(v28) * (unsigned long long)(v13) + 32768ULL);
    v12 = ap_vreduce_min_vu32(v28);
    v14 = ap_addi_u32(v15, -32768);
    v8 = ap_div_u4(v7, ((v21) & 7) | 1);
    v27 = (ap_word)((unsigned long long)(v24) * (unsigned long long)(v27) + 5ULL);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29; OUT[30] = v30; OUT[31] = v31; OUT[32] = v32; OUT[33] = v33; OUT[34] = v34; OUT[35] = v35;
  OUT[36] = q0[0] ^ q1[1]; OUT[37] = q2[0] ^ (q3[1] >> 3); return 0; }
