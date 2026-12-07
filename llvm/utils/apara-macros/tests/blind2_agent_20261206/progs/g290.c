#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[34]; int nloop = 40, nlim = 37;
static const long long INIT[46] = {(long long)0xa9dba813f383708ULL,(long long)0xcc081001d601983ULL,(long long)0xdc3e3531b2bfbed5ULL,259,55,(long long)0x4fb3bc3e07db59c8ULL,(long long)0xee5c96d67f49c722ULL,(long long)0x82ab5d3ad14b874aULL,(long long)0xbead199f90d35b56ULL,-61,(long long)0x46abba56a4f015ceULL,(long long)0xc29f37d084b49b00ULL,36,-116,(long long)0x6be860c48db0efb7ULL,(long long)0x421a6b4987c3cafcULL,-151,(long long)0xd824f8f8ec1b0e5ULL,(long long)0xb75162d1510715e5ULL,-135,-199,38,50,129,-124,(long long)0xa5ccc21154d3425dULL,(long long)0xc7f1ba684e07db86ULL,(long long)0x655302217a48dc1ULL,(long long)0x86bc90ba5990f9b4ULL,-128,-55,-114,(long long)0x7b9270e770acbb74ULL,199,(long long)0xf751cd92e06395c1ULL,(long long)0x6508143418e077b7ULL,-76,-274,-54,189,(long long)0xddb91789e6a14b01ULL,(long long)0xe44ad89b3339294dULL,(long long)0x25dee09099d5757dULL,(long long)0x6687cceb4e1f4b44ULL,(long long)0xac3a83616d26b677ULL,(long long)0x4cdc33f64fbed2ddULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_or_u16(v3, v3);
  v1 = ap_or_u64(v0, v0);
  v2 = ap_xnor_u4(v0, v1);
  v3 = ap_sub_u4(v0, v1);
  v1 = ap_nor_u8(v3, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < nlim; i0++) {
    v25 = ap_vsub_rep_vu32(v10, v15);
    v0 = ap_cmov_ne_i4(v20, v19, v19);
    v6 = ap_cmov_le_i32(v28, v25, v28);
    v12 = ap_div_i64(v23, ((v20) & 7) | 1);
    v12 = ap_mul_u32(v20, v24);
    v7 = ap_vreduce_add_vi4(v28);
    ;
  }
  v7 = ap_pack_64_32(v3, v24);
  v4 = ap_slice(v27, 50, 8);
  v11 = ap_or_u4(v3, v16);
  { long long ix = 0; for (int j = 0; j < 16; j++) { v6 = ap_xor_i64(v22, ap_ldpi_u8((char *)G, &ix, 1)); v20 = ap_add_i32(v16, j); } }
  for (int i10 = 0; i10 < nlim; i10++) {
    v19 = ap_slice(v18, 53, 21);
    v2 = ap_or_u8(v4, v18);
    v10 = ap_cmov_eq_i16(v22, v28, v21);
    v4 = ap_ld_u8((char *)G + ((v1 & 15) * 8 + 0));
    v5 = ap_shl_i16(v18, (v25) & 7);
    q0[0] = v12; v14 = ap_xor_i64(q1[0], v24);
    ;
  }
  ap_st_u128((char *)G + (v27 & 3) * 16, q3);
  ap_st_u8((char *)G + ((v1 & 15) * 8 + 7), v18);
  v10 = ap_pack_64_32(v0, v15);
  ap_st_u16((char *)G + ((v18 & 15) * 8 + 4), v15);
  v4 = ap_pack_64_32(v15, v12);
  for (int i21 = 0; i21 < nlim; i21++) {
    ap_st_u64((char *)G + ((v28 & 7) * 8 + 0), v2);
    v22 = ap_shl_u4(v6, (v1) & 7);
    v9 = ap_vreduce_min_vu16(v17);
    v20 = ap_vsub_vu8(v23, v16);
    { ap_u256 w = ap_ld_u256((char *)G + (v24 & 1) * 32); w[1] = v12; ap_st_u256((char *)G + (v4 & 1) * 32, w); v0 = ap_pack_64_16(w); }
    v7 = ap_xor_u8(v23, v7);
    v29 = ap_addi_u4(v4, -100);
    v3 = ap_dot_acc_vi8(v15, v20, v2);
    v9 = ap_and_i16(v10, v2);
    ;
  }
  v13 = ap_dot_acc_vu32(v14, v17, v14);
  for (int i31 = 0; i31 < nlim; i31++) {
    if ((v8 & 3) != 0) { v19 = ap_add_i64(v20, v13); } else { v6 = ap_xor_i64(v18, v24); }
    v29 = ap_ld_i64((char *)G + ((v15 & 15) * 8 + 0));
    v13 = ap_nor_u32(v27, v9);
    v9 = ap_slice(v24, 28, 12);
    v21 = ap_nor_i32(v15, v25);
    v5 = ap_xor_i16(v26, v15);
    v27 = ap_vsub_vi8(v22, v10);
    v18 = ap_addi_u64(v0, -305419896);
    v26 = ap_shl_u64(v14, (v8) & 7);
    v16 = ap_cmov_lt_i4(v25, v22, v21);
    ;
  }
  v5 = ap_ld_be32(H + ((v20 & 7) * 4));
  { long long ix = 0; for (int j = 0; j < 3; j++) { v9 = ap_add_i64(v9, ap_ldpi_u8((char *)G, &ix, 2)); v6 = ap_xor_i64(v22, j); } }
  v22 = ap_dot_vu4(v29, v24);
  for (int i44 = 0; i44 < 33; i44++) {
    v29 = ap_shr_i8(v28, (v9) & 7);
    v2 = ap_vreduce_min_vi4(v10);
    v10 = ap_cmov_lt_i64(v18, v6, v22);
    v19 = ap_nor_u4(v20, v20);
    v24 = ap_slice(v11, 1, 1);
    v2 = ap_ld_u64((char *)G + ((v7 & 15) * 8 + 0));
    ap_st_i16((char *)G + ((v22 & 7) * 8 + 0), v15);
    v9 = ap_vreduce_max_vu4(v7);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
