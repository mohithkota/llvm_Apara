#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[10]; int nloop = 10, nlim = 9;
static const long long INIT[22] = {-27,150,-284,(long long)0x75b572b5707f6348ULL,(long long)0xda52b3f7a5f81894ULL,(long long)0xb369649eb452bd34ULL,(long long)0x19d757b7a633a674ULL,(long long)0xaf8716d93ad7003bULL,1,-176,-167,(long long)0xdc6955852919bdd6ULL,(long long)0xd1fde9d87cd0c273ULL,280,(long long)0xa64a1eaaac5c76f9ULL,-174,(long long)0xa69e69448a9f9c37ULL,(long long)0xbbd493dbfd62d4bULL,(long long)0x5b4b1ae9b0431f95ULL,181,(long long)0xaf96920bfeaa80caULL,(long long)0x374ad453e1a80e30ULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  { long long ix = 124; for (int j = 0; j < 10; j++) { v2 = ap_sub_i64(v4, ap_ldpi_i32((char *)G, &ix, -3)); v0 = ap_add_i32(v4, j); } }
  for (int i1 = 0; i1 < nloop; i1++) {
    v0 = ap_shr_u4(v2, (v5) & 7);
    ap_st_u8((char *)G + ((v0 & 3) * 8 + 0), v4);
    v3 = ap_dot_vu16(v1, v0);
    v5 = ap_nand_i8(v2, v5);
    v0 = ap_vadd_vi8(v2, v4);
    v0 = ap_ld_u8((char *)G + ((v1 & 7) * 8 + 0));
    q3 = ap_ld_u128((char *)G + (v1 & 3) * 16);
    ;
  }
  for (int i8 = 0; i8 < nloop; i8++) {
    v0 = ap_nand_u16(v5, v5);
    v1 = ap_add_i8(v4, v5);
    v3 = ap_vcast_vu16_from_vi16(v0);
    v1 = ap_ld_be32(H + ((v5 & 7) * 4));
    v1 = ap_dot_acc_vi32(v3, v0, v3);
    q1[1] = v3; v1 = ap_xor_i64(q3[0], v0);
    v5 = ap_xnor_u16(v5, v0);
    { ap_u256 w = ap_ld_u256((char *)G + (v1 & 1) * 32); w[3] = v1; ap_st_u256((char *)G + (v3 & 1) * 32, w); v5 = ap_pack_64_16(w); }
    v1 = v1 ^ ap_set(6, 49744);
    v2 = ap_ld_i8((char *)G + ((v4 & 7) * 8 + 0));
    ;
  }
  { long long ix = 0; for (int j = 0; j < 19; j++) { v4 = ap_mul_i64(v4, ap_ldpi_i8((char *)G, &ix, 1)); v1 = ap_add_i32(v4, j); } }
  v2 = ap_vcast_vu8_from_vi8(v2);
  v3 = ap_ld_u64((char *)G + ((v1 & 7) * 8 + 0));
  v2 = ap_dot_vi16(v1, v1);
  v1 = ap_vadd_rep_vu16(v4, v4);
  q1[0] = v0; v0 = ap_xor_i64(q2[1], v4);
  { long long ix = 40; v5 = ap_xor_i64(v1, ap_ldpi_u32((char *)G, &ix, 1)); v2 = ap_add_i64(v4, ix); }
  v3 = ap_ld_be64((char *)G + (((v3 & 7) * 8) + 0));
  for (int i26 = 0; i26 < 8; i26++) {
    ap_st_u16(H + ((v0 & 7) * 4 / 2) * 2, v1);
    v5 = ap_vsub_rep_vu16(v4, v5);
    v4 = (ap_word)((unsigned long long)(v4) * (unsigned long long)(v2) + 1ULL);
    v5 = ap_dot_acc_vu8(v4, v2, v2);
    v1 = ap_cmov_ge_u8(v5, v4, v2);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5;
  OUT[6] = q0[0] ^ q1[1]; OUT[7] = q2[0] ^ (q3[1] >> 3); return 0; }
