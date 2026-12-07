#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[28]; int nloop = 28, nlim = 29;
static volatile const long long INIT[40] = {-134,(long long)0x746d5afe86bade2bULL,(long long)0xf6850ee1986c2618ULL,(long long)0x77e7b60774bf780dULL,(long long)0x3a35162731f8c30dULL,-129,232,(long long)0x66251eb59c086170ULL,(long long)0x118694b110b5757dULL,14,(long long)0xe8468fa1c8625554ULL,(long long)0xe98ce2cff75724caULL,-286,(long long)0x4152de253ed005c0ULL,189,-36,145,-126,(long long)0x245fc39e6f962db7ULL,(long long)0xf11aaa019fcf441aULL,(long long)0x43e7b7af9fb3f8e4ULL,(long long)0xe0426b5fb1ebbd81ULL,(long long)0x643014a26f3e5c76ULL,(long long)0x2a1eb9dfb2f323a5ULL,22,-206,(long long)0x50bf21bf8bb32e9cULL,(long long)0x19d509947b054a95ULL,(long long)0x8158d82d83bb30ecULL,(long long)0x131ef93116e87a8ULL,(long long)0x51782bb221f797ULL,80,(long long)0x5498fd8978341419ULL,-91,-215,(long long)0x226419df934f81e2ULL,122,(long long)0x233f3cc11247ec09ULL,(long long)0x8d5456d698a66f28ULL,-78};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_xor_u8(v2, v1);
  v2 = ap_xnor_u4(v3, v0);
  v2 = ap_add_u64(v3, v3);
  v3 = ap_add_i64(v1, v2);
  v1 = ap_nor_u16(v3, v1);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_mul_u32(v2, v2);
  v2 = ap_and_i16(v3, v1);
  v2 = ap_sub_u64(v3, v1);
  v1 = ap_xnor_i4(v2, v0);
  v1 = ap_add_u32(v1, v2);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v13 = ap_vmul_rep_vu8(v2, v14);
  for (int i1 = 0; i1 < 12; i1++) {
    v1 = ap_vcast_vi16_from_vu16(v7);
    v2 = ap_vsub_rep_vi8(v6, v3);
    v11 = ap_pack_64_32(v1, v13);
    v3 = ap_xnor_u4(v22, v10);
    v6 = ap_vreduce_add_vu8(v10);
    v22 = ap_ld_i16((char *)G + ((v7 & 3) * 8 + 0));
    v5 = ap_and_u8(v5, v2);
    v5 = ap_or_u16(v0, v16);
  }
  v6 = h1(v17, v3);
  { long long ix = 0; for (int j = 0; j < 10; j++) { v20 = ap_sub_i64(v12, ap_ldpi_i32((char *)G, &ix, 3)); v1 = ap_add_i32(v10, j); } }
  { long long ix = 0; for (int j = 0; j < 10; j++) { v7 = ap_xor_i64(v5, ap_ldpi_u32((char *)G, &ix, 3)); v20 = ap_xor_i64(v10, j); } }
  v6 = ap_add_u8(v18, v2);
  v2 = ap_cmov_lt_i32(v10, v4, v10);
  v9 = ap_abs_vu4(v11);
  { long long ix = 124; for (int j = 0; j < 15; j++) { v1 = ap_mul_i64(v17, ap_ldpi_u32((char *)G, &ix, -2)); v23 = ap_add_i32(v14, j); } }
  for (int i16 = 0; i16 < nlim; i16++) {
    v12 = ap_shl_i4(v1, (v2) & 7);
    v12 = ap_slice(v17, 46, 23);
    v14 = ap_cmov_le_u32(v10, v4, v10);
    v13 = ap_slice(v1, 47, 42);
    v16 = ap_add_u32(v5, v4);
    q2[1] = v2; v15 = ap_xor_i64(q2[1], v2);
    v9 = ap_or_u4(v23, v15);
    ;
  }
  v6 = ap_vreduce_add_vu16(v19);
  for (int i24 = 0; i24 < 12; i24++) {
    v3 = ap_nor_u4(v0, v7);
    ap_st_u128((char *)G + (v11 & 3) * 16, q2);
    v23 = ap_ld_i64((char *)G + ((v17 & 7) * 8 + 0));
    q3 = ap_ld_u128((char *)G + (v19 & 3) * 16);
    v16 = ap_nor_i64(v14, v20);
    v12 = ap_shr_i4(v5, (v4) & 7);
    ap_st_i16((char *)G + ((v15 & 15) * 8 + 4), v0);
    v2 = ap_abs_vi4(v10);
    v10 = ap_slice(v0, 1, 1);
    ;
  }
  q2 = ap_ld_u128((char *)G + (v1 & 3) * 16);
  v9 = ap_addi_u8(v12, 32767);
  v11 = ap_addi_u4(v22, 255);
  v13 = ap_slice(v18, 23, 9);
  for (int i37 = 0; i37 < 33; i37++) {
    v7 = ap_and_u64(v0, v21);
    v10 = ap_shr_i8(v8, (v0) & 7);
    v9 = ap_vcast_vu8_from_vi8(v4);
    ap_st_i16((char *)G + ((v5 & 7) * 8 + 6), v21);
    ap_st_u64((char *)G + ((v23 & 7) * 8 + 0), v7);
    ap_st_u64((char *)G + ((v7 & 15) * 8 + 0), v7);
    v16 = ap_slice(v22, 47, 41);
    v6 = ap_vreduce_min_vu16(v8);
    v8 = ap_and_i32(v8, v20);
    ;
  }
  v9 = ap_vcast_vi32_from_vu32(v22);
  for (int i47 = 0; i47 < 12; i47++) {
    v6 = ap_shl_u64(v17, (v15) & 7);
    v3 = ap_vmul_vu8(v12, v7);
    { ap_u256 w = ap_ld_u256((char *)G + (v17 & 1) * 32); w[1] = v18; ap_st_u256((char *)G + (v4 & 1) * 32, w); v23 = ap_pack_64_16(w); }
    v16 = ap_add_u32(v1, v19);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
