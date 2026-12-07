#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[34]; int nloop = 12, nlim = 27;
static volatile const long long INIT[46] = {(long long)0x6c357809339f3dccULL,-130,-253,(long long)0xb48618170ecb920dULL,-96,(long long)0x9be51fe5f7b1c550ULL,66,(long long)0xb4b28378d15d0230ULL,-227,-35,(long long)0x7f6f41ac2d0e1fdULL,-258,(long long)0xfac2e0d2e2f214c0ULL,223,(long long)0x415da41840802c19ULL,(long long)0xaaf8517c198a723dULL,-33,(long long)0x100cd94764523b31ULL,254,(long long)0x86f38709e925c757ULL,-62,(long long)0x954df24756ad3187ULL,-148,(long long)0xae0d4692ea4e0536ULL,(long long)0x1680883ca9d5bfa2ULL,(long long)0x3945f7f45afa4571ULL,143,(long long)0x7564bc2cf4c9504aULL,(long long)0x6d7635673d69ff92ULL,11,(long long)0x67131454576baf46ULL,(long long)0x257f82c17ed7cf81ULL,-45,(long long)0x7302f504f132cadeULL,(long long)0x621799b75b9e8f69ULL,261,(long long)0xcc4b3cfaab00cea5ULL,(long long)0xe196cfb15f216833ULL,(long long)0x7a2ecdf1517e37d5ULL,-30,(long long)0x15d8ce93142e802bULL,(long long)0x9c08603f0c89f829ULL,(long long)0xf3f4e64d2ec288e1ULL,284,129,(long long)0x4737f3f68bf74a2fULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_and_u8(v0, v2);
  v0 = ap_xnor_i4(v3, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v17 = (ap_word)((unsigned long long)(v22) * (unsigned long long)(v29) + 305419896ULL);
  v25 = ap_abs_vi32(v1);
  q3[0] = v14; v8 = ap_xor_i64(q3[0], v21);
  if ((v17 & 3) != 0) { v26 = ap_add_i64(v18, v7); } else { v26 = ap_xor_i64(v28, v17); }
  v2 = ap_addi_u4(v12, 128);
  v1 = ap_ld_be32((char *)G + (((v7 & 7) * 8) + 0));
  for (int i6 = 0; i6 < nloop; i6++) {
    v6 = ap_ld_be64((char *)G + (((v26 & 7) * 8) + 0));
    v21 = ap_dot_vu32(v0, v6);
    v2 = ap_mul_i32(v1, v10);
    v25 = ap_vcast_vu8_from_vi8(v18);
    ;
  }
  { long long ix = 124; for (int j = 0; j < 5; j++) { v22 = ap_sub_i64(v18, ap_ldpi_u32((char *)G, &ix, -1)); v24 = ap_xor_i64(v12, j); } }
  v27 = ap_sub_u16(v23, v26);
  v29 = ap_dot_vi8(v17, v13);
  { long long ix = 124; for (int j = 0; j < 14; j++) { v7 = ap_mul_i64(v13, ap_ldpi_i32((char *)G, &ix, -2)); v21 = ap_add_i32(v15, j); } }
  v6 = ap_ld_i64((char *)G + ((v29 & 3) * 8 + 0));
  v9 = ap_ld_i8((char *)G + ((v7 & 3) * 8 + 5));
  v21 = ap_addi_i16(v25, 32767);
  { long long ix = 0; for (int j = 0; j < 18; j++) { v17 = ap_add_i64(v8, ap_ldpi_i16((char *)G, &ix, 1)); v23 = ap_xor_i64(v19, j); } }
  v18 = ap_slice(v25, 40, 14);
  q1[0] = v6; v3 = ap_xor_i64(q0[0], v3);
  for (int i20 = 0; i20 < 16; i20++) {
    q0 = ap_ld_u128((char *)G + (v14 & 3) * 16);
    v7 = v15 ^ ap_set(1, 55346);
    v8 = ap_nand_i4(v22, v5);
    v3 = ap_cmov_ne_i64(v15, v8, v22);
    v24 = ap_abs_vu8(v16);
    if ((v25 & 1) == 0) { v20 = ap_add_i64(v17, v14); } else { v21 = ap_xor_i64(v0, v14); }
    ;
  }
  v25 = ap_vadd_vi8(v29, v24);
  v3 = ap_pack_64_32(v28, v5);
  for (int i28 = 0; i28 < nloop; i28++) {
    ap_st_i32((char *)G + ((v23 & 3) * 8 + 4), v13);
    v5 = ap_dot_acc_vi16(v11, v22, v5);
    v2 = ap_cmov_lt_i64(v16, v6, v28);
    v18 = ap_vsub_vu32(v11, v7);
    v10 = ap_xor_u16(v19, v24);
    v21 = ap_ld_u16((char *)G + ((v16 & 3) * 8 + 0));
    v4 = ap_vcast_vu32_from_vi32(v12);
    v1 = ap_cmov_eq_i8(v27, v7, v20);
    v16 = v20 ^ ap_set(3, 15362);
    v29 = ap_cmov_ne_i8(v5, v26, v26);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
