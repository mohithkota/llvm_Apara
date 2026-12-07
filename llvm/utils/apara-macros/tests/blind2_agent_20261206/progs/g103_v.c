#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[28]; int nloop = 22, nlim = 4;
static volatile const long long INIT[40] = {-176,172,-179,(long long)0x38f4d8e221d36294ULL,(long long)0x65457e8f91291c3ULL,(long long)0x1b73de43f6383291ULL,235,(long long)0x68d14742bef127d4ULL,294,124,(long long)0x928fda2ea8419e36ULL,-46,(long long)0x9490d59e33db9d20ULL,(long long)0x9e4b868db17e7e06ULL,(long long)0x403ecc82d35f4a74ULL,-80,240,170,(long long)0x8602391db558af9aULL,(long long)0xd53236b17b483435ULL,(long long)0x8347e3d46b8e4d2dULL,(long long)0x7b318d8e199812f6ULL,-201,-208,(long long)0xfef0f682aaf27299ULL,(long long)0x903476ede9bc9eacULL,-203,-2,(long long)0x98d10c527a3295e5ULL,90,154,(long long)0x108f4951e399e73fULL,(long long)0xb6031c4c75c5ab9ULL,(long long)0xdf6687374bbabfe6ULL,(long long)0x90bd87b53d59c689ULL,(long long)0x3aa318963806acd3ULL,-143,(long long)0xab858283a572befeULL,(long long)0x744cec717a356eaeULL,(long long)0x253874058de67b70ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_xor_i64(v1, v0);
  v0 = ap_nor_i16(v1, v2);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_xor_i16(v2, v0);
  v2 = ap_mul_u8(v3, v2);
  v3 = ap_nor_i64(v2, v0);
  v3 = ap_xor_u8(v1, v1);
  v0 = ap_xnor_u64(v0, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < nloop; i0++) {
    v20 = v19 ^ ap_set(1, 6865);
    v11 = ap_mul_u32(v1, v17);
    v8 = ap_addi_i32(v13, 305419896);
    v18 = ap_or_u8(v15, v9);
    v23 = ap_xnor_u16(v18, v7);
    ap_st_u128((char *)G + (v3 & 3) * 16, q2);
    ;
  }
  v9 = ap_pack_64_32(v2, v15);
  v1 = (ap_word)((unsigned long long)(v21) * (unsigned long long)(v8) + 128ULL);
  for (int i8 = 0; i8 < 8; i8++) {
    v10 = ap_shr_u8(v6, (v3) & 7);
    v22 = ap_xor_u16(v8, v4);
    v22 = ap_vmul_vi32(v21, v8);
    v9 = ap_nor_i8(v21, v9);
    v21 = ap_nand_u4(v23, v16);
    ;
  }
  v4 = ap_dot_vu4(v15, v5);
  v20 = h1(v13, v3);
  { long long ix = 0; for (int j = 0; j < 10; j++) { v1 = ap_add_i64(v14, ap_ldpi_i32((char *)G, &ix, 3)); v17 = ap_add_i32(v11, j); } }
  { long long ix = 127; for (int j = 0; j < 26; j++) { v19 = ap_sub_i64(v11, ap_ldpi_i8((char *)G, &ix, -2)); v21 = ap_add_i32(v6, j); } }
  v22 = ap_vsub_vi16(v9, v18);
  for (int i18 = 0; i18 < nlim; i18++) {
    if ((v9 & 15) == 1) { v17 = ap_add_i64(v5, v14); } else { v21 = ap_xor_i64(v20, v23); }
    v23 = ap_div_i64(v22, ((v20) & 7) | 1);
    v19 = ap_or_i32(v3, v20);
    v1 = ap_vreduce_mul_vu32(v22);
    ;
  }
  v22 = ap_addi_i16(v10, -1);
  v7 = ap_ld_u64((char *)G + ((v0 & 3) * 8 + 0));
  for (int i24 = 0; i24 < nloop; i24++) {
    v22 = ap_addi_i8(v16, 127);
    v4 = ap_vsub_rep_vu8(v19, v0);
    ap_st_i8((char *)G + ((v12 & 15) * 8 + 1), v14);
    v20 = ap_vsub_vi32(v15, v12);
    v7 = ap_nand_i64(v23, v22);
    v18 = ap_mul_i8(v9, v6);
    q0[0] = v21; v18 = ap_xor_i64(q3[1], v0);
    v23 = ap_dot_vu8(v13, v18);
    v9 = ap_vmul_rep_vu32(v0, v10);
    v8 = (ap_word)((unsigned long long)(v4) * (unsigned long long)(v12) + 65535ULL);
    ;
  }
  v23 = ap_dot_vi16(v12, v4);
  for (int i35 = 0; i35 < nlim; i35++) {
    v3 = ap_or_u4(v23, v21);
    v13 = ap_ld_u64((char *)G + ((v22 & 15) * 8 + 0));
    ap_st_u32((char *)G + ((v21 & 15) * 8 + 4), v5);
    v10 = ap_nand_u64(v0, v18);
    v23 = ap_vcast_vu16_from_vi16(v7);
    v20 = ap_shr_u64(v12, (v17) & 7);
    ap_st_i32((char *)G + ((v23 & 3) * 8 + 0), v12);
    v11 = ap_pack_64_32(v2, v19);
    v16 = ap_pack_64_32(v19, v3);
    ;
  }
  q2 = ap_ld_u128((char *)G + (v5 & 3) * 16);
  v19 = ap_add_i64(v12, v16);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
