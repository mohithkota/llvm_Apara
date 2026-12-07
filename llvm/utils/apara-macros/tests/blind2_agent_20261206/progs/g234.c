#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[20]; int nloop = 12, nlim = 37;
static const long long INIT[32] = {217,-66,55,(long long)0xe0d4ba219cb0f02bULL,(long long)0x63c876f66cb20f10ULL,(long long)0x638581d406d17445ULL,-16,-282,5,(long long)0xb829d598b22e3cebULL,(long long)0x4d75d668bfc1df3eULL,(long long)0x6ceca8053bba6a1aULL,139,-295,(long long)0x3bfcd48dfa404801ULL,(long long)0xa6e46548a62bbd01ULL,-93,(long long)0xee557e209bcab4a6ULL,(long long)0xe0d33b025a7530afULL,-197,(long long)0x923707e2f9cbceadULL,-248,(long long)0xa71e4d2f7bfe1e56ULL,(long long)0x2b224454126be4beULL,(long long)0x6748bdea0da5cfe3ULL,-230,(long long)0x68e74ad0637f9c4aULL,-111,(long long)0xa840c8198fc86645ULL,(long long)0xd887802004321d16ULL,-298,(long long)0xede92d1119f2c811ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_xor_u32(v0, v1);
  v3 = ap_mul_i32(v2, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v15 = ap_ld_i8((char *)G + ((v13 & 7) * 8 + 0));
  { long long ix = 0; for (int j = 0; j < 26; j++) { v4 = ap_xor_i64(v8, ap_ldpi_u8((char *)G, &ix, 1)); v6 = ap_add_i32(v15, j); } }
  for (int i2 = 0; i2 < nlim; i2++) {
    v6 = ap_vcast_vi16_from_vu16(v15);
    v15 = ap_vmul_vu32(v15, v2);
    if ((v3 & 1) == 0) { v13 = ap_add_i64(v12, v0); } else { v12 = ap_xor_i64(v15, v0); }
    v4 = ap_addi_i64(v7, 305419896);
    v4 = ap_vadd_vu16(v3, v8);
  }
  v1 = ap_nand_i8(v9, v1);
  v13 = v2 ^ ap_set(6, 59831);
  v4 = ap_ld_u32((char *)G + ((v4 & 15) * 8 + 0));
  v10 = ap_add_i8(v12, v12);
  v11 = ap_cmov_le_i16(v14, v14, v14);
  v9 = ap_shr_i8(v13, (v13) & 7);
  for (int i13 = 0; i13 < 8; i13++) {
    v14 = ap_ld_i8((char *)G + ((v0 & 7) * 8 + 3));
    v0 = ap_shr_u16(v11, (v7) & 7);
    v12 = ap_or_u8(v0, v5);
    v12 = ap_ld_be64((char *)G + (((v10 & 7) * 8) + 0));
    v3 = ap_div_u32(v6, ((v10) & 7) | 1);
    v14 = ap_xnor_u8(v1, v7);
    ;
  }
  v10 = ap_dot_vu4(v4, v12);
  v9 = ap_cmov_eq_i8(v10, v9, v0);
  v1 = ap_div_u32(v14, ((v7) & 7) | 1);
  for (int i22 = 0; i22 < nlim; i22++) {
    v11 = ap_vreduce_min_vu32(v11);
    v2 = ap_slice(v9, 17, 15);
    v6 = ap_shr_u32(v0, (v11) & 7);
    v4 = ap_sub_u8(v11, v5);
    v2 = ap_mul_u64(v11, v6);
    v3 = ap_shl_i4(v0, (v3) & 7);
    v5 = h0(v14, v5);
    v8 = ap_xnor_i64(v4, v7);
    v6 = ap_ld_i64((char *)G + ((v12 & 3) * 8 + 0));
  }
  for (int i31 = 0; i31 < nlim; i31++) {
    v14 = ap_ld_be32((char *)G + (((v1 & 7) * 8) + 0));
    ap_st_u128((char *)G + (v6 & 3) * 16, q3);
    v9 = ap_dot_acc_vi16(v4, v6, v1);
    v12 = ap_addi_i64(v2, 1);
    v2 = ap_dot_acc_vu16(v14, v2, v6);
  }
  for (int i36 = 0; i36 < nlim; i36++) {
    v8 = ap_xor_u8(v15, v0);
    v2 = ap_dot_acc_vi8(v15, v3, v8);
    v14 = ap_nor_i4(v2, v6);
    v10 = ap_cmov_le_u32(v2, v1, v15);
    { ap_u256 w = ap_ld_u256((char *)G + (v6 & 1) * 32); w[3] = v1; ap_st_u256((char *)G + (v14 & 1) * 32, w); v6 = ap_pack_64_16(w); }
    ;
  }
  v5 = ap_dot_vi16(v14, v4);
  v15 = ap_div_i16(v13, ((v4) & 7) | 1);
  v15 = ap_addi_i16(v14, -100);
  v2 = ap_ld_u64((char *)G + ((v3 & 15) * 8 + 0));
  ap_st_u32((char *)G + ((v7 & 15) * 8 + 0), v6);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15;
  OUT[16] = q0[0] ^ q1[1]; OUT[17] = q2[0] ^ (q3[1] >> 3); return 0; }
