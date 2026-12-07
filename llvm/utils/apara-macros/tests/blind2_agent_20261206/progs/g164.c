#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[10]; int nloop = 28, nlim = 16;
static const long long INIT[22] = {(long long)0x6266f0f89ae48a47ULL,(long long)0x65e2eb336a388cfbULL,(long long)0x960a337ddd191dc0ULL,(long long)0x4e71db98d85fc77aULL,(long long)0xd42c66f81c423e16ULL,(long long)0x132d791ef1c7c25cULL,267,(long long)0xb1cb177b168df6b9ULL,(long long)0xfef0588c5bcb6e3ULL,(long long)0xb3032ebb084737c0ULL,(long long)0xd0e820bde4e1ca85ULL,(long long)0x321a90ebc181b501ULL,153,(long long)0xe71b3b2808f33eb5ULL,(long long)0x332c3be414ab337cULL,-259,158,(long long)0xccc46cec0ea1e5ffULL,-153,21,(long long)0x99c1e6602324d845ULL,51};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_mul_u64(v0, v3);
  v2 = ap_sub_u8(v3, v2);
  v1 = ap_nor_u4(v1, v2);
  v1 = ap_or_i64(v1, v0);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_add_i32(v1, v0);
  v1 = ap_or_u64(v1, v3);
  v2 = ap_or_u16(v1, v0);
  v1 = ap_sub_u16(v3, v2);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < nlim; i0++) {
    v3 = ap_abs_vi32(v3);
    v2 = ap_ld_i32((char *)G + ((v0 & 7) * 8 + 0));
    v5 = ap_vadd_rep_vi16(v5, v0);
    v3 = ap_cmov_ge_i64(v3, v0, v4);
    v5 = ap_dot_acc_vu8(v1, v3, v2);
    v2 = ap_addi_i4(v4, 32767);
    v1 = ap_nand_i64(v0, v0);
    v5 = ap_div_u32(v3, ((v1) & 7) | 1);
    v2 = ap_add_u4(v4, v2);
    v4 = ap_add_i4(v0, v5);
    ;
  }
  v4 = v3 ^ ap_set(6, 31852);
  v3 = ap_vcast_vi32_from_vu32(v1);
  v5 = ap_mul_i16(v3, v3);
  v4 = ap_slice(v0, 36, 4);
  v4 = ap_ld_be32((char *)G + (((v3 & 7) * 8) + 0));
  { long long ix = 126; for (int j = 0; j < 25; j++) { v5 = ap_sub_i64(v4, ap_ldpi_u16((char *)G, &ix, -2)); v1 = ap_xor_i64(v3, j); } }
  for (int i16 = 0; i16 < 8; i16++) {
    v2 = ap_mul_i8(v3, v2);
    v0 = ap_or_i8(v3, v4);
    q2[1] = v1; v3 = ap_xor_i64(q0[0], v5);
    v0 = ap_ld_u16((char *)G + ((v1 & 15) * 8 + 0));
    ap_st_u128((char *)G + (v2 & 3) * 16, q2);
    v4 = ap_ld_be64((char *)G + (((v5 & 7) * 8) + 0));
    v2 = (ap_word)((unsigned long long)(v2) * (unsigned long long)(v4) + 127ULL);
    q2[0] = v3; v0 = ap_xor_i64(q3[0], v0);
  }
  v0 = ap_add_u8(v5, v3);
  v3 = ap_shr_u64(v4, (v5) & 7);
  for (int i26 = 0; i26 < nlim; i26++) {
    v1 = ap_dot_acc_vu16(v3, v3, v0);
    v1 = ap_ld_i16((char *)G + ((v1 & 7) * 8 + 2));
    v5 = ap_vreduce_add_vu4(v0);
    q2 = ap_ld_u128((char *)G + (v4 & 3) * 16);
    v1 = (ap_word)((unsigned long long)(v0) * (unsigned long long)(v5) + 127ULL);
    q2[1] = v2; v2 = ap_xor_i64(q2[0], v0);
    v2 = ap_ld_be64((char *)G + (((v2 & 7) * 8) + 0));
    v1 = ap_div_u64(v2, ((v4) & 7) | 1);
    v4 = ap_vreduce_add_vi8(v4);
  }
  for (int i35 = 0; i35 < nlim; i35++) {
    ap_st_u64((char *)G + ((v4 & 3) * 8 + 0), v1);
    v2 = ap_addi_i32(v1, -305419896);
    v5 = ap_or_i16(v0, v1);
    v1 = ap_dot_acc_vi4(v0, v0, v2);
    ;
  }
  v2 = ap_dot_acc_vu16(v5, v0, v5);
  for (int i40 = 0; i40 < nloop; i40++) {
    v1 = ap_cmov_lt_u8(v0, v4, v0);
    v2 = ap_nand_i8(v3, v4);
    v1 = ap_pack_64_32(v2, v5);
    v0 = ap_shl_u8(v1, (v2) & 7);
    v4 = ap_vmul_rep_vu8(v1, v5);
    v3 = ap_vreduce_add_vi4(v1);
    v5 = ap_dot_vi4(v5, v0);
    v5 = ap_vmul_vu16(v3, v4);
    v4 = ap_shr_i16(v2, (v5) & 7);
    ;
  }
  for (int i49 = 0; i49 < nlim; i49++) {
    v3 = ap_vsub_vu8(v2, v3);
    v5 = ap_dot_vu32(v2, v0);
    v2 = ap_addi_i64(v2, 65535);
    v2 = ap_addi_u8(v1, 65535);
    v4 = ap_slice(v2, 42, 24);
    v5 = ap_ld_i16((char *)G + ((v1 & 15) * 8 + 2));
    ;
  }
  v5 = ap_sub_u64(v4, v1);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5;
  OUT[6] = q0[0] ^ q1[1]; OUT[7] = q2[0] ^ (q3[1] >> 3); return 0; }
