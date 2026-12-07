#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[28]; int nloop = 11, nlim = 25;
static volatile const long long INIT[40] = {-10,(long long)0x7f7efe7d31ba3121ULL,-42,246,-74,(long long)0x9c01e88468c8abd2ULL,(long long)0xcda5e11956574998ULL,-271,(long long)0xf36941b007c88bbbULL,(long long)0x90472fd6a1398b48ULL,(long long)0xfde4f83412700b4eULL,(long long)0x6f051ccc3fea416fULL,175,87,(long long)0x5de9218be0b55b79ULL,(long long)0xd1568e529b8d23ULL,276,(long long)0xa6c2945709631ca5ULL,-143,192,(long long)0xc89a85c175f91dfeULL,113,(long long)0x6dcbe2647559fdebULL,(long long)0x861c8ad9f5bfbf7bULL,(long long)0xbde7a287429fa4e4ULL,(long long)0xc8f2df2ea2d7e38ULL,(long long)0x8e39e32a8b93f0e9ULL,90,(long long)0x72bea23a6cfed8e6ULL,(long long)0x7c2c06be4e1f0adfULL,(long long)0xeb8cc46507616d7eULL,(long long)0xc80916e4028b2bbdULL,(long long)0x79f9ed6c6c56c748ULL,(long long)0x7611fa950c66713aULL,-207,11,(long long)0x194cebcd161a5739ULL,(long long)0x70e90072d918dcf6ULL,-145,(long long)0xcb8515469145f126ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_xor_u64(v2, v1);
  v0 = ap_mul_u8(v3, v0);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_nor_u8(v1, v0);
  v2 = ap_xnor_u4(v2, v0);
  v0 = ap_mul_i16(v0, v3);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v23 = ap_vreduce_mul_vu32(v8);
  for (int i1 = 0; i1 < nlim; i1++) {
    v12 = h0(v3, v20);
    v4 = ap_vreduce_min_vi8(v17);
    v19 = ap_mul_u4(v4, v6);
    v18 = ap_nor_u4(v14, v11);
    v4 = ap_add_i64(v20, v4);
    v0 = ap_abs_vi16(v14);
    v15 = ap_dot_vu16(v18, v6);
    ;
  }
  for (int i8 = 0; i8 < nloop; i8++) {
    v6 = ap_vcast_vi32_from_vu32(v21);
    q0 = ap_ld_u128((char *)G + (v3 & 3) * 16);
    v13 = ap_ld_be64((char *)G + (((v11 & 7) * 8) + 0));
    v23 = ap_dot_acc_vu32(v3, v21, v17);
    v0 = ap_vcast_vi8_from_vu8(v16);
    ;
  }
  for (int i13 = 0; i13 < nloop; i13++) {
    v17 = ap_vadd_rep_vi16(v19, v19);
    v7 = ap_add_i16(v23, v19);
    v5 = v19 ^ ap_set(0, 9270);
    v2 = ap_xnor_i4(v8, v18);
    v0 = ap_slice(v18, 23, 11);
    v21 = ap_vmul_vu8(v7, v19);
    v19 = ap_cmov_ne_i16(v22, v4, v14);
    v20 = ap_addi_i32(v23, 5);
    q2 = ap_ld_u128((char *)G + (v4 & 3) * 16);
    v17 = ap_slice(v20, 9, 9);
  }
  v0 = ap_pack_64_32(v21, v13);
  v23 = ap_dot_vi4(v5, v12);
  { long long ix = 0; for (int j = 0; j < 16; j++) { v1 = ap_sub_i64(v9, ap_ldpi_i16((char *)G, &ix, 3)); v6 = ap_add_i32(v0, j); } }
  for (int i26 = 0; i26 < nloop; i26++) {
    v15 = ap_shr_i64(v6, (v21) & 7);
    v1 = ap_dot_acc_vi16(v22, v0, v19);
    v23 = ap_xor_u8(v13, v8);
    if ((v4 & 3) != 0) { v23 = ap_add_i64(v20, v1); } else { v2 = ap_xor_i64(v23, v18); }
    v2 = ap_nor_u8(v18, v15);
    v13 = ap_dot_vu4(v21, v4);
    v18 = ap_nor_u8(v17, v2);
    v3 = ap_vreduce_add_vi8(v21);
    q0[0] = v16; v5 = ap_xor_i64(q2[0], v15);
    ;
  }
  v10 = ap_shr_u64(v15, (v8) & 7);
  v6 = ap_addi_u8(v16, 127);
  { long long ix = 127; for (int j = 0; j < 29; j++) { v12 = ap_mul_i64(v20, ap_ldpi_i8((char *)G, &ix, -2)); v12 = ap_xor_i64(v11, j); } }
  for (int i38 = 0; i38 < nlim; i38++) {
    ap_st_u64((char *)G + ((v12 & 3) * 8 + 0), v19);
    v5 = ap_slice(v19, 12, 10);
    v4 = ap_vadd_rep_vu8(v13, v12);
    ap_st_u64((char *)G + ((v1 & 7) * 8 + 0), v22);
    v23 = ap_cmov_ne_i4(v13, v6, v16);
    ;
  }
  v19 = ap_vreduce_min_vu8(v13);
  ap_st_i8((char *)G + ((v6 & 15) * 8 + 1), v18);
  { long long ix = 0; for (int j = 0; j < 12; j++) { v14 = ap_mul_i64(v3, ap_ldpi_u8((char *)G, &ix, 3)); v13 = ap_add_i32(v23, j); } }
  v17 = ap_dot_acc_vu16(v21, v0, v12);
  for (int i47 = 0; i47 < 33; i47++) {
    v8 = ap_vcast_vu32_from_vi32(v0);
    v8 = ap_shr_i32(v1, (v20) & 7);
    v9 = ap_dot_acc_vu4(v18, v14, v8);
    v18 = (ap_word)((unsigned long long)(v8) * (unsigned long long)(v23) + 100ULL);
    v21 = ap_ld_u8((char *)G + ((v9 & 7) * 8 + 0));
    v2 = ap_nor_u32(v3, v7);
    v16 = ap_mul_i32(v2, v6);
    v15 = ap_nor_i32(v16, v12);
    v16 = ap_xor_u16(v19, v1);
    v9 = ap_div_u16(v15, ((v19) & 7) | 1);
    ;
  }
  q2 = ap_ld_u128((char *)G + (v21 & 3) * 16);
  v19 = ap_add_i8(v7, v6);
  ap_st_i32((char *)G + ((v1 & 3) * 8 + 4), v21);
  v2 = ap_div_i8(v1, ((v11) & 7) | 1);
  v22 = ap_addi_u32(v15, -1);
  v22 = ap_ld_be64((char *)G + (((v5 & 7) * 8) + 0));
  v11 = ap_vreduce_min_vi4(v20);
  v12 = ap_slice(v15, 56, 2);
  v19 = ap_cmov_ne_i4(v21, v12, v15);
  v11 = ap_mul_i16(v0, v6);
  { long long ix = 0; for (int j = 0; j < 3; j++) { v7 = ap_xor_i64(v2, ap_ldpi_u8((char *)G, &ix, 3)); v15 = ap_xor_i64(v3, j); } }
  v12 = ap_and_i64(v18, v2);
  v9 = ap_nor_i64(v8, v17);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
