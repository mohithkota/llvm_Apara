#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[20]; int nloop = 40, nlim = 33;
static const long long INIT[32] = {197,(long long)0x2bfd6dfdc68c8f94ULL,(long long)0x884ad0794171b98fULL,(long long)0xb95502819b221faeULL,(long long)0xa21ddc2d90801b7ULL,29,41,(long long)0x8cabf9ad013f3e2dULL,(long long)0xc97ea9c979663afaULL,(long long)0xc29b2b5a10869ebfULL,(long long)0x170d15d53a3c1a3fULL,(long long)0xbcb2ff5c9d352accULL,(long long)0xfe82943b2676e220ULL,66,(long long)0xa57f6db896c51e3eULL,(long long)0x467c6cccd78b21e6ULL,(long long)0xd0a52a2923e5a4c8ULL,-126,(long long)0x2d8fbf2b340f7734ULL,(long long)0x5228ad90fc52be41ULL,214,170,(long long)0x99841108b77ad31dULL,(long long)0xecb7964244374702ULL,(long long)0x797d5a59101f1c3ULL,-109,44,(long long)0xb4ee6ac6943b3edeULL,(long long)0xff05c29af82939a8ULL,-120,(long long)0xb753b64a6f890051ULL,-270};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v5 = ap_cmov_gt_u4(v0, v12, v13);
  for (int i1 = 0; i1 < nlim; i1++) {
    v12 = ap_pack_64_32(v6, v13);
    v0 = ap_vmul_vi8(v11, v14);
    v0 = ap_nor_i4(v0, v5);
    v10 = ap_ld_u64((char *)G + ((v6 & 15) * 8 + 0));
    v8 = ap_add_u64(v3, v3);
    v10 = ap_nand_i16(v12, v15);
  }
  for (int i7 = 0; i7 < nlim; i7++) {
    v8 = ap_ld_i64((char *)G + ((v8 & 7) * 8 + 0));
    v14 = ap_vcast_vi8_from_vu8(v0);
    { ap_u256 w = ap_ld_u256((char *)G + (v6 & 1) * 32); w[0] = v5; ap_st_u256((char *)G + (v7 & 1) * 32, w); v4 = ap_pack_64_16(w); }
    v6 = ap_cmov_ge_i64(v5, v10, v7);
    v12 = ap_addi_i4(v4, -1);
    v5 = ap_vcast_vi8_from_vu8(v1);
  }
  v13 = ap_vsub_vu8(v3, v13);
  v4 = ap_addi_i16(v1, 305419896);
  for (int i15 = 0; i15 < nloop; i15++) {
    { ap_u256 w = ap_ld_u256((char *)G + (v0 & 1) * 32); w[0] = v1; ap_st_u256((char *)G + (v11 & 1) * 32, w); v0 = ap_pack_64_16(w); }
    v13 = ap_ld_u64((char *)G + ((v2 & 7) * 8 + 0));
    v2 = ap_add_i32(v3, v3);
    v13 = ap_vcast_vu16_from_vi16(v0);
    v2 = ap_nand_i16(v8, v13);
    v7 = ap_sub_u8(v8, v4);
    v7 = ap_and_u4(v6, v9);
    v2 = ap_mul_i16(v5, v3);
  }
  v9 = ap_addi_i8(v0, -32768);
  v12 = ap_div_u64(v14, ((v11) & 7) | 1);
  for (int i25 = 0; i25 < nlim; i25++) {
    v4 = ap_shl_i16(v6, (v14) & 7);
    v9 = ap_addi_i8(v3, -305419896);
    v3 = ap_vreduce_min_vi4(v6);
    { long long ix = 16; v12 = ap_xor_i64(v6, ap_ldpi_i8((char *)G, &ix, 2)); v4 = ap_add_i64(v6, ix); }
    v2 = ap_div_u64(v5, ((v15) & 7) | 1);
    v12 = v9 ^ ap_set(3, 9808);
    v2 = ap_addi_u4(v15, 255);
    { long long ix = 56; v5 = ap_xor_i64(v13, ap_ldpi_u16((char *)G, &ix, 2)); v12 = ap_add_i64(v3, ix); }
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15;
  OUT[16] = q0[0] ^ q1[1]; OUT[17] = q2[0] ^ (q3[1] >> 3); return 0; }
