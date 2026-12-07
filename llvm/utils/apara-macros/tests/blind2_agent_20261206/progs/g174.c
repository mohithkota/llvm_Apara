#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[10]; int nloop = 10, nlim = 31;
static const long long INIT[22] = {(long long)0xdc44ee4f39a96b06ULL,(long long)0xbe850ed2e5620009ULL,(long long)0xfdbdcfdca7be8625ULL,(long long)0x16c3e050915d9a97ULL,37,(long long)0x537d73fbb292103aULL,-284,(long long)0x1dc43352c8cb4e60ULL,-237,(long long)0x448bafa97f9e648cULL,(long long)0xad18b5a45fb84dd7ULL,(long long)0x9fbd775755677199ULL,-263,(long long)0x2cd65ca7adc04f7bULL,(long long)0x2e3973d7c577db67ULL,(long long)0x9837c955c2269e1ULL,-82,(long long)0xbf37bb268e3e0fbULL,-58,(long long)0xc47be21e80d99413ULL,(long long)0xac790302e1fb34d5ULL,-157};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_xnor_u64(v3, v1);
  v0 = ap_mul_i8(v2, v2);
  v0 = ap_mul_u8(v0, v3);
  v2 = ap_and_i32(v3, v2);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v0 = ap_dot_acc_vi4(v1, v0, v2);
  v5 = ap_cmov_ge_i4(v1, v3, v1);
  v0 = ap_vsub_vu8(v3, v4);
  for (int i3 = 0; i3 < nloop; i3++) {
    v5 = ap_vmul_vi32(v3, v3);
    v0 = ap_mul_i8(v0, v0);
    v5 = ap_sub_i64(v1, v1);
    q1 = ap_ld_u128((char *)G + (v1 & 3) * 16);
    v2 = ap_shr_i4(v0, (v0) & 7);
    v2 = ap_nand_u4(v2, v3);
    v3 = ap_vreduce_max_vu8(v1);
    v2 = ap_slice(v0, 32, 3);
    v0 = (ap_word)((unsigned long long)(v5) * (unsigned long long)(v1) + 32768ULL);
    v3 = ap_pack_64_32(v5, v5);
  }
  for (int i13 = 0; i13 < 16; i13++) {
    v2 = ap_cmov_lt_i8(v2, v0, v1);
    v2 = ap_addi_u8(v0, -305419896);
    ap_st_u16((char *)G + ((v1 & 7) * 8 + 2), v2);
    q0 = ap_ld_u128((char *)G + (v1 & 3) * 16);
    v0 = ap_cmov_eq_i64(v1, v1, v4);
    v3 = ap_slice(v1, 48, 48);
    ;
  }
  v0 = ap_vreduce_min_vi16(v0);
  v5 = ap_cmov_eq_u32(v2, v1, v1);
  v5 = ap_addi_u16(v5, 1);
  v1 = ap_div_i4(v5, ((v3) & 7) | 1);
  for (int i23 = 0; i23 < 12; i23++) {
    v1 = ap_or_i64(v0, v4);
    v4 = ap_and_u16(v0, v1);
    v0 = ap_shl_i32(v3, (v1) & 7);
    v3 = ap_dot_acc_vu16(v0, v1, v1);
    ap_st_i32((char *)G + ((v5 & 3) * 8 + 4), v5);
    v4 = ap_vreduce_add_vu16(v3);
    v5 = ap_ld_i32((char *)G + ((v1 & 7) * 8 + 0));
    v0 = ap_nand_u32(v4, v4);
    v0 = ap_shr_u8(v0, (v3) & 7);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5;
  OUT[6] = q0[0] ^ q1[1]; OUT[7] = q2[0] ^ (q3[1] >> 3); return 0; }
