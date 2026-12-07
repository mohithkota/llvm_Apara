#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[10]; int nloop = 35, nlim = 20;
static volatile const long long INIT[22] = {-64,(long long)0xd215c43402958441ULL,(long long)0x83df75a1ddd4441cULL,(long long)0xd6e3e6c965ce6e26ULL,184,(long long)0x85128e916d5b97baULL,(long long)0x9c09ce460088575eULL,(long long)0xb03ed7caf9646638ULL,(long long)0x5c3f0b02e5273ee2ULL,(long long)0x3ef2051dcb12378fULL,95,26,109,(long long)0x5b75e926b9b400caULL,-180,(long long)0x532834d098e14688ULL,256,(long long)0xb4839564979c0562ULL,(long long)0xc93425373c9278caULL,(long long)0x8450ae5962189df0ULL,-297,-77};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < nloop; i0++) {
    v1 = (ap_word)((unsigned long long)(v3) * (unsigned long long)(v2) + 100ULL);
    v1 = ap_slice(v5, 60, 50);
    v1 = ap_ld_u32((char *)G + ((v5 & 15) * 8 + 0));
    v1 = ap_vadd_vu32(v0, v2);
    v5 = ap_slice(v3, 15, 9);
    { long long ix = 8; v1 = ap_xor_i64(v5, ap_ldpi_i16((char *)G, &ix, 2)); v4 = ap_add_i64(v3, ix); }
    v4 = ap_ld_u32((char *)G + ((v0 & 7) * 8 + 0));
    v4 = ap_div_u8(v5, ((v5) & 7) | 1);
    ;
  }
  for (int i8 = 0; i8 < nlim; i8++) {
    v0 = ap_shr_u8(v3, (v5) & 7);
    v3 = ap_ld_i8((char *)G + ((v0 & 15) * 8 + 3));
    ap_st_u64((char *)G + ((v0 & 15) * 8 + 0), v0);
    v0 = ap_xor_i64(v5, v3);
    v3 = ap_slice(v2, 18, 17);
    v2 = ap_vsub_vu16(v2, v2);
    ;
  }
  v2 = ap_dot_acc_vu4(v3, v5, v2);
  v5 = ap_ld_i8((char *)G + ((v3 & 7) * 8 + 5));
  { long long ix = 80; v5 = ap_xor_i64(v0, ap_ldpi_u8((char *)G, &ix, -2)); v2 = ap_add_i64(v0, ix); }
  { long long ix = 0; for (int j = 0; j < 17; j++) { v3 = ap_add_i64(v4, ap_ldpi_i16((char *)G, &ix, 1)); v5 = ap_xor_i64(v0, j); } }
  for (int i18 = 0; i18 < nloop; i18++) {
    v2 = ap_addi_i32(v4, 32767);
    v1 = ap_div_i32(v3, ((v1) & 7) | 1);
    v2 = ap_cmov_ne_u32(v3, v3, v1);
    v1 = ap_cmov_ne_i64(v4, v3, v0);
    v1 = ap_vadd_vu32(v1, v0);
    v0 = ap_nor_i64(v3, v0);
    v4 = ap_vsub_rep_vu16(v0, v1);
    v4 = ap_slice(v3, 49, 15);
    ;
  }
  for (int i26 = 0; i26 < nlim; i26++) {
    v2 = ap_div_u32(v2, ((v0) & 7) | 1);
    { long long ix = 48; v3 = ap_xor_i64(v2, ap_ldpi_u32((char *)G, &ix, 3)); v1 = ap_add_i64(v2, ix); }
    v4 = ap_sub_u32(v4, v4);
    v0 = ap_vcast_vi8_from_vu8(v1);
  }
  for (int i30 = 0; i30 < 8; i30++) {
    v1 = ap_mul_i8(v5, v3);
    v1 = ap_xnor_i16(v4, v1);
    ap_st_i8((char *)G + ((v3 & 15) * 8 + 6), v2);
    v0 = ap_div_u8(v2, ((v0) & 7) | 1);
    v0 = ap_vcast_vu8_from_vi8(v4);
    v2 = ap_pack_64_32(v3, v2);
    v1 = ap_vcast_vi8_from_vu8(v1);
    v4 = ap_vmul_vu8(v2, v0);
    v5 = (ap_word)((unsigned long long)(v0) * (unsigned long long)(v4) + 100ULL);
    ;
  }
  v4 = ap_cmov_ne_u32(v3, v5, v1);
  v5 = ap_abs_vi4(v1);
  v5 = ap_vcast_vu8_from_vi8(v1);
  v3 = ap_shl_u16(v5, (v1) & 7);
  v3 = ap_nor_i64(v3, v1);
  for (int i44 = 0; i44 < nlim; i44++) {
    v4 = ap_dot_acc_vu8(v5, v2, v3);
    v5 = ap_vsub_vi16(v1, v2);
    v0 = ap_vsub_vi16(v0, v2);
    v0 = ap_vadd_rep_vu32(v0, v2);
    { long long ix = 96; v0 = ap_xor_i64(v0, ap_ldpi_i16((char *)G, &ix, -1)); v1 = ap_add_i64(v3, ix); }
    v3 = ap_nor_u8(v0, v1);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5;
  OUT[6] = q0[0] ^ q1[1]; OUT[7] = q2[0] ^ (q3[1] >> 3); return 0; }
