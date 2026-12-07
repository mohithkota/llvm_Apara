#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[28]; int nloop = 4, nlim = 3;
static const long long INIT[40] = {(long long)0x309d6b79965eda32ULL,(long long)0x79cb9e86830c71c2ULL,-110,(long long)0x244caf9c4dabb481ULL,(long long)0xe3eff9c0cf44dd3fULL,-258,(long long)0xf6fa5db8656abd72ULL,(long long)0x9d95847ebd299753ULL,-285,-236,(long long)0xe12b2b8f30b17d0bULL,(long long)0xc7321cc007b37e14ULL,(long long)0x97491e2370c6a5b8ULL,231,(long long)0x7ff122294b4d8474ULL,(long long)0x7513923715c1d2dfULL,116,-215,22,225,(long long)0x902a174f11fa2ac0ULL,110,(long long)0x62f28d1a4a789cb3ULL,(long long)0xd8e94b150452ef05ULL,-82,(long long)0xd650372e90794dfULL,(long long)0xb57a6a1dfaf8cda9ULL,(long long)0x90f5380e12b2a414ULL,-24,(long long)0x552454f14fab6f3eULL,(long long)0xc20ef16468f918d8ULL,-163,(long long)0x2cdf2af19de2bc1ULL,(long long)0x7ca07386cc099a1eULL,(long long)0x303a07b28f2df760ULL,(long long)0xfc3b66fa30d0b194ULL,-166,(long long)0x1dd377bf623d8eb7ULL,(long long)0x367e5d6dfd741069ULL,(long long)0xf88ece64dd44fd36ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_add_i32(v1, v3);
  v2 = ap_mul_i32(v3, v2);
  v1 = ap_or_u8(v0, v0);
  v1 = ap_and_i4(v2, v2);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_mul_u8(v1, v1);
  v3 = ap_and_i32(v1, v1);
  v0 = ap_sub_u8(v0, v0);
  v3 = ap_xnor_i64(v1, v3);
  v1 = ap_nand_i64(v1, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  ap_st_i16((char *)G + ((v8 & 3) * 8 + 2), v23);
  for (int i1 = 0; i1 < nlim; i1++) {
    v5 = ap_addi_i4(v9, -100);
    v4 = ap_dot_vi16(v14, v10);
    v0 = ap_slice(v15, 17, 1);
    v22 = ap_ld_be64((char *)G + (((v1 & 7) * 8) + 0));
    v2 = ap_sub_u16(v23, v9);
    ;
  }
  v23 = ap_xnor_u4(v1, v23);
  v2 = ap_xor_u4(v21, v15);
  ap_st_u32((char *)G + ((v0 & 7) * 8 + 0), v19);
  v2 = ap_vsub_rep_vi8(v2, v2);
  v13 = ap_nor_i64(v23, v10);
  v14 = ap_vcast_vi32_from_vu32(v14);
  v2 = ap_dot_vi4(v15, v0);
  v15 = ap_pack_64_32(v19, v21);
  v11 = ap_addi_i4(v9, -1);
  v21 = ap_mul_u4(v14, v15);
  v20 = ap_shr_i32(v13, (v6) & 7);
  v6 = ap_vmul_vu16(v4, v4);
  v3 = ap_ld_i8((char *)G + ((v8 & 3) * 8 + 0));
  v13 = ap_div_i32(v12, ((v20) & 7) | 1);
  v22 = v19 ^ ap_set(7, 41988);
  for (int i21 = 0; i21 < nlim; i21++) {
    v11 = ap_or_u64(v9, v20);
    v6 = ap_ld_i8((char *)G + ((v12 & 7) * 8 + 0));
    v4 = ap_or_i32(v1, v20);
    v20 = ap_sub_u32(v20, v11);
    q1[0] = v15; v8 = ap_xor_i64(q1[0], v15);
    v8 = ap_dot_vi4(v11, v17);
  }
  v22 = ap_cmov_ge_i16(v7, v2, v13);
  v14 = ap_vcast_vu8_from_vi8(v14);
  ap_st_i8((char *)G + ((v12 & 15) * 8 + 5), v14);
  v3 = h0(v6, v7);
  v9 = h1(v8, v22);
  v14 = ap_shl_i4(v10, (v17) & 7);
  v6 = ap_div_i4(v2, ((v13) & 7) | 1);
  v15 = ap_xor_i16(v4, v16);
  v15 = ap_dot_acc_vu32(v18, v22, v2);
  v23 = ap_vmul_vu16(v17, v20);
  v12 = ap_dot_vu4(v19, v6);
  v8 = ap_xnor_u32(v18, v15);
  v0 = ap_dot_acc_vi4(v17, v1, v16);
  v22 = ap_dot_vi8(v5, v2);
  v15 = ap_vreduce_min_vu16(v4);
  v15 = ap_ld_be64((char *)G + (((v3 & 7) * 8) + 0));
  v22 = ap_cmov_gt_i64(v0, v1, v6);
  v23 = ap_or_u4(v11, v7);
  v19 = ap_sub_u32(v8, v22);
  v20 = ap_dot_vu16(v13, v16);
  v17 = ap_dot_acc_vi32(v19, v18, v4);
  v11 = (ap_word)((unsigned long long)(v5) * (unsigned long long)(v10) + 32767ULL);
  q1 = ap_ld_u128((char *)G + (v6 & 3) * 16);
  v23 = ap_and_i16(v2, v8);
  v22 = ap_vsub_rep_vu8(v4, v6);
  v0 = ap_pack_64_32(v3, v6);
  v22 = ap_shr_i8(v16, (v20) & 7);
  v15 = ap_dot_acc_vi32(v3, v0, v1);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
