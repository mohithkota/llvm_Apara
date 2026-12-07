#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[14]; int nloop = 4, nlim = 2;
static const long long INIT[26] = {(long long)0xfd5e5ee3374cb756ULL,224,(long long)0x3c6e3096870d6796ULL,-286,(long long)0x6d9deeee95da5109ULL,(long long)0xc056855fcb33444bULL,(long long)0xb1a4a4f93b91e572ULL,(long long)0xfed0c435ff602bdaULL,116,-266,253,(long long)0xa618d1431da5b627ULL,77,(long long)0xd1484c93bdb39a62ULL,(long long)0xed8dbab6cf014130ULL,(long long)0x8d500f76293dc206ULL,110,(long long)0xaa4486552fd940bbULL,(long long)0xd1f4fb87ddaaad70ULL,(long long)0x3287533dc7bf13aaULL,(long long)0xcd8bbe9cf8013ebbULL,294,-228,(long long)0x8f16dc8b79f075e6ULL,-95,(long long)0xe3371d01256a28b4ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_or_u4(v3, v3);
  v3 = ap_nor_i64(v0, v0);
  v0 = ap_add_u16(v0, v1);
  v2 = ap_mul_i16(v2, v2);
  v3 = ap_and_i8(v1, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v6 = ap_xnor_i32(v2, v9);
  for (int i1 = 0; i1 < nlim; i1++) {
    v2 = ap_vsub_vi16(v8, v1);
    v7 = ap_vmul_rep_vu8(v0, v4);
    v0 = ap_or_i64(v6, v3);
    v2 = ap_sub_u4(v2, v7);
    v7 = ap_mul_u32(v0, v3);
    ap_st_u16((char *)G + ((v2 & 7) * 8 + 6), v7);
  }
  v9 = ap_div_u32(v4, ((v2) & 7) | 1);
  v4 = ap_mul_i4(v9, v5);
  ap_st_u32((char *)G + ((v4 & 15) * 8 + 4), v2);
  v0 = ap_sub_i16(v7, v2);
  for (int i11 = 0; i11 < 1; i11++) {
    v6 = ap_xnor_u4(v7, v3);
    v6 = ap_slice(v3, 23, 5);
    v0 = ap_vcast_vi32_from_vu32(v9);
    v0 = ap_vcast_vu32_from_vi32(v0);
    ;
  }
  v3 = ap_vsub_vu16(v4, v9);
  v4 = ap_nor_i16(v4, v8);
  v5 = ap_vreduce_add_vi8(v8);
  v8 = ap_pack_64_32(v8, v3);
  for (int i19 = 0; i19 < nloop; i19++) {
    v1 = ap_nor_i8(v1, v7);
    v7 = ap_dot_acc_vi4(v7, v8, v8);
    v3 = ap_vadd_vu8(v0, v0);
    v0 = v3 ^ ap_set(4, 53029);
  }
  v5 = ap_addi_u8(v7, 5);
  q0[0] = v7; v2 = ap_xor_i64(q3[1], v9);
  if ((v9 & 7) == 1) { v7 = ap_add_i64(v6, v4); } else { v9 = ap_xor_i64(v6, v8); }
  { long long ix = 40; v3 = ap_xor_i64(v4, ap_ldpi_i8((char *)G, &ix, 2)); v6 = ap_add_i64(v2, ix); }
  if (v2 > 3) {
    v7 = ap_cmov_ne_u8(v1, v2, v6);
    v9 = ap_xor_u4(v3, v4);
  } else {
    q2[1] = v2; v8 = ap_xor_i64(q1[0], v9);
  }
  v6 = ap_vcast_vu8_from_vi8(v7);
  v9 = ap_vreduce_max_vu4(v4);
  if (v3 > 0) {
    q2 = ap_ld_u128((char *)G + (v0 & 3) * 16);
    v9 = ap_add_u8(v7, v7);
    v8 = ap_addi_i4(v2, 1);
  } else {
    v5 = ap_xor_i4(v2, v2);
    v0 = ap_cmov_le_u8(v4, v3, v6);
  }
  v9 = ap_dot_acc_vi32(v7, v0, v9);
  for (int i38 = 0; i38 < 4; i38++) {
    v9 = ap_nand_u32(v8, v9);
    v5 = ap_vreduce_max_vu8(v4);
    v1 = ap_div_i4(v1, ((v2) & 7) | 1);
  }
  v0 = ap_or_u4(v2, v0);
  v2 = ap_div_u8(v0, ((v1) & 7) | 1);
  v3 = ap_shr_u8(v3, (v8) & 7);
  v8 = ap_shl_i32(v0, (v5) & 7);
  v5 = ap_slice(v7, 22, 0);
  ap_st_u64((char *)G + ((v0 & 7) * 8 + 0), v3);
  v6 = ap_slice(v3, 14, 4);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9;
  OUT[10] = q0[0] ^ q1[1]; OUT[11] = q2[0] ^ (q3[1] >> 3); return 0; }
