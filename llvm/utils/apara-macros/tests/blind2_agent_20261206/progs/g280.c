#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[20]; int nloop = 14, nlim = 40;
static const long long INIT[32] = {162,(long long)0xc20eedbd8e07903bULL,202,-254,-49,179,(long long)0xdcb927ed9dcf4649ULL,(long long)0xa653cb3c85188562ULL,56,(long long)0x4c3486c1b58b937cULL,47,(long long)0xf6f1058997fd1eeULL,(long long)0x71837636e564ff8aULL,-156,121,209,-31,(long long)0xa67f8301c58a1a6cULL,(long long)0x17c42dc5de1acaf1ULL,-139,(long long)0xf59fdfb6e5500522ULL,283,(long long)0xedb3019e35169010ULL,239,(long long)0xbee5a1bae28dc6efULL,(long long)0xd088f5fce8266f25ULL,(long long)0xf81ce0eb548497cdULL,(long long)0xd3930967d4e22fe7ULL,(long long)0xf92a461beb41f4e4ULL,(long long)0x612214ec68fcb59bULL,(long long)0x1821350be48c4d04ULL,(long long)0x7480d29e0a633755ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_sub_i64(v2, v0);
  v3 = ap_sub_i8(v1, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < nloop; i0++) {
    v2 = ap_mul_u16(v1, v9);
    v1 = ap_vsub_rep_vi32(v3, v9);
    v10 = ap_xor_i16(v11, v2);
    v0 = ap_cmov_ge_i16(v9, v0, v5);
    v0 = ap_dot_vu8(v12, v9);
    v11 = ap_cmov_lt_u4(v15, v4, v4);
    v7 = ap_sub_u16(v2, v0);
    if ((v0 & 15) != 1) { v3 = ap_add_i64(v1, v10); } else { v11 = ap_xor_i64(v11, v0); }
    v14 = ap_vreduce_min_vi4(v1);
    v3 = ap_shl_u8(v5, (v9) & 7);
    ;
  }
  { int c = 0; while (c < 6 && ap_and_i8(v9, v4) != 0) { v7 = ap_shr_i8(v14, 1); v1 = ap_add_i64(v1, c); c++; } }
  v15 = ap_pack_64_32(v5, v11);
  v0 = ap_ld_be64((char *)G + (((v4 & 7) * 8) + 0));
  { ap_u256 w = ap_ld_u256((char *)G + (v14 & 1) * 32); w[0] = v8; ap_st_u256((char *)G + (v11 & 1) * 32, w); v13 = ap_pack_64_16(w); }
  for (int i14 = 0; i14 < 16; i14++) {
    q3[1] = v15; v5 = ap_xor_i64(q3[1], v13);
    v0 = ap_vadd_rep_vi8(v8, v3);
    v9 = ap_sub_u16(v7, v3);
    v9 = ap_and_u4(v12, v4);
    v6 = ap_addi_i8(v14, -1);
    v7 = ap_div_u32(v15, ((v0) & 7) | 1);
    v9 = ap_nor_u16(v12, v10);
    v7 = (ap_word)((unsigned long long)(v8) * (unsigned long long)(v8) + 32767ULL);
  }
  v5 = (ap_word)((unsigned long long)(v0) * (unsigned long long)(v4) + 305419896ULL);
  v10 = ap_mul_i64(v4, v6);
  v15 = v3 ^ ap_set(0, 1846);
  v4 = (ap_word)((unsigned long long)(v15) * (unsigned long long)(v1) + 100ULL);
  for (int i26 = 0; i26 < 8; i26++) {
    v0 = ap_abs_vu16(v15);
    v8 = ap_vreduce_add_vi32(v6);
    v14 = ap_cmov_le_i64(v2, v13, v9);
    v12 = ap_mul_u64(v3, v14);
    v4 = ap_shr_i64(v11, (v12) & 7);
    v2 = ap_xnor_i64(v1, v3);
    v12 = ap_slice(v0, 12, 12);
    v12 = ap_vsub_rep_vi16(v15, v4);
  }
  for (int i34 = 0; i34 < nloop; i34++) {
    v11 = ap_slice(v6, 34, 21);
    v5 = ap_div_u16(v11, ((v5) & 7) | 1);
    v5 = ap_dot_vu8(v5, v11);
    ap_st_i32((char *)G + ((v11 & 7) * 8 + 0), v12);
  }
  v7 = ap_mul_u64(v9, v15);
  v14 = ap_vsub_rep_vi8(v14, v3);
  { long long ix = 126; for (int j = 0; j < 21; j++) { v8 = ap_add_i64(v14, ap_ldpi_u16((char *)G, &ix, -1)); v11 = ap_add_i32(v12, j); } }
  v3 = (ap_word)((unsigned long long)(v13) * (unsigned long long)(v15) + 255ULL);
  v11 = ap_vadd_rep_vi16(v3, v0);
  v11 = ap_sub_u4(v4, v15);
  for (int i44 = 0; i44 < 33; i44++) {
    v1 = ap_xor_u4(v6, v15);
    v4 = ap_ld_u16((char *)G + ((v3 & 7) * 8 + 0));
    v10 = ap_and_u16(v6, v10);
    v10 = ap_add_u64(v15, v15);
  }
  v2 = ap_and_u32(v0, v3);
  v11 = (ap_word)((unsigned long long)(v1) * (unsigned long long)(v15) + 305419896ULL);
  v5 = ap_dot_vi32(v5, v4);
  q1[0] = v10; v3 = ap_xor_i64(q3[1], v7);
  v1 = ap_ld_i64((char *)G + ((v13 & 3) * 8 + 0));
  v12 = ap_vsub_rep_vi32(v0, v2);
  v9 = ap_sub_u16(v7, v1);
  for (int i55 = 0; i55 < nlim; i55++) {
    v8 = ap_ld_i8((char *)G + ((v0 & 3) * 8 + 0));
    v4 = ap_addi_i16(v8, 32767);
    v3 = ap_dot_acc_vu32(v12, v7, v0);
    v9 = ap_shr_i8(v2, (v2) & 7);
    v12 = ap_shr_i4(v10, (v10) & 7);
    v10 = ap_cmov_ge_i4(v3, v7, v4);
    v12 = ap_add_i4(v13, v10);
    v4 = ap_div_u8(v0, ((v12) & 7) | 1);
    q2[0] = v10; v9 = ap_xor_i64(q2[1], v4);
    v5 = ap_shl_u64(v13, (v8) & 7);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15;
  OUT[16] = q0[0] ^ q1[1]; OUT[17] = q2[0] ^ (q3[1] >> 3); return 0; }
