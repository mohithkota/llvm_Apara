#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[20]; int nloop = 32, nlim = 15;
static const long long INIT[32] = {(long long)0x28307b644cce4ULL,(long long)0x267485be01833302ULL,-144,(long long)0xaebab4f4a0ca085cULL,(long long)0x137b263d3189e9a7ULL,(long long)0xe6219bb5bb08d0ffULL,(long long)0x254166c6f80fcd94ULL,(long long)0xc68e8f6a19247209ULL,(long long)0x1e88bd524e6ae92eULL,(long long)0x969265ab604cfb5bULL,(long long)0x2bc7c8129da95f07ULL,(long long)0x20cf1cfc146cfc2cULL,(long long)0x9da68ba9aec3b622ULL,(long long)0x4480ff08de5c2dd8ULL,(long long)0x5c6248ca866029cbULL,-22,-221,168,(long long)0x681ec6a97894740eULL,(long long)0xbc71a5be5807c5ebULL,-180,144,2,(long long)0x2ac3f727e8177926ULL,-38,147,(long long)0x1306b73b4dd4952aULL,-233,-143,(long long)0xf9dc3fea9b844030ULL,(long long)0x8ecf163880764f51ULL,-19};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_nand_i64(v0, v0);
  v2 = ap_sub_u64(v3, v0);
  v3 = ap_sub_i4(v2, v1);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v9 = ap_or_u8(v2, v3);
  v4 = ap_vmul_vu32(v0, v13);
  v8 = ap_cmov_lt_i32(v12, v11, v14);
  for (int i3 = 0; i3 < nlim; i3++) {
    v3 = ap_ld_i64((char *)G + ((v3 & 15) * 8 + 0));
    v8 = ap_vreduce_mul_vu32(v3);
    v7 = ap_addi_i64(v3, 5);
    v11 = ap_sub_u64(v15, v3);
    v10 = ap_ld_i32((char *)G + ((v1 & 3) * 8 + 4));
    v14 = ap_nor_i64(v2, v3);
    v13 = ap_nor_u64(v6, v1);
    v5 = ap_dot_vi32(v11, v8);
    v2 = ap_sub_u4(v7, v4);
    v11 = ap_or_i32(v11, v12);
    ;
  }
  v3 = ap_vcast_vu8_from_vi8(v3);
  ap_st_i8((char *)G + ((v11 & 3) * 8 + 3), v11);
  for (int i15 = 0; i15 < nloop; i15++) {
    v8 = ap_vmul_vi16(v12, v1);
    v6 = ap_vadd_rep_vu8(v2, v2);
    v0 = ap_shl_i16(v4, (v0) & 7);
    q3 = ap_ld_u128((char *)G + (v0 & 3) * 16);
    v12 = (ap_word)((unsigned long long)(v4) * (unsigned long long)(v7) + 1ULL);
    v14 = ap_div_i16(v12, ((v6) & 7) | 1);
    v0 = ap_pack_64_32(v9, v0);
    ;
  }
  { long long ix = 0; for (int j = 0; j < 4; j++) { v3 = ap_sub_i64(v3, ap_ldpi_i16((char *)G, &ix, 2)); v6 = ap_xor_i64(v11, j); } }
  v10 = ap_add_u8(v0, v0);
  v12 = ap_dot_vu32(v10, v13);
  for (int i25 = 0; i25 < nlim; i25++) {
    v9 = ap_addi_i4(v7, 127);
    v14 = ap_div_u64(v13, ((v2) & 7) | 1);
    q2 = ap_ld_u128((char *)G + (v2 & 3) * 16);
    v7 = ap_vreduce_max_vu8(v8);
    v13 = ap_vadd_rep_vu8(v2, v11);
    ;
  }
  { long long ix = 127; for (int j = 0; j < 25; j++) { v10 = ap_add_i64(v14, ap_ldpi_u8((char *)G, &ix, -3)); v9 = ap_add_i32(v12, j); } }
  v7 = ap_slice(v2, 35, 1);
  { ap_u256 w = ap_ld_u256((char *)G + (v5 & 1) * 32); w[1] = v0; ap_st_u256((char *)G + (v5 & 1) * 32, w); v15 = ap_pack_64_16(w); }
  v11 = ap_xor_i4(v2, v4);
  v12 = ap_slice(v8, 25, 2);
  v11 = ap_vsub_rep_vi16(v8, v13);
  ap_st_i32((char *)G + ((v0 & 7) * 8 + 4), v2);
  v8 = ap_vsub_rep_vu16(v10, v0);
  v7 = ap_add_u64(v0, v6);
  v1 = ap_ld_be64((char *)G + (((v3 & 7) * 8) + 0));
  v4 = ap_dot_acc_vu8(v13, v4, v12);
  v9 = ap_vmul_vi8(v9, v0);
  v2 = ap_ld_i32((char *)G + ((v15 & 3) * 8 + 0));
  for (int i43 = 0; i43 < 33; i43++) {
    v2 = ap_dot_vi8(v4, v5);
    v9 = ap_ld_u16((char *)G + ((v10 & 3) * 8 + 0));
    v12 = ap_shr_u32(v10, (v3) & 7);
    v1 = ap_ld_u32((char *)G + ((v3 & 15) * 8 + 0));
  }
  for (int i47 = 0; i47 < 33; i47++) {
    ap_st_u8((char *)G + ((v11 & 7) * 8 + 1), v13);
    v14 = ap_cmov_ge_i4(v6, v11, v6);
    v2 = ap_vcast_vi16_from_vu16(v15);
    v13 = ap_sub_i8(v10, v14);
    v9 = ap_add_u16(v14, v4);
    v0 = ap_vmul_rep_vi16(v10, v8);
    v15 = ap_addi_u16(v9, -32768);
    if ((v1 & 3) == 1) { v12 = ap_add_i64(v0, v7); } else { v2 = ap_xor_i64(v12, v7); }
    v10 = ap_vcast_vu8_from_vi8(v10);
    v4 = ap_cmov_le_i64(v9, v9, v1);
  }
  v6 = ap_vreduce_max_vu32(v1);
  for (int i58 = 0; i58 < nlim; i58++) {
    v7 = v13 ^ ap_set(1, 19477);
    v7 = ap_ld_be32((char *)G + (((v1 & 7) * 8) + 0));
    v6 = ap_slice(v15, 54, 43);
    v9 = ap_mul_i4(v9, v15);
    v2 = ap_ld_be32((char *)G + (((v3 & 7) * 8) + 0));
    v13 = ap_vadd_vi16(v7, v14);
  }
  v6 = (ap_word)((unsigned long long)(v4) * (unsigned long long)(v11) + 128ULL);
  for (int i65 = 0; i65 < nlim; i65++) {
    v9 = ap_vmul_rep_vi8(v10, v9);
    v10 = ap_vsub_vi32(v1, v14);
    v1 = ap_vmul_rep_vi32(v9, v5);
    v15 = ap_and_u32(v14, v1);
  }
  q0[0] = v13; v11 = ap_xor_i64(q2[0], v2);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15;
  OUT[16] = q0[0] ^ q1[1]; OUT[17] = q2[0] ^ (q3[1] >> 3); return 0; }
