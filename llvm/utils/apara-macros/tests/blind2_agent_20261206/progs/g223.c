#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[20]; int nloop = 37, nlim = 12;
static const long long INIT[32] = {(long long)0xa10f47a988622bfcULL,(long long)0x1eb29c84aca129ebULL,247,-297,48,-271,-181,(long long)0x5bd520b9bb1242b8ULL,(long long)0x119ebae85c422ecaULL,-116,107,(long long)0xd00a7862079de4f1ULL,-17,(long long)0xcee4eac5113999b9ULL,232,198,279,(long long)0x18198e728bfaa9dfULL,87,287,(long long)0x56e5d1762667f9d8ULL,(long long)0x44f8bc97c0995004ULL,(long long)0xd85899e9929879a8ULL,168,(long long)0x220dbf09152d99bULL,(long long)0x364e3d64abaeb4e3ULL,-139,(long long)0x8ef2a5449e5dcd98ULL,148,-129,(long long)0x876562a024e7c95cULL,(long long)0x475e5e8645af7769ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_mul_i64(v0, v1);
  v1 = ap_xor_u64(v3, v0);
  v0 = ap_mul_u4(v1, v3);
  v3 = ap_nor_i4(v2, v1);
  v3 = ap_mul_i4(v2, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  { long long ix = 0; for (int j = 0; j < 25; j++) { v3 = ap_mul_i64(v5, ap_ldpi_i32((char *)G, &ix, 1)); v4 = ap_xor_i64(v11, j); } }
  v5 = ap_cmov_gt_u4(v3, v15, v15);
  { long long ix = 0; for (int j = 0; j < 7; j++) { v7 = ap_sub_i64(v1, ap_ldpi_i64((char *)G, &ix, 2)); v1 = ap_xor_i64(v10, j); } }
  v13 = ap_xor_i32(v9, v2);
  v7 = ap_mul_i8(v12, v12);
  v12 = ap_nand_i16(v4, v6);
  v14 = ap_cmov_ne_u16(v6, v2, v7);
  v1 = ap_shl_u8(v2, (v2) & 7);
  v10 = (ap_word)((unsigned long long)(v11) * (unsigned long long)(v9) + 100ULL);
  v8 = ap_xnor_u16(v10, v11);
  v0 = ap_nor_u4(v11, v0);
  v0 = ap_vmul_rep_vu16(v13, v2);
  v14 = ap_vadd_rep_vu8(v0, v13);
  for (int i13 = 0; i13 < nloop; i13++) {
    v12 = ap_or_i64(v8, v0);
    v2 = ap_add_i64(v7, v2);
    v7 = ap_and_i4(v8, v14);
    v13 = ap_and_i64(v12, v7);
    v4 = ap_vadd_rep_vu32(v6, v14);
    v10 = ap_shl_i32(v12, (v0) & 7);
    v1 = ap_add_i32(v7, v8);
    v8 = ap_vcast_vi32_from_vu32(v13);
  }
  q2 = ap_ld_u128((char *)G + (v15 & 3) * 16);
  { long long ix = 120; for (int j = 0; j < 5; j++) { v5 = ap_add_i64(v8, ap_ldpi_i64((char *)G, &ix, -3)); v6 = ap_add_i32(v15, j); } }
  v2 = ap_xor_u32(v3, v13);
  v4 = ap_cmov_gt_i4(v7, v5, v4);
  v14 = ap_pack_64_32(v5, v2);
  v5 = ap_slice(v3, 19, 0);
  for (int i27 = 0; i27 < nloop; i27++) {
    v11 = ap_addi_i8(v9, 100);
    v10 = ap_vcast_vu32_from_vi32(v11);
    v4 = ap_addi_u64(v7, 65535);
    v13 = ap_vcast_vu32_from_vi32(v6);
    v15 = ap_vcast_vu16_from_vi16(v3);
    v4 = ap_shl_u4(v8, (v3) & 7);
    v8 = ap_dot_acc_vi8(v1, v6, v6);
    v0 = ap_or_u8(v11, v12);
    v1 = ap_xnor_u8(v2, v3);
    ;
  }
  { long long ix = 0; for (int j = 0; j < 16; j++) { v4 = ap_add_i64(v4, ap_ldpi_i16((char *)G, &ix, 3)); v8 = ap_xor_i64(v9, j); } }
  v9 = ap_ld_i16((char *)G + ((v4 & 15) * 8 + 6));
  for (int i38 = 0; i38 < 12; i38++) {
    v3 = ap_cmov_lt_i8(v15, v13, v7);
    v4 = ap_shr_u32(v2, (v5) & 7);
    v2 = ap_and_i32(v4, v6);
    v0 = ap_xnor_u32(v14, v6);
    v14 = ap_xnor_u4(v15, v1);
  }
  v3 = ap_nand_i8(v13, v13);
  { long long ix = 0; for (int j = 0; j < 28; j++) { v13 = ap_add_i64(v15, ap_ldpi_u8((char *)G, &ix, 1)); v11 = ap_xor_i64(v7, j); } }
  for (int i45 = 0; i45 < nloop; i45++) {
    v11 = ap_addi_i64(v5, -100);
    { ap_u256 w = ap_ld_u256((char *)G + (v6 & 1) * 32); w[0] = v3; ap_st_u256((char *)G + (v3 & 1) * 32, w); v1 = ap_pack_64_16(w); }
    ap_st_u16((char *)G + ((v13 & 7) * 8 + 0), v15);
    v10 = ap_nand_u64(v3, v8);
    v15 = ap_cmov_ge_i32(v8, v1, v5);
    v3 = ap_vcast_vi32_from_vu32(v12);
    v14 = ap_or_u64(v11, v7);
    v0 = ap_or_i4(v6, v8);
    v12 = ap_dot_vu32(v3, v2);
    ap_st_i16((char *)G + ((v3 & 7) * 8 + 6), v6);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15;
  OUT[16] = q0[0] ^ q1[1]; OUT[17] = q2[0] ^ (q3[1] >> 3); return 0; }
