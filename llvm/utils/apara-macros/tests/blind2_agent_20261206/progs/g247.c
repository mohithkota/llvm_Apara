#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[28]; int nloop = 10, nlim = 22;
static const long long INIT[40] = {-247,-159,(long long)0x32627d552b6b1f8aULL,(long long)0xa771ef4ff4b39d80ULL,(long long)0xdd5092a0c1d9ada8ULL,131,(long long)0x4a3e2f69210df04bULL,(long long)0x89f94ad416c01a8bULL,-200,(long long)0xf0167e9570a3d1d9ULL,(long long)0x7092590b5b5dadc7ULL,-252,77,-253,(long long)0xa9956b9fffefc845ULL,(long long)0xc3ee5f07f4fa275cULL,204,(long long)0x5582692b01a7395dULL,(long long)0x4e0e62b4347a2dfdULL,-30,232,(long long)0x416e697392b771e4ULL,(long long)0xa4ae71eaf6a50711ULL,(long long)0x7b3b7a7ea000edeaULL,(long long)0x107f924fd5e79e4cULL,-199,78,(long long)0xdbf52dd7193c3734ULL,-101,(long long)0x80586f78a6f8bed4ULL,(long long)0x301c49d110dfe935ULL,152,(long long)0xbd2d4b793cf8bb0dULL,(long long)0xbda1de692d8f354bULL,(long long)0x2922c427de3e5ac3ULL,(long long)0x67bdd5e345027544ULL,(long long)0xcd7f1d038cc313c4ULL,(long long)0xefc2348144e1bb2aULL,(long long)0xdf8016ba6cd990f2ULL,(long long)0x71c4f39a2ae925deULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_mul_i8(v3, v0);
  v1 = ap_and_i8(v0, v0);
  v0 = ap_add_i64(v1, v3);
  v2 = ap_xnor_u16(v2, v3);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < 33; i0++) {
    v21 = ap_add_i32(v8, v4);
    v19 = ap_ld_i16((char *)G + ((v10 & 15) * 8 + 4));
    v13 = ap_pack_64_32(v15, v7);
    v7 = ap_ld_i8((char *)G + ((v3 & 7) * 8 + 0));
    v3 = ap_slice(v12, 59, 21);
    v10 = ap_ld_u32((char *)G + ((v18 & 15) * 8 + 0));
    v20 = ap_vcast_vu32_from_vi32(v3);
    v3 = ap_vcast_vu8_from_vi8(v21);
  }
  for (int i8 = 0; i8 < nloop; i8++) {
    v22 = ap_addi_i32(v12, 128);
    v4 = (ap_word)((unsigned long long)(v13) * (unsigned long long)(v13) + 5ULL);
    v20 = ap_shr_i8(v12, (v0) & 7);
    v7 = (ap_word)((unsigned long long)(v0) * (unsigned long long)(v23) + 0ULL);
    v22 = ap_xnor_i8(v13, v20);
    ;
  }
  v8 = ap_dot_acc_vu32(v12, v21, v13);
  v19 = ap_div_u4(v18, ((v18) & 7) | 1);
  v20 = ap_dot_acc_vu4(v10, v11, v15);
  v4 = ap_cmov_gt_i32(v10, v10, v10);
  v22 = ap_vcast_vu16_from_vi16(v10);
  v18 = ap_mul_u8(v21, v15);
  v13 = ap_pack_64_32(v7, v8);
  v11 = ap_slice(v10, 59, 1);
  for (int i21 = 0; i21 < nlim; i21++) {
    ap_st_i64((char *)G + ((v0 & 7) * 8 + 0), v1);
    v15 = ap_vreduce_min_vi4(v12);
    v20 = ap_vcast_vu8_from_vi8(v22);
    v18 = ap_xnor_i16(v8, v8);
    v12 = ap_nand_i8(v10, v21);
    v2 = ap_abs_vu16(v6);
    v8 = ap_dot_acc_vi16(v19, v6, v1);
    v3 = ap_cmov_le_i32(v15, v18, v18);
    v21 = ap_ld_i16((char *)G + ((v16 & 15) * 8 + 0));
    v21 = ap_nor_u64(v9, v16);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
