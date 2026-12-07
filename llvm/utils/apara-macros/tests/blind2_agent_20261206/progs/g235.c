#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[20]; int nloop = 11, nlim = 15;
static const long long INIT[32] = {(long long)0x4065c2ab05a8680eULL,-244,(long long)0xd57e9fc7dec9ee01ULL,(long long)0x2cfa6683e7e7b816ULL,(long long)0x4a07b74a6edd54a7ULL,(long long)0xbac134d1eecd04b3ULL,(long long)0xb9dbffd4b6d3106aULL,(long long)0xd6e4045a1ae63c67ULL,(long long)0xc311c20682a7a3a9ULL,(long long)0xc8f2e152fa1e0ed7ULL,(long long)0x1430de71441423a2ULL,(long long)0xd8f8607a31f67b47ULL,(long long)0x5fe6f2a5326cf882ULL,50,(long long)0x7310acced3a224eULL,(long long)0xc8e3db73b232a6a0ULL,114,171,102,(long long)0x90b0bbf7497cc595ULL,100,88,3,13,(long long)0x64752adf02eb5198ULL,(long long)0xe2cae7ddf878320ULL,(long long)0xc87f916daca72b53ULL,-26,-121,(long long)0x4ead80d8eaef0445ULL,60,-239};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_sub_i4(v3, v1);
  v1 = ap_xor_i4(v3, v3);
  v1 = ap_mul_u32(v2, v1);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_nor_i64(v0, v3);
  v2 = ap_and_i4(v3, v2);
  v2 = ap_add_u4(v3, v2);
  v0 = ap_xnor_u16(v0, v2);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v13 = ap_nand_u64(v14, v6);
  v10 = ap_addi_i32(v6, 305419896);
  v7 = ap_div_i32(v4, ((v12) & 7) | 1);
  v11 = ap_shr_u4(v13, (v2) & 7);
  v14 = ap_ld_u64((char *)G + ((v12 & 3) * 8 + 0));
  v8 = ap_addi_i4(v12, 100);
  v7 = ap_slice(v3, 5, 2);
  v15 = ap_addi_i4(v10, -305419896);
  v4 = ap_slice(v13, 52, 22);
  v9 = ap_ld_be64((char *)G + (((v4 & 7) * 8) + 0));
  v2 = ap_cmov_ne_u32(v9, v4, v1);
  v2 = ap_slice(v0, 38, 18);
  for (int i12 = 0; i12 < nlim; i12++) {
    v8 = ap_sub_i64(v14, v9);
    H[(v4 & 31)] = (unsigned char)(v0);
    v9 = ap_slice(v5, 62, 11);
    ap_st_u8((char *)G + ((v4 & 7) * 8 + 2), v12);
    v0 = ap_vadd_rep_vi8(v10, v13);
    v12 = h1(v0, v12);
    v14 = ap_addi_i64(v6, 5);
    v12 = ap_ld_u16((char *)G + ((v8 & 7) * 8 + 2));
  }
  v5 = ap_dot_vi8(v6, v13);
  v14 = ap_shr_u64(v9, (v6) & 7);
  for (int i22 = 0; i22 < nlim; i22++) {
    v9 = ap_ld_i16((char *)G + ((v13 & 15) * 8 + 6));
    v12 = ap_addi_u32(v10, 128);
    v12 = ap_or_u64(v15, v15);
    v5 = ap_dot_vi4(v4, v10);
    v9 = ap_slice(v9, 22, 4);
    if ((v2 & 15) != 1) { v12 = ap_add_i64(v14, v6); } else { v11 = ap_xor_i64(v10, v12); }
    H[(v10 & 31)] = (unsigned char)(v1);
    ;
  }
  { long long ix = 0; for (int j = 0; j < 14; j++) { v0 = ap_sub_i64(v8, ap_ldpi_u16((char *)G, &ix, 3)); v6 = ap_xor_i64(v10, j); } }
  v14 = ap_nor_u16(v11, v8);
  v6 = ap_ld_be64((char *)G + (((v6 & 7) * 8) + 0));
  v3 = ap_mul_u32(v7, v3);
  v9 = ap_shr_i64(v10, (v5) & 7);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15;
  OUT[16] = q0[0] ^ q1[1]; OUT[17] = q2[0] ^ (q3[1] >> 3); return 0; }
