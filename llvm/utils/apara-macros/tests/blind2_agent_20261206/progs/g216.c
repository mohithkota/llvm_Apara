#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[14]; int nloop = 20, nlim = 30;
static const long long INIT[26] = {(long long)0x1bbf5b9c60a2e073ULL,(long long)0x589096b842a6c19fULL,253,(long long)0x76cb2f022653bca0ULL,(long long)0x76eeaced47aec513ULL,(long long)0xb35e690718805651ULL,(long long)0x9be77a59092f5123ULL,(long long)0x60b24df5027d157fULL,(long long)0x49e7fe2085ffcd7eULL,97,-173,-4,(long long)0x49eb38bde845bedcULL,119,(long long)0xe3a3d8fc41bc0412ULL,285,76,(long long)0x4f3381a6c0f4b313ULL,(long long)0x9cff5d92ec7451a3ULL,(long long)0x17105a06585b77b4ULL,(long long)0x45586bf230f8374aULL,269,-283,(long long)0x43081a107423cb59ULL,-97,(long long)0xa1905b30a17ebbb9ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_or_u8(v1, v2);
  v3 = ap_or_u16(v2, v3);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_xor_u16(v3, v1);
  v1 = ap_mul_u16(v1, v3);
  v3 = ap_and_u32(v2, v0);
  v0 = ap_or_u16(v2, v3);
  v3 = ap_and_i32(v1, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < 12; i0++) {
    v8 = ap_slice(v3, 62, 58);
    v3 = ap_vcast_vu16_from_vi16(v8);
    v3 = ap_shl_u4(v7, (v2) & 7);
    v8 = ap_mul_u64(v5, v8);
    v4 = (ap_word)((unsigned long long)(v9) * (unsigned long long)(v5) + 127ULL);
    v9 = ap_addi_u64(v2, 100);
    v8 = ap_slice(v8, 3, 0);
    v9 = ap_nand_u32(v4, v9);
  }
  v2 = ap_dot_vi8(v6, v2);
  v3 = ap_cmov_lt_i64(v2, v5, v7);
  q1[0] = v1; v2 = ap_xor_i64(q3[1], v9);
  if ((v9 & 1) != 0) { v9 = ap_add_i64(v6, v6); } else { v7 = ap_xor_i64(v0, v0); }
  v7 = ap_or_i32(v7, v8);
  v8 = ap_nor_u64(v8, v6);
  v0 = ap_cmov_ne_i32(v9, v8, v1);
  for (int i15 = 0; i15 < nloop; i15++) {
    v5 = ap_addi_u64(v2, 1);
    v2 = ap_ld_i8((char *)G + ((v0 & 15) * 8 + 4));
    q2 = ap_ld_u128((char *)G + (v8 & 3) * 16);
    q0 = ap_ld_u128((char *)G + (v5 & 3) * 16);
    v1 = ap_vsub_rep_vu16(v5, v5);
    v0 = ap_div_i32(v1, ((v7) & 7) | 1);
    v6 = ap_vsub_rep_vi32(v6, v6);
    q0 = ap_ld_u128((char *)G + (v6 & 3) * 16);
    v5 = ap_abs_vu8(v5);
    v0 = ap_addi_u4(v4, 1);
    ;
  }
  v0 = ap_ld_i64((char *)G + ((v4 & 3) * 8 + 0));
  { long long ix = 0; for (int j = 0; j < 25; j++) { v7 = ap_add_i64(v0, ap_ldpi_u32((char *)G, &ix, 1)); v0 = ap_add_i32(v8, j); } }
  for (int i27 = 0; i27 < 16; i27++) {
    v1 = ap_addi_u4(v7, -1);
    v6 = ap_abs_vi8(v8);
    v3 = ap_dot_acc_vi16(v2, v2, v0);
    v1 = ap_vmul_vu16(v5, v7);
    q2 = ap_ld_u128((char *)G + (v2 & 3) * 16);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9;
  OUT[10] = q0[0] ^ q1[1]; OUT[11] = q2[0] ^ (q3[1] >> 3); return 0; }
