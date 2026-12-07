#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[14]; int nloop = 37, nlim = 19;
static volatile const long long INIT[26] = {(long long)0x450b7363dccb5dcfULL,(long long)0xd01fce8e2570e3fbULL,(long long)0xbf5fc14e574e1236ULL,-89,200,256,(long long)0x395a3eeeabad1031ULL,(long long)0x548861e534313b4ULL,79,-246,(long long)0x99a040854215dfcbULL,(long long)0xa7e0f526222d76f1ULL,109,-236,241,(long long)0xd5200e2de768e589ULL,85,214,-270,212,(long long)0x1d30865409037ac3ULL,298,(long long)0x8554d7d055dfe1d0ULL,-52,(long long)0xe8dde292da806b95ULL,(long long)0xd842d2bac03a1de7ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_mul_i16(v1, v0);
  v3 = ap_xor_i64(v2, v0);
  v3 = ap_nor_i64(v1, v2);
  v3 = ap_nor_i64(v3, v3);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < 12; i0++) {
    v7 = ap_ld_i16((char *)G + ((v1 & 7) * 8 + 0));
    v2 = ap_xnor_i8(v2, v4);
    v5 = ap_nand_u16(v6, v3);
    v6 = ap_cmov_ge_u32(v5, v8, v3);
    v6 = ap_xnor_u8(v9, v1);
    v8 = ap_xor_u16(v6, v8);
    v8 = ap_addi_u8(v7, 127);
    v1 = ap_slice(v7, 60, 6);
    v3 = ap_nand_i16(v1, v4);
    ;
  }
  for (int i9 = 0; i9 < 8; i9++) {
    v1 = ap_shr_u16(v5, (v3) & 7);
    v5 = ap_nor_i64(v8, v3);
    v1 = ap_addi_i8(v8, 1);
    ap_st_i32((char *)G + ((v7 & 15) * 8 + 4), v2);
    v6 = ap_vreduce_add_vu32(v7);
    v7 = ap_shl_i8(v6, (v8) & 7);
  }
  v7 = ap_xnor_i32(v3, v6);
  for (int i16 = 0; i16 < nlim; i16++) {
    v9 = ap_shr_i8(v1, (v3) & 7);
    v7 = ap_nand_u4(v2, v9);
    v7 = ap_mul_u32(v4, v9);
    v7 = ap_nor_i8(v1, v4);
    v7 = ap_shl_i8(v1, (v8) & 7);
    v9 = ap_vreduce_mul_vu32(v3);
    q3 = ap_ld_u128((char *)G + (v2 & 3) * 16);
    ;
  }
  v7 = ap_addi_i8(v3, 32767);
  v6 = ap_addi_i4(v4, 127);
  v8 = ap_div_u32(v5, ((v5) & 7) | 1);
  v4 = ap_shr_u32(v1, (v5) & 7);
  v9 = ap_shr_u4(v5, (v9) & 7);
  if ((v4 & 15) == 1) { v8 = ap_add_i64(v0, v7); } else { v4 = ap_xor_i64(v9, v7); }
  v6 = ap_shl_u8(v1, (v6) & 7);
  v7 = ap_ld_i16((char *)G + ((v9 & 3) * 8 + 0));
  v0 = ap_dot_acc_vi8(v8, v7, v0);
  { long long ix = 127; for (int j = 0; j < 6; j++) { v0 = ap_mul_i64(v4, ap_ldpi_i8((char *)G, &ix, -3)); v8 = ap_add_i32(v0, j); } }
  v8 = ap_ld_i16((char *)G + ((v5 & 7) * 8 + 0));
  v5 = ap_shl_u8(v7, (v0) & 7);
  for (int i35 = 0; i35 < nloop; i35++) {
    v8 = h0(v3, v7);
    v0 = ap_slice(v1, 55, 8);
    v6 = ap_addi_u32(v0, 128);
    v8 = ap_addi_u4(v4, -1);
    v6 = ap_mul_u32(v3, v2);
    v3 = ap_dot_acc_vi16(v9, v5, v7);
    v0 = ap_shr_u8(v2, (v1) & 7);
    { ap_u256 w = ap_ld_u256((char *)G + (v5 & 1) * 32); w[0] = v6; ap_st_u256((char *)G + (v2 & 1) * 32, w); v7 = ap_pack_64_16(w); }
    ;
  }
  v3 = ap_div_i32(v7, ((v3) & 7) | 1);
  v0 = ap_shr_i4(v1, (v4) & 7);
  { long long ix = 0; for (int j = 0; j < 25; j++) { v6 = ap_xor_i64(v7, ap_ldpi_u8((char *)G, &ix, 2)); v1 = ap_add_i32(v2, j); } }
  v1 = ap_dot_vi4(v3, v3);
  v7 = (ap_word)((unsigned long long)(v4) * (unsigned long long)(v3) + 100ULL);
  { long long ix = 0; for (int j = 0; j < 20; j++) { v1 = ap_xor_i64(v2, ap_ldpi_u16((char *)G, &ix, 3)); v1 = ap_add_i32(v3, j); } }
  v4 = ap_div_u4(v6, ((v0) & 7) | 1);
  v3 = (ap_word)((unsigned long long)(v6) * (unsigned long long)(v2) + 100ULL);
  v9 = ap_nor_i64(v9, v8);
  v1 = ap_vcast_vu16_from_vi16(v3);
  v9 = ap_sub_u32(v9, v3);
  v6 = ap_pack_64_32(v8, v0);
  v6 = ap_nor_i64(v9, v5);
  for (int i56 = 0; i56 < 8; i56++) {
    v4 = ap_ld_i64((char *)G + ((v6 & 7) * 8 + 0));
    v9 = ap_xor_i16(v3, v0);
    v6 = (ap_word)((unsigned long long)(v4) * (unsigned long long)(v1) + 100ULL);
    v1 = ap_ld_u16((char *)G + ((v7 & 15) * 8 + 2));
    v0 = ap_dot_vi16(v2, v1);
    v2 = ap_addi_i4(v2, 255);
    v0 = ap_dot_vu16(v3, v9);
    ;
  }
  v3 = ap_addi_u64(v5, 127);
  v2 = ap_vreduce_max_vu8(v1);
  ap_st_u32((char *)G + ((v5 & 3) * 8 + 4), v0);
  for (int i66 = 0; i66 < 16; i66++) {
    v9 = ap_vmul_vu16(v8, v6);
    ap_st_i32((char *)G + ((v0 & 15) * 8 + 0), v0);
    v0 = ap_shl_u4(v3, (v1) & 7);
    v7 = ap_xnor_i4(v7, v1);
    v4 = ap_sub_i16(v6, v6);
    v6 = ap_slice(v8, 63, 36);
    v1 = (ap_word)((unsigned long long)(v9) * (unsigned long long)(v8) + 5ULL);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9;
  OUT[10] = q0[0] ^ q1[1]; OUT[11] = q2[0] ^ (q3[1] >> 3); return 0; }
