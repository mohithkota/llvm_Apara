#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[20]; int nloop = 21, nlim = 20;
static const long long INIT[32] = {(long long)0xc6e5f71301037c2cULL,(long long)0x7c617c0dda81bc80ULL,(long long)0x5cd0afcb516d7c52ULL,(long long)0xb5e9f1c52f17b270ULL,(long long)0x6ecfab76057ce521ULL,-267,(long long)0x964746aa62b0c591ULL,(long long)0xf2d17f2ef3242548ULL,(long long)0x4205804cf9d5c96aULL,55,(long long)0x7e26171d95a46f5dULL,(long long)0xae88ee8c3cefa38bULL,(long long)0x4ee0ac73674f0243ULL,-231,(long long)0x831849ea24768c58ULL,(long long)0xcfd43abe8a8bae1eULL,(long long)0x676b6f37c1d01292ULL,(long long)0xd018f1ebd1509a77ULL,(long long)0xbba2ac1cb2b77a54ULL,204,(long long)0x79e266bfc6811127ULL,(long long)0x82d9b5cd759b5130ULL,(long long)0xdbf559e17d0a1cc1ULL,(long long)0x258a39ab62005ab4ULL,-275,(long long)0x4b18f9156157fb43ULL,-270,(long long)0x5f2b384df49ecadbULL,(long long)0x82d61608702af009ULL,(long long)0x4871d4578d964728ULL,-61,(long long)0x2711900033ace583ULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v14 = ap_vreduce_add_vi32(v7);
  v2 = ap_nand_i4(v13, v4);
  v15 = ap_shl_i8(v2, (v11) & 7);
  if ((v8 & 15) == 1) { v11 = ap_add_i64(v5, v13); } else { v4 = ap_xor_i64(v7, v3); }
  v6 = ap_abs_vi4(v6);
  v6 = ap_nor_u64(v4, v2);
  { long long ix = 126; for (int j = 0; j < 13; j++) { v0 = ap_mul_i64(v11, ap_ldpi_i16((char *)G, &ix, -2)); v0 = ap_xor_i64(v6, j); } }
  v2 = ap_sub_i4(v5, v14);
  v8 = ap_nor_u64(v10, v4);
  v11 = ap_add_u8(v1, v0);
  for (int i10 = 0; i10 < nlim; i10++) {
    v9 = ap_xnor_u64(v12, v15);
    v6 = ap_sub_i4(v0, v1);
    v12 = (ap_word)((unsigned long long)(v6) * (unsigned long long)(v15) + 5ULL);
    v3 = ap_dot_vu16(v5, v1);
    v2 = ap_and_u8(v4, v15);
    v4 = ap_vadd_vi16(v9, v1);
    ;
  }
  q2[0] = v6; v1 = ap_xor_i64(q3[0], v11);
  q0[0] = v9; v10 = ap_xor_i64(q3[1], v0);
  v2 = ap_slice(v8, 60, 1);
  for (int i19 = 0; i19 < 8; i19++) {
    { long long ix = 8; v5 = ap_xor_i64(v11, ap_ldpi_i32((char *)G, &ix, 2)); v14 = ap_add_i64(v1, ix); }
    ap_st_u128((char *)G + (v9 & 3) * 16, q1);
    v2 = ap_slice(v12, 19, 2);
    v7 = ap_vmul_vu32(v6, v14);
    v4 = v1 ^ ap_set(0, 43257);
    v8 = ap_nand_u32(v1, v13);
  }
  v9 = ap_vadd_vi32(v12, v3);
  v10 = ap_dot_acc_vu32(v8, v6, v6);
  { long long ix = 0; for (int j = 0; j < 20; j++) { v11 = ap_add_i64(v13, ap_ldpi_i16((char *)G, &ix, 2)); v11 = ap_xor_i64(v4, j); } }
  { long long ix = 126; for (int j = 0; j < 20; j++) { v8 = ap_add_i64(v1, ap_ldpi_u16((char *)G, &ix, -3)); v14 = ap_xor_i64(v3, j); } }
  v15 = ap_xor_u4(v6, v0);
  v10 = ap_shr_u32(v8, (v11) & 7);
  ap_st_i64((char *)G + ((v2 & 7) * 8 + 0), v7);
  for (int i32 = 0; i32 < 12; i32++) {
    ap_st_i8((char *)G + ((v6 & 7) * 8 + 4), v4);
    v10 = ap_vreduce_min_vu16(v12);
    v14 = ap_vreduce_min_vu16(v2);
    v10 = (ap_word)((unsigned long long)(v1) * (unsigned long long)(v13) + 32768ULL);
    v8 = ap_vsub_rep_vu8(v1, v1);
    v11 = ap_div_u8(v4, ((v3) & 7) | 1);
  }
  ap_st_i64((char *)G + ((v8 & 3) * 8 + 0), v9);
  for (int i39 = 0; i39 < 33; i39++) {
    v9 = ap_div_i64(v3, ((v9) & 7) | 1);
    v2 = ap_ld_u32((char *)G + ((v5 & 7) * 8 + 0));
    v6 = ap_shr_u64(v11, (v3) & 7);
    v2 = ap_nor_i16(v6, v8);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15;
  OUT[16] = q0[0] ^ q1[1]; OUT[17] = q2[0] ^ (q3[1] >> 3); return 0; }
