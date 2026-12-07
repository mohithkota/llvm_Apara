#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[10]; int nloop = 32, nlim = 32;
static const long long INIT[22] = {284,(long long)0xdc2010af2a2423a2ULL,(long long)0x4a5015ef0aefc173ULL,-127,-62,-296,(long long)0xf7d3e635cb89b354ULL,(long long)0xc43b091c25c4106dULL,-50,-114,(long long)0x700018349dc321f5ULL,50,245,-104,(long long)0x48d915468863082eULL,(long long)0xd80b851b7372f020ULL,240,(long long)0xa12336114344f1b8ULL,(long long)0x72e26049553aa516ULL,(long long)0x56a5efe3580835c2ULL,(long long)0xce0a9d7e1875b39bULL,(long long)0xe891cb1691c829f9ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_add_i4(v0, v3);
  v0 = ap_nand_u16(v1, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v4 = ap_dot_vi8(v3, v4);
  for (int i1 = 0; i1 < nloop; i1++) {
    v2 = ap_addi_i64(v1, 100);
    v2 = ap_ld_u16((char *)G + ((v5 & 3) * 8 + 0));
    v3 = ap_xor_i64(v4, v2);
    v4 = v3 ^ ap_set(2, 54273);
    v3 = ap_ld_i8((char *)G + ((v3 & 7) * 8 + 6));
    ;
  }
  v4 = ap_div_u16(v2, ((v2) & 7) | 1);
  v2 = ap_or_i8(v1, v4);
  v5 = ap_sub_u64(v3, v1);
  for (int i9 = 0; i9 < nloop; i9++) {
    v1 = ap_addi_u4(v5, 100);
    v2 = ap_cmov_gt_i64(v5, v4, v1);
    v5 = ap_ld_u8((char *)G + ((v1 & 15) * 8 + 7));
    H[(v4 & 31)] = (unsigned char)(v4);
    v1 = ap_add_i4(v5, v3);
    v1 = v4 ^ ap_set(2, 47195);
    v4 = ap_vmul_vu32(v0, v2);
  }
  v4 = ap_nor_u32(v5, v5);
  q2 = ap_ld_u128((char *)G + (v1 & 3) * 16);
  v0 = ap_dot_vu8(v4, v3);
  for (int i19 = 0; i19 < nloop; i19++) {
    { ap_u256 w = ap_ld_u256((char *)G + (v0 & 1) * 32); w[2] = v4; ap_st_u256((char *)G + (v3 & 1) * 32, w); v2 = ap_pack_64_16(w); }
    v4 = ap_vcast_vu8_from_vi8(v2);
    ap_st_i8((char *)G + ((v4 & 15) * 8 + 3), v0);
    v4 = ap_pack_64_32(v5, v5);
    v4 = ap_add_u32(v3, v5);
    v3 = v3 ^ ap_set(6, 12195);
    v2 = ap_xor_u64(v2, v5);
    v2 = ap_addi_i64(v5, 65535);
    v3 = ap_cmov_ne_i32(v5, v0, v0);
    v5 = ap_xor_u16(v3, v4);
  }
  v3 = ap_and_i64(v5, v5);
  v5 = ap_slice(v0, 56, 15);
  v3 = ap_vsub_rep_vu16(v1, v1);
  for (int i32 = 0; i32 < 33; i32++) {
    v1 = ap_ld_i16((char *)G + ((v1 & 15) * 8 + 4));
    v4 = ap_or_u8(v3, v4);
    v4 = ap_vmul_rep_vi8(v5, v3);
    v1 = ap_vsub_vi16(v3, v2);
  }
  for (int i36 = 0; i36 < nlim; i36++) {
    v0 = ap_add_i8(v0, v5);
    v5 = ap_add_u4(v4, v1);
    v2 = ap_vcast_vu32_from_vi32(v1);
    v0 = ap_ld_u8((char *)G + ((v0 & 3) * 8 + 0));
    v0 = ap_ld_i64((char *)G + ((v0 & 15) * 8 + 0));
    v1 = ap_cmov_gt_u16(v5, v2, v3);
    v0 = ap_add_i64(v4, v0);
    v0 = ap_addi_u4(v0, -1);
    v1 = v3 ^ ap_set(4, 16196);
    ;
  }
  v3 = ap_vmul_rep_vi16(v5, v5);
  v4 = ap_dot_acc_vu4(v0, v0, v5);
  { long long ix = 0; for (int j = 0; j < 3; j++) { v2 = ap_sub_i64(v0, ap_ldpi_i16((char *)G, &ix, 3)); v5 = ap_xor_i64(v5, j); } }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5;
  OUT[6] = q0[0] ^ q1[1]; OUT[7] = q2[0] ^ (q3[1] >> 3); return 0; }
