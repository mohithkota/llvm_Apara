#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[10]; int nloop = 36, nlim = 4;
static const long long INIT[22] = {(long long)0x2d03cadcf08ff33fULL,(long long)0xac4e84a9e1e024c9ULL,295,(long long)0xee7cae3c97cfb52ULL,(long long)0x6abdee66aca83dcfULL,-171,117,(long long)0xf5e405fe6e0a8f62ULL,(long long)0x3e69b11ca1cbee8bULL,(long long)0xb5e47ef1a95a2508ULL,138,(long long)0x86808251264b05c9ULL,(long long)0xea3225b0d5f0d378ULL,-111,(long long)0x9bd9d9988eafc56fULL,-226,(long long)0xb38ed6e9262fab0cULL,(long long)0xa7c257f01e233c38ULL,(long long)0x56de08cee8304fe8ULL,(long long)0x4f32e31c2d4cb1f1ULL,(long long)0xc7e91cf430607d61ULL,(long long)0x9c8e1ea375ba293aULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < nloop; i0++) {
    v3 = ap_sub_i4(v1, v5);
    v2 = ap_ld_i32((char *)G + ((v3 & 3) * 8 + 0));
    v3 = ap_add_i8(v3, v4);
    v2 = ap_cmov_eq_i4(v0, v2, v0);
    v3 = ap_shl_i4(v5, (v4) & 7);
    v2 = ap_or_i16(v2, v5);
    v0 = ap_mul_i4(v4, v2);
    if ((v1 & 15) != 1) { v0 = ap_add_i64(v4, v5); } else { v5 = ap_xor_i64(v1, v1); }
    ;
  }
  for (int i8 = 0; i8 < nlim; i8++) {
    v1 = ap_vmul_rep_vu32(v5, v0);
    v1 = ap_dot_vi4(v5, v0);
    v4 = ap_nor_i8(v1, v3);
    v1 = ap_shl_u16(v4, (v4) & 7);
  }
  ap_st_u32((char *)G + ((v0 & 7) * 8 + 0), v0);
  v3 = ap_vcast_vu16_from_vi16(v3);
  v1 = ap_cmov_ge_i64(v1, v3, v1);
  v1 = ap_vsub_rep_vu8(v0, v4);
  for (int i16 = 0; i16 < nlim; i16++) {
    v0 = ap_div_u16(v2, ((v5) & 7) | 1);
    ap_st_i8((char *)G + ((v3 & 7) * 8 + 3), v1);
    v3 = ap_dot_acc_vu16(v2, v3, v3);
    v2 = ap_vcast_vi8_from_vu8(v2);
    v3 = ap_nand_u4(v3, v2);
    v1 = ap_sub_i4(v3, v0);
  }
  v2 = ap_ld_i64((char *)G + ((v0 & 3) * 8 + 0));
  for (int i23 = 0; i23 < nlim; i23++) {
    v5 = ap_ld_i8((char *)G + ((v1 & 7) * 8 + 0));
    v0 = ap_slice(v0, 62, 5);
    ap_st_i64((char *)G + ((v1 & 15) * 8 + 0), v0);
    v1 = ap_vadd_rep_vu8(v3, v5);
    v3 = ap_xor_u16(v3, v0);
    v3 = ap_nand_i16(v3, v3);
    v0 = ap_shl_i32(v4, (v3) & 7);
    v4 = ap_nor_i64(v5, v0);
    v5 = ap_shl_u32(v1, (v2) & 7);
  }
  for (int i32 = 0; i32 < nloop; i32++) {
    v5 = ap_add_u8(v2, v5);
    v3 = ap_dot_vu32(v1, v5);
    v1 = ap_nor_i64(v2, v3);
    v4 = ap_vreduce_add_vi32(v4);
  }
  v3 = ap_cmov_ge_i8(v4, v3, v0);
  v5 = ap_dot_acc_vi32(v1, v1, v0);
  for (int i38 = 0; i38 < nlim; i38++) {
    { long long ix = 80; v4 = ap_xor_i64(v4, ap_ldpi_i16((char *)G, &ix, -3)); v5 = ap_add_i64(v5, ix); }
    v5 = ap_abs_vu32(v5);
    v0 = ap_cmov_lt_u32(v2, v3, v4);
    v4 = ap_dot_acc_vi8(v0, v4, v2);
    ap_st_i64((char *)G + ((v2 & 15) * 8 + 0), v3);
  }
  for (int i43 = 0; i43 < nlim; i43++) {
    v2 = ap_sub_u32(v3, v2);
    v0 = ap_ld_be64((char *)G + (((v1 & 7) * 8) + 0));
    v4 = ap_vreduce_add_vi32(v0);
    v0 = ap_nor_u64(v1, v2);
  }
  v4 = ap_dot_acc_vi8(v2, v4, v4);
  v1 = ap_sub_i16(v2, v5);
  ap_st_i32((char *)G + ((v0 & 7) * 8 + 0), v0);
  v3 = ap_pack_64_32(v2, v2);
  v2 = ap_slice(v1, 48, 7);
  for (int i52 = 0; i52 < nloop; i52++) {
    v0 = ap_slice(v3, 60, 6);
    v3 = v3 ^ ap_set(1, 8197);
    v3 = ap_cmov_lt_i16(v5, v3, v4);
    ap_st_i8((char *)G + ((v2 & 15) * 8 + 1), v0);
    ap_st_u16((char *)G + ((v0 & 7) * 8 + 2), v2);
    v0 = ap_dot_acc_vi4(v4, v0, v1);
    v0 = ap_vadd_vi32(v1, v0);
    v4 = ap_vreduce_max_vi32(v0);
    v0 = ap_sub_u4(v1, v4);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5;
  OUT[6] = q0[0] ^ q1[1]; OUT[7] = q2[0] ^ (q3[1] >> 3); return 0; }
