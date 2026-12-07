#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[20]; int nloop = 2, nlim = 1;
static const long long INIT[32] = {-70,-109,(long long)0xd885bbac88043e5fULL,(long long)0x7ac5fed4b6ea010ULL,(long long)0xaf2529cad670a838ULL,-286,-150,(long long)0xcf4b1858cb4ac8b4ULL,-32,147,-38,(long long)0x7c9df9403be93fb8ULL,262,(long long)0xabb4da1c6df8ccf6ULL,(long long)0xa37e37286e08d514ULL,(long long)0x589218431e0b4ee5ULL,-31,267,-162,(long long)0x7182a8d0ba9c678aULL,(long long)0x33df56d44b1634e1ULL,(long long)0x40d90a1e5b331999ULL,(long long)0x9b01f7cc4302da54ULL,(long long)0x217adc6be3a707d6ULL,(long long)0x3c4641108cce8914ULL,(long long)0x31c8b788e2f99b2aULL,-166,(long long)0xa10bc6cca6b72014ULL,99,(long long)0xeed7a24a6c9fee24ULL,-70,(long long)0xb2b8af9ace5c4299ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_or_i16(v3, v2);
  v1 = ap_xor_u32(v1, v1);
  v1 = ap_add_u64(v0, v2);
  v1 = ap_or_i32(v1, v0);
  v0 = ap_sub_u8(v0, v3);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < nloop; i0++) {
    v2 = ap_div_i64(v15, ((v11) & 7) | 1);
    ap_st_i8((char *)G + ((v0 & 7) * 8 + 5), v4);
    v9 = ap_vreduce_max_vu32(v1);
    v4 = ap_vsub_vu32(v8, v13);
    v6 = ap_pack_64_32(v8, v13);
  }
  v13 = ap_addi_i64(v6, -32768);
  v2 = ap_nor_u16(v2, v1);
  v14 = ap_or_i32(v15, v12);
  v4 = ap_div_u8(v4, ((v1) & 7) | 1);
  if (v5 < -1) {
    v11 = ap_cmov_eq_i64(v4, v3, v11);
    v9 = ap_vreduce_add_vu16(v4);
  } else {
    v7 = ap_shl_i4(v4, (v2) & 7);
  }
  v6 = ap_vmul_vi32(v1, v7);
  q3 = ap_ld_u128((char *)G + (v6 & 3) * 16);
  v4 = ap_slice(v11, 6, 0);
  v9 = ap_div_u32(v8, ((v2) & 7) | 1);
  q1 = ap_ld_u128((char *)G + (v0 & 3) * 16);
  if (v8 > 0) {
    v9 = ap_vmul_rep_vu16(v1, v3);
    v15 = ap_nor_u8(v12, v8);
    v9 = ap_mul_u16(v0, v0);
  } else {
    v7 = ap_addi_u4(v7, -305419896);
    q2[1] = v5; v15 = ap_xor_i64(q3[1], v4);
    v15 = ap_vreduce_max_vu32(v6);
  }
  for (int i23 = 0; i23 < nlim; i23++) {
    v4 = ap_sub_i4(v9, v2);
    ap_st_u64((char *)G + ((v1 & 3) * 8 + 0), v0);
    q0[0] = v9; v4 = ap_xor_i64(q0[1], v8);
    v3 = ap_addi_i4(v7, -100);
    v10 = ap_dot_acc_vi4(v7, v1, v13);
    v0 = ap_addi_u32(v3, -100);
  }
  v2 = ap_ld_i32((char *)G + ((v7 & 15) * 8 + 4));
  v3 = ap_mul_u64(v1, v4);
  v12 = ap_dot_acc_vu32(v15, v13, v2);
  v3 = ap_vreduce_min_vu4(v6);
  v13 = ap_vadd_rep_vi8(v9, v0);
  v1 = ap_abs_vu16(v2);
  v9 = ap_xnor_u4(v6, v13);
  v2 = ap_div_i32(v3, ((v4) & 7) | 1);
  v0 = ap_dot_vi32(v5, v5);
  for (int i38 = 0; i38 < nlim; i38++) {
    { long long ix = 104; v2 = ap_xor_i64(v15, ap_ldpi_i16((char *)G, &ix, -3)); v4 = ap_add_i64(v3, ix); }
    v5 = ap_add_u32(v2, v13);
    v7 = ap_div_i64(v8, ((v9) & 7) | 1);
    v3 = ap_ld_u32((char *)G + ((v8 & 15) * 8 + 0));
    v8 = ap_ld_i16((char *)G + ((v1 & 3) * 8 + 0));
    v9 = ap_and_u64(v3, v3);
    ;
  }
  v4 = ap_xnor_u8(v15, v7);
  v3 = ap_ld_i16((char *)G + ((v15 & 3) * 8 + 0));
  ap_st_u8((char *)G + ((v14 & 3) * 8 + 6), v4);
  v11 = ap_slice(v4, 17, 7);
  v10 = ap_vmul_vi32(v11, v6);
  if (v5 < 5) {
    ap_st_u128((char *)G + (v13 & 3) * 16, q0);
    v12 = ap_vreduce_max_vi32(v0);
  } else {
    if ((v10 & 15) != 1) { v2 = ap_add_i64(v7, v12); } else { v5 = ap_xor_i64(v1, v14); }
    v1 = ap_vreduce_max_vu32(v6);
  }
  for (int i53 = 0; i53 < nloop; i53++) {
    v1 = ap_div_u8(v11, ((v6) & 7) | 1);
    v14 = (ap_word)((unsigned long long)(v12) * (unsigned long long)(v5) + 128ULL);
    if ((v13 & 15) == 1) { v12 = ap_add_i64(v7, v6); } else { v13 = ap_xor_i64(v6, v1); }
    v12 = ap_add_u16(v12, v4);
    ap_st_u64((char *)G + ((v2 & 7) * 8 + 0), v14);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15;
  OUT[16] = q0[0] ^ q1[1]; OUT[17] = q2[0] ^ (q3[1] >> 3); return 0; }
