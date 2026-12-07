#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[14]; int nloop = 24, nlim = 19;
static const long long INIT[26] = {295,(long long)0xd827d15d383bd3e8ULL,(long long)0x847b187c30909b04ULL,(long long)0xa7b8bab2efb8fd7bULL,(long long)0xd9286440b1c31b84ULL,11,125,-59,-140,(long long)0x80327c1e8717721cULL,(long long)0x26f5abe65fdba5f7ULL,(long long)0x916d4c02978bb517ULL,(long long)0xdeb4ea9d04ed02d2ULL,(long long)0xf2d09ad52fb06972ULL,(long long)0xdd59b66278913863ULL,18,-158,(long long)0x76d9bef4a66285a2ULL,256,(long long)0x6f0fd584efdbdf97ULL,(long long)0xd1c818ebd379ac1bULL,(long long)0x9cd6444f1246ec9eULL,(long long)0x7fae958dad534cfbULL,(long long)0xb8b9cbc4b288496ULL,-56,(long long)0x24e53f5c1f7ef3dfULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_add_u32(v1, v3);
  v2 = ap_xor_u4(v0, v0);
  v1 = ap_mul_u64(v2, v2);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_nand_i4(v2, v0);
  v0 = ap_xor_i16(v2, v2);
  v1 = ap_add_i4(v0, v0);
  v3 = ap_or_i8(v3, v2);
  v0 = ap_xor_u16(v0, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  ap_st_i32((char *)G + ((v0 & 15) * 8 + 4), v6);
  for (int i1 = 0; i1 < 8; i1++) {
    q3 = ap_ld_u128((char *)G + (v4 & 3) * 16);
    v9 = ap_slice(v5, 33, 4);
    v9 = ap_vmul_vi8(v4, v4);
    v2 = ap_shl_i16(v6, (v9) & 7);
  }
  v4 = ap_shr_u8(v4, (v1) & 7);
  ap_st_i8((char *)G + ((v1 & 3) * 8 + 1), v1);
  v3 = ap_pack_64_32(v4, v0);
  v2 = ap_nor_u64(v7, v7);
  v1 = ap_vmul_vu16(v0, v2);
  v9 = ap_or_u8(v0, v3);
  for (int i11 = 0; i11 < 33; i11++) {
    v3 = ap_add_u8(v6, v5);
    v9 = ap_and_u32(v2, v2);
    ap_st_i64((char *)G + ((v7 & 15) * 8 + 0), v6);
    v5 = (ap_word)((unsigned long long)(v0) * (unsigned long long)(v3) + 1ULL);
    v7 = ap_abs_vi32(v4);
    ;
  }
  v8 = ap_dot_acc_vu4(v9, v8, v3);
  v7 = ap_shl_u16(v6, (v6) & 7);
  for (int i18 = 0; i18 < 8; i18++) {
    v9 = ap_dot_vu16(v4, v6);
    v9 = ap_shr_u4(v5, (v8) & 7);
    v8 = (ap_word)((unsigned long long)(v3) * (unsigned long long)(v2) + 305419896ULL);
    v4 = ap_dot_acc_vi4(v6, v9, v8);
    v5 = ap_or_u16(v9, v1);
    v9 = h1(v2, v7);
    v6 = ap_abs_vu8(v8);
    v1 = ap_add_u64(v1, v9);
  }
  for (int i26 = 0; i26 < nloop; i26++) {
    v4 = ap_div_u64(v5, ((v8) & 7) | 1);
    v4 = ap_vmul_rep_vu32(v1, v5);
    v8 = h0(v1, v5);
    v3 = ap_slice(v5, 54, 27);
    v9 = ap_ld_be64((char *)G + (((v9 & 7) * 8) + 0));
    v5 = ap_ld_i8((char *)G + ((v7 & 15) * 8 + 4));
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9;
  OUT[10] = q0[0] ^ q1[1]; OUT[11] = q2[0] ^ (q3[1] >> 3); return 0; }
