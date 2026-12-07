#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[10]; int nloop = 32, nlim = 24;
static const long long INIT[22] = {(long long)0x30a67be9884ff431ULL,(long long)0x83313e278bc03cb9ULL,211,92,(long long)0x1df78a25e201b17fULL,(long long)0x58912caa5814454eULL,(long long)0x2b5933fbf1ca6718ULL,(long long)0x8dd2efbaf91a2b4fULL,-40,(long long)0x35c58c2d0149e1f2ULL,(long long)0x27b7a6aa30b3b749ULL,157,-282,24,(long long)0xaa28fcda2696fe84ULL,(long long)0x1398c38d69cf428cULL,(long long)0x3f352c9d8d1ce8dfULL,-295,(long long)0xd87fada16fed131eULL,(long long)0x26b8b7e3155ab01fULL,67,275};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_add_i16(v1, v0);
  v0 = ap_and_i32(v1, v3);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_add_u32(v2, v2);
  v3 = ap_nor_i4(v1, v2);
  v1 = ap_or_i4(v3, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < nlim; i0++) {
    v0 = ap_vreduce_min_vu4(v2);
    v2 = ap_mul_i64(v5, v0);
    ap_st_i64((char *)G + ((v2 & 15) * 8 + 0), v5);
    v1 = ap_mul_i32(v3, v0);
    v1 = ap_ld_be32((char *)G + (((v3 & 7) * 8) + 0));
    v5 = ap_slice(v4, 60, 51);
    ap_st_u16((char *)G + ((v2 & 3) * 8 + 0), v4);
    v0 = ap_shr_i4(v4, (v2) & 7);
    ;
  }
  v5 = ap_vsub_vi32(v1, v4);
  for (int i9 = 0; i9 < nlim; i9++) {
    q0[1] = v4; v4 = ap_xor_i64(q0[0], v5);
    v5 = ap_xnor_i32(v0, v3);
    v4 = ap_ld_i64((char *)G + ((v5 & 15) * 8 + 0));
    v4 = ap_xor_i32(v1, v4);
    v3 = ap_nor_i64(v4, v2);
    v2 = ap_div_u4(v1, ((v1) & 7) | 1);
    ap_st_i8((char *)G + ((v2 & 7) * 8 + 2), v5);
    v3 = ap_shr_u8(v1, (v4) & 7);
    v1 = ap_addi_i4(v4, 32767);
  }
  v0 = ap_vreduce_max_vi32(v4);
  for (int i19 = 0; i19 < nloop; i19++) {
    v2 = ap_sub_u16(v5, v3);
    if ((v1 & 7) == 0) { v0 = ap_add_i64(v4, v5); } else { v0 = ap_xor_i64(v0, v0); }
    v1 = ap_vcast_vi32_from_vu32(v0);
    v2 = ap_sub_u4(v1, v5);
    v3 = ap_shr_u8(v0, (v1) & 7);
    ;
  }
  v1 = ap_pack_64_32(v4, v1);
  v4 = ap_ld_i32((char *)G + ((v1 & 3) * 8 + 4));
  v1 = ap_div_u8(v3, ((v0) & 7) | 1);
  for (int i27 = 0; i27 < nloop; i27++) {
    v4 = ap_cmov_le_u32(v0, v2, v5);
    v0 = ap_pack_64_32(v2, v1);
    v5 = ap_xnor_u32(v1, v0);
    v2 = ap_ld_u32((char *)G + ((v0 & 3) * 8 + 0));
    v0 = ap_nand_i8(v3, v4);
    v1 = ap_div_u4(v4, ((v5) & 7) | 1);
    q0 = ap_ld_u128((char *)G + (v5 & 3) * 16);
    v3 = ap_shl_u32(v0, (v4) & 7);
    v3 = ap_add_u4(v3, v0);
  }
  q0 = ap_ld_u128((char *)G + (v0 & 3) * 16);
  { long long ix = 0; for (int j = 0; j < 16; j++) { v0 = ap_sub_i64(v3, ap_ldpi_u8((char *)G, &ix, 2)); v3 = ap_xor_i64(v3, j); } }
  v1 = ap_slice(v2, 4, 1);
  v0 = ap_pack_64_32(v0, v3);
  v4 = ap_nor_i8(v2, v2);
  q3 = ap_ld_u128((char *)G + (v4 & 3) * 16);
  v1 = ap_or_i64(v2, v0);
  v1 = (ap_word)((unsigned long long)(v5) * (unsigned long long)(v4) + 32767ULL);
  v1 = ap_div_i32(v4, ((v2) & 7) | 1);
  v1 = ap_slice(v0, 15, 10);
  v1 = ap_pack_64_32(v1, v5);
  for (int i47 = 0; i47 < nlim; i47++) {
    v3 = ap_dot_vu8(v0, v0);
    v2 = ap_ld_u8((char *)G + ((v2 & 15) * 8 + 2));
    v3 = ap_dot_acc_vi32(v5, v5, v0);
    v0 = h0(v5, v1);
    v3 = ap_addi_i4(v2, -305419896);
    v4 = ap_or_u64(v2, v0);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5;
  OUT[6] = q0[0] ^ q1[1]; OUT[7] = q2[0] ^ (q3[1] >> 3); return 0; }
