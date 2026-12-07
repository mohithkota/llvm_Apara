#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[34]; int nloop = 33, nlim = 26;
static const long long INIT[46] = {-68,(long long)0x100fc3c2722e9781ULL,(long long)0x5325e0567edb74c0ULL,-281,(long long)0xa294d6235dd1cafULL,112,(long long)0x14df700e7e8f16c7ULL,-12,-99,(long long)0x949f1238d0e77259ULL,-136,(long long)0x5ec8ebc3456b7012ULL,-290,(long long)0x673f92bcdcbf1a14ULL,-286,112,(long long)0x985b73b0d7da307bULL,(long long)0x42c88bc5880e3a69ULL,31,(long long)0x3396f969a1f454f6ULL,(long long)0xc1216fc732b37ca2ULL,(long long)0x50e9bdb83b153a40ULL,(long long)0x748cf2c35ab696beULL,75,(long long)0x5f7808c7fec46a73ULL,(long long)0x6a9479f2ef3687d9ULL,(long long)0xb386a7ed0f1a59f7ULL,(long long)0x9c8e50bb0267b887ULL,254,(long long)0xc87faf379d43e8aeULL,(long long)0x28d38c4b022e9dbcULL,(long long)0x86210ef058414549ULL,(long long)0x124caea56af1b044ULL,147,(long long)0x4f45078de3b81062ULL,(long long)0x6cf7ea0c0de865fbULL,(long long)0xc43fb1c1b46d4a17ULL,-12,234,208,(long long)0x8e7d58ee336f34aaULL,-47,(long long)0xf0b2c90a96cc9857ULL,(long long)0x9106c492c97f0c1eULL,-56,-55};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_nor_i32(v0, v2);
  v1 = ap_add_u4(v1, v0);
  v0 = ap_xor_i8(v0, v3);
  v2 = ap_or_i8(v1, v3);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_add_u32(v1, v1);
  v0 = ap_add_i8(v1, v1);
  v1 = ap_sub_u8(v2, v0);
  v2 = ap_sub_i16(v2, v3);
  v1 = ap_nand_u8(v3, v3);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v5 = ap_dot_acc_vi4(v1, v29, v25);
  v4 = ap_xor_u16(v9, v2);
  if ((v24 & 1) == 1) { v14 = ap_add_i64(v21, v25); } else { v8 = ap_xor_i64(v22, v3); }
  v24 = ap_vreduce_max_vu32(v10);
  v19 = ap_abs_vi4(v12);
  v24 = ap_slice(v6, 46, 6);
  ap_st_u8((char *)G + ((v14 & 3) * 8 + 7), v0);
  for (int i7 = 0; i7 < nlim; i7++) {
    { ap_u256 w = ap_ld_u256((char *)G + (v16 & 1) * 32); w[2] = v15; ap_st_u256((char *)G + (v3 & 1) * 32, w); v8 = ap_pack_64_16(w); }
    v13 = ap_or_u16(v15, v29);
    v23 = ap_shl_i8(v3, (v3) & 7);
    v1 = ap_ld_i64((char *)G + ((v17 & 7) * 8 + 0));
    { ap_u256 w = ap_ld_u256((char *)G + (v20 & 1) * 32); w[2] = v13; ap_st_u256((char *)G + (v26 & 1) * 32, w); v18 = ap_pack_64_16(w); }
    v18 = ap_vmul_vi16(v17, v9);
    ;
  }
  v24 = ap_cmov_ge_i4(v11, v20, v15);
  ap_st_u128((char *)G + (v15 & 3) * 16, q0);
  v4 = ap_vreduce_add_vi32(v25);
  v1 = ap_nor_i64(v22, v4);
  for (int i17 = 0; i17 < 16; i17++) {
    v21 = v24 ^ ap_set(7, 50272);
    v7 = ap_mul_u64(v2, v14);
    v4 = ap_vcast_vu8_from_vi8(v25);
    v5 = ap_dot_acc_vi32(v4, v27, v19);
    v21 = ap_dot_acc_vi16(v12, v22, v12);
    v8 = ap_pack_64_32(v24, v6);
    v16 = ap_vreduce_max_vu32(v6);
    v15 = ap_mul_i8(v11, v24);
    v5 = ap_vmul_vi16(v25, v23);
  }
  for (int i26 = 0; i26 < nloop; i26++) {
    { ap_u256 w = ap_ld_u256((char *)G + (v23 & 1) * 32); w[0] = v24; ap_st_u256((char *)G + (v13 & 1) * 32, w); v19 = ap_pack_64_16(w); }
    v9 = ap_nand_u8(v6, v7);
    v20 = ap_div_u16(v9, ((v21) & 7) | 1);
    v18 = ap_ld_u64((char *)G + ((v20 & 7) * 8 + 0));
    v8 = ap_xor_i16(v13, v8);
    v11 = ap_cmov_ne_u16(v10, v24, v9);
    v10 = ap_pack_64_32(v15, v25);
    v23 = ap_ld_u16((char *)G + ((v25 & 3) * 8 + 6));
    v22 = ap_xor_u8(v24, v8);
  }
  v24 = ap_slice(v9, 40, 26);
  v16 = ap_div_u8(v25, ((v17) & 7) | 1);
  v14 = ap_dot_vu16(v4, v15);
  v24 = ap_vreduce_max_vu16(v19);
  v17 = ap_vreduce_min_vu8(v26);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
