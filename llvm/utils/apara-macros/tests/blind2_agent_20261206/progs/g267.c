#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[14]; int nloop = 37, nlim = 21;
static const long long INIT[26] = {-290,(long long)0xd6b9335a0963e3fbULL,-300,(long long)0x85070ccf09b3fdbfULL,(long long)0xda712487b09fb622ULL,(long long)0x67268b167922207ULL,(long long)0x101e0bf35672c6b4ULL,46,204,(long long)0xceed239af765cd0dULL,(long long)0x84e423c2ebee620fULL,(long long)0x6163051579f04715ULL,(long long)0x33ff808e1774b98fULL,(long long)0x7d70913305fe86dULL,-14,279,(long long)0xd92a583df416dc97ULL,(long long)0x3850a64e8f46d4b1ULL,-37,73,-160,-106,-184,-143,(long long)0xde6460422a9cbe0cULL,-58};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < 12; i0++) {
    v8 = ap_xnor_u4(v2, v7);
    v1 = ap_vsub_rep_vi16(v0, v4);
    q0 = ap_ld_u128((char *)G + (v4 & 3) * 16);
    v0 = ap_div_u64(v0, ((v4) & 7) | 1);
    v7 = ap_sub_i32(v9, v6);
    v9 = ap_vmul_rep_vu32(v8, v3);
    q2[0] = v6; v1 = ap_xor_i64(q1[0], v5);
    v3 = ap_and_i8(v3, v2);
    v9 = ap_cmov_ne_i8(v1, v7, v5);
    ;
  }
  for (int i9 = 0; i9 < 33; i9++) {
    v7 = ap_addi_u8(v7, 255);
    v9 = ap_ld_i64((char *)G + ((v6 & 3) * 8 + 0));
    v7 = ap_vreduce_add_vu8(v4);
    v9 = ap_xor_i4(v7, v5);
    v8 = v8 ^ ap_set(7, 37998);
    v3 = ap_shr_u16(v5, (v6) & 7);
    v4 = ap_shl_i32(v6, (v7) & 7);
    ;
  }
  for (int i16 = 0; i16 < 8; i16++) {
    v3 = ap_addi_u32(v4, 255);
    v5 = ap_shr_u16(v6, (v8) & 7);
    v0 = ap_sub_i8(v9, v3);
    v8 = ap_dot_acc_vu4(v1, v7, v9);
    v8 = ap_dot_acc_vu4(v3, v7, v3);
    v6 = ap_cmov_gt_i16(v0, v8, v8);
    v7 = ap_xnor_i64(v0, v4);
    v7 = ap_addi_i64(v2, -32768);
  }
  v7 = ap_ld_i16((char *)G + ((v0 & 15) * 8 + 0));
  v8 = ap_vadd_vu32(v8, v1);
  v6 = ap_shr_i64(v4, (v5) & 7);
  ap_st_u8((char *)G + ((v4 & 3) * 8 + 7), v9);
  v7 = ap_mul_i8(v6, v5);
  for (int i29 = 0; i29 < nlim; i29++) {
    v1 = ap_addi_i8(v3, 5);
    v1 = ap_slice(v0, 38, 27);
    v6 = ap_ld_i16((char *)G + ((v8 & 7) * 8 + 0));
    v9 = ap_cmov_le_i32(v1, v8, v1);
    v8 = ap_vcast_vi32_from_vu32(v6);
    v1 = ap_or_i64(v5, v9);
    ap_st_u128((char *)G + (v0 & 3) * 16, q0);
    v0 = ap_div_i32(v0, ((v3) & 7) | 1);
    v1 = ap_dot_acc_vi4(v9, v3, v0);
    v7 = ap_cmov_eq_i32(v3, v7, v8);
    ;
  }
  { long long ix = 0; for (int j = 0; j < 16; j++) { v9 = ap_xor_i64(v4, ap_ldpi_u32((char *)G, &ix, 1)); v1 = ap_add_i32(v7, j); } }
  for (int i40 = 0; i40 < nlim; i40++) {
    v7 = ap_or_i16(v1, v5);
    v5 = ap_vreduce_min_vu8(v5);
    v5 = ap_ld_i64((char *)G + ((v4 & 15) * 8 + 0));
    v8 = ap_abs_vi8(v6);
    v1 = ap_xor_i64(v0, v3);
    v5 = ap_cmov_ne_u32(v3, v0, v6);
    v9 = ap_mul_u8(v7, v6);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9;
  OUT[10] = q0[0] ^ q1[1]; OUT[11] = q2[0] ^ (q3[1] >> 3); return 0; }
