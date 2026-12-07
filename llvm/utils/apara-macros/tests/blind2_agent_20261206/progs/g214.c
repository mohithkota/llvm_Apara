#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[34]; int nloop = 31, nlim = 26;
static const long long INIT[46] = {(long long)0xc5fa369e8a35a0c0ULL,(long long)0x68ba2c81385f7714ULL,(long long)0xc3232360355b3a34ULL,-212,-21,-249,-68,287,-241,51,76,(long long)0xf4c3d49f6e07754cULL,164,-223,-83,161,(long long)0x1e9d3fcdd4afd5c5ULL,(long long)0xa0c5ea8fef661983ULL,140,(long long)0x950128fb331a6c6cULL,-17,(long long)0xc545810e6093fac2ULL,150,(long long)0x76393e6809c95252ULL,-103,(long long)0x23aad95bb2985d9dULL,225,(long long)0xcc38275d90ee4d7fULL,-300,-84,(long long)0x796ea270b8c59644ULL,79,66,(long long)0x2f7c65017772a684ULL,-256,-89,(long long)0x4ee2c6d7c9e1f195ULL,(long long)0x9eb8ce73fdabe91dULL,-249,-140,(long long)0x15df10fec5aa3bf0ULL,(long long)0xe0784d5c0fe636d0ULL,(long long)0xdbf06118274d81c2ULL,(long long)0x66343b84ee4b3f8eULL,217,-247};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_xor_u8(v3, v3);
  v1 = ap_sub_u4(v1, v0);
  v2 = ap_xnor_u16(v0, v1);
  v3 = ap_nand_u32(v3, v3);
  v2 = ap_or_i16(v1, v2);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_xor_u32(v0, v0);
  v1 = ap_nor_u4(v0, v3);
  v1 = ap_xnor_i4(v3, v2);
  v2 = ap_or_u4(v1, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  q1 = ap_ld_u128((char *)G + (v28 & 3) * 16);
  v18 = ap_dot_acc_vu16(v2, v28, v1);
  v16 = h1(v3, v2);
  { ap_u256 w = ap_ld_u256((char *)G + (v17 & 1) * 32); w[3] = v13; ap_st_u256((char *)G + (v18 & 1) * 32, w); v18 = ap_pack_64_16(w); }
  v24 = ap_vmul_rep_vi32(v2, v7);
  v4 = ap_vreduce_min_vu8(v7);
  v14 = ap_dot_vi32(v7, v27);
  v24 = ap_cmov_eq_u16(v15, v11, v26);
  v8 = ap_cmov_ne_i4(v7, v2, v29);
  v14 = ap_dot_vi8(v16, v27);
  q1 = ap_ld_u128((char *)G + (v6 & 3) * 16);
  for (int i11 = 0; i11 < 8; i11++) {
    v18 = ap_shr_i16(v22, (v20) & 7);
    ap_st_i8((char *)G + ((v29 & 3) * 8 + 1), v0);
    ap_st_i16((char *)G + ((v10 & 3) * 8 + 6), v3);
    v26 = ap_vcast_vi32_from_vu32(v24);
    v1 = ap_dot_vi32(v20, v27);
    v4 = ap_vsub_vi32(v0, v26);
    ;
  }
  v16 = ap_mul_i16(v16, v16);
  v26 = ap_dot_vi4(v18, v0);
  v0 = ap_vreduce_min_vi4(v29);
  for (int i20 = 0; i20 < 16; i20++) {
    v25 = ap_slice(v3, 45, 39);
    v20 = ap_vcast_vu8_from_vi8(v8);
    v18 = ap_dot_vu32(v29, v22);
    ap_st_i8((char *)G + ((v1 & 3) * 8 + 5), v1);
    v1 = ap_dot_acc_vi4(v12, v5, v7);
    v14 = (ap_word)((unsigned long long)(v23) * (unsigned long long)(v11) + 1ULL);
    ;
  }
  v0 = ap_mul_i32(v14, v23);
  ap_st_i16((char *)G + ((v17 & 3) * 8 + 2), v29);
  for (int i28 = 0; i28 < nloop; i28++) {
    v11 = ap_pack_64_32(v1, v27);
    v3 = ap_or_i32(v6, v18);
    v29 = ap_dot_vu32(v19, v3);
    v1 = ap_slice(v22, 33, 0);
    v23 = ap_xnor_i8(v26, v4);
    v4 = ap_nand_u4(v0, v1);
    v26 = ap_abs_vi4(v7);
    v14 = ap_vcast_vu8_from_vi8(v28);
    v23 = ap_slice(v25, 11, 2);
    v14 = ap_nand_i4(v28, v17);
    ;
  }
  v1 = ap_dot_vi8(v20, v24);
  v0 = ap_addi_u16(v1, -100);
  for (int i40 = 0; i40 < nloop; i40++) {
    v15 = ap_div_i4(v4, ((v25) & 7) | 1);
    v4 = ap_nand_u8(v23, v11);
    v25 = ap_div_u32(v7, ((v10) & 7) | 1);
    v21 = ap_nand_i32(v19, v29);
    v29 = ap_ld_u16((char *)G + ((v20 & 3) * 8 + 0));
    v28 = ap_mul_i16(v27, v21);
    v4 = ap_shl_i32(v26, (v2) & 7);
    v21 = ap_or_u32(v12, v13);
    v14 = ap_vreduce_min_vi8(v12);
    v26 = ap_ld_u64((char *)G + ((v9 & 7) * 8 + 0));
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
