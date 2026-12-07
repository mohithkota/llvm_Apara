#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[14]; int nloop = 31, nlim = 10;
static volatile const long long INIT[26] = {(long long)0x9b9ae91ba931c942ULL,(long long)0x9e1453254af52599ULL,(long long)0xb109d1b94d0f69bULL,256,232,-111,86,(long long)0x20c7d6bc8295bc5dULL,(long long)0xb095d6980d8885e4ULL,(long long)0x711556cc9349e388ULL,-73,238,(long long)0x697a8d8c9f0083e2ULL,-230,(long long)0xd417b1d3178d8593ULL,(long long)0x31c9d4e6b008561aULL,(long long)0x9a586d20bf6359a4ULL,(long long)0x2229201f65ffe0bcULL,-129,(long long)0x96bc505d12622881ULL,(long long)0x6ece5cd84b7cea37ULL,(long long)0x70ca155e9d6ff30eULL,-27,181,249,(long long)0xfd7387fda02f5b20ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_nor_i32(v1, v1);
  v0 = ap_nor_i8(v3, v1);
  v1 = ap_xnor_u8(v2, v3);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_nand_i32(v1, v1);
  v0 = ap_mul_u64(v3, v1);
  v0 = ap_and_u8(v2, v1);
  v2 = ap_mul_i4(v3, v2);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v4 = ap_addi_i32(v3, 0);
  v3 = ap_ld_u64((char *)G + ((v9 & 3) * 8 + 0));
  for (int i2 = 0; i2 < 33; i2++) {
    v7 = (ap_word)((unsigned long long)(v2) * (unsigned long long)(v0) + 100ULL);
    v2 = ap_div_i32(v6, ((v3) & 7) | 1);
    v1 = ap_vcast_vi8_from_vu8(v7);
    v2 = ap_mul_i64(v2, v0);
    v2 = ap_pack_64_32(v2, v7);
    v7 = ap_vcast_vu16_from_vi16(v1);
    q2[0] = v7; v7 = ap_xor_i64(q1[0], v0);
    v8 = ap_addi_i64(v2, 128);
    { long long ix = 8; v8 = ap_xor_i64(v3, ap_ldpi_i16((char *)G, &ix, 1)); v7 = ap_add_i64(v0, ix); }
    v8 = ap_addi_u16(v9, 32767);
    ;
  }
  { long long ix = 0; for (int j = 0; j < 8; j++) { v8 = ap_add_i64(v1, ap_ldpi_u32((char *)G, &ix, 3)); v1 = ap_add_i32(v2, j); } }
  v3 = ap_vcast_vu16_from_vi16(v6);
  { long long ix = 127; for (int j = 0; j < 14; j++) { v7 = ap_xor_i64(v3, ap_ldpi_u8((char *)G, &ix, -2)); v7 = ap_add_i32(v6, j); } }
  for (int i15 = 0; i15 < nlim; i15++) {
    v7 = ap_dot_acc_vi8(v3, v0, v7);
    v8 = ap_sub_i64(v0, v0);
    q3 = ap_ld_u128((char *)G + (v0 & 3) * 16);
    v3 = ap_abs_vu32(v4);
    v1 = ap_shr_i32(v3, (v4) & 7);
    v8 = ap_slice(v4, 14, 13);
    v3 = ap_div_u32(v3, ((v1) & 7) | 1);
    ;
  }
  { long long ix = 124; for (int j = 0; j < 10; j++) { v0 = ap_xor_i64(v7, ap_ldpi_u32((char *)G, &ix, -3)); v9 = ap_xor_i64(v9, j); } }
  for (int i23 = 0; i23 < 12; i23++) {
    v4 = ap_vreduce_add_vi4(v8);
    v5 = ap_xnor_i32(v6, v1);
    if ((v1 & 15) == 1) { v7 = ap_add_i64(v3, v5); } else { v0 = ap_xor_i64(v1, v4); }
    v0 = ap_nand_u32(v2, v3);
    v5 = ap_and_u8(v8, v2);
    v4 = ap_dot_acc_vi8(v9, v0, v7);
    v0 = ap_vadd_vu8(v7, v5);
  }
  q2 = ap_ld_u128((char *)G + (v4 & 3) * 16);
  v5 = ap_and_i64(v3, v2);
  v5 = ap_sub_u8(v2, v3);
  v5 = ap_vmul_vi16(v8, v6);
  v0 = ap_ld_i8((char *)G + ((v8 & 7) * 8 + 2));
  v9 = ap_ld_be32((char *)G + (((v3 & 7) * 8) + 0));
  v8 = ap_nand_i16(v2, v1);
  v7 = ap_cmov_lt_u16(v0, v9, v2);
  for (int i38 = 0; i38 < 33; i38++) {
    v2 = ap_vcast_vu32_from_vi32(v7);
    v5 = ap_shl_u32(v7, (v2) & 7);
    v0 = ap_sub_i8(v5, v9);
    v5 = ap_vsub_rep_vi8(v8, v9);
    v3 = ap_xor_i64(v7, v7);
    ;
  }
  for (int i43 = 0; i43 < nlim; i43++) {
    v4 = ap_shr_u64(v7, (v3) & 7);
    v6 = ap_ld_be32((char *)G + (((v6 & 7) * 8) + 0));
    v0 = (ap_word)((unsigned long long)(v6) * (unsigned long long)(v5) + 128ULL);
    v3 = ap_dot_vi4(v3, v8);
    v9 = ap_cmov_le_u16(v2, v5, v1);
    v9 = ap_vcast_vu16_from_vi16(v7);
    v1 = ap_ld_i16((char *)G + ((v4 & 7) * 8 + 0));
    ;
  }
  v7 = ap_ld_be64((char *)G + (((v1 & 7) * 8) + 0));
  { long long ix = 0; for (int j = 0; j < 9; j++) { v2 = ap_mul_i64(v1, ap_ldpi_i8((char *)G, &ix, 1)); v9 = ap_xor_i64(v9, j); } }
  v7 = ap_addi_u64(v9, 0);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9;
  OUT[10] = q0[0] ^ q1[1]; OUT[11] = q2[0] ^ (q3[1] >> 3); return 0; }
