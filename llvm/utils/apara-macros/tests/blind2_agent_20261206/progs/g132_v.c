#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[28]; int nloop = 35, nlim = 3;
static volatile const long long INIT[40] = {-258,(long long)0xc6ca90c2d93cd59aULL,259,(long long)0x7326ed61faec65a1ULL,(long long)0x73e92494cc90c9f4ULL,(long long)0xf8df906a93a62f2eULL,(long long)0xa9417979b090e5ceULL,209,244,272,91,41,(long long)0x102da288cb86441bULL,(long long)0xd379bb959aae5c36ULL,243,-145,(long long)0x49534c56dff8760dULL,(long long)0x2197b329ca5283ccULL,194,-62,167,(long long)0x96e72db032c2825aULL,-238,53,(long long)0xb66175d614fb7041ULL,(long long)0xb0dcd97f990c8acaULL,(long long)0x791226014583a177ULL,109,-141,-157,-190,(long long)0xc59526443d5eb140ULL,(long long)0xbf56160378b48529ULL,265,(long long)0xd6ba42ef9ca54f02ULL,(long long)0x1edb83d68b709ce3ULL,-280,-73,(long long)0x7d4a85f7e80930abULL,(long long)0x677114eedd95422bULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v15 = v6 ^ ap_set(7, 14737);
  v23 = ap_mul_i64(v23, v7);
  v17 = ap_vcast_vu8_from_vi8(v1);
  { ap_u256 w = ap_ld_u256((char *)G + (v16 & 1) * 32); w[0] = v19; ap_st_u256((char *)G + (v22 & 1) * 32, w); v1 = ap_pack_64_16(w); }
  { long long ix = 124; for (int j = 0; j < 13; j++) { v16 = ap_mul_i64(v6, ap_ldpi_u32((char *)G, &ix, -1)); v21 = ap_xor_i64(v3, j); } }
  for (int i5 = 0; i5 < nlim; i5++) {
    v23 = ap_and_i8(v3, v14);
    v0 = ap_dot_acc_vu4(v2, v14, v21);
    v9 = ap_nor_i64(v3, v22);
    v20 = ap_cmov_ne_i32(v20, v7, v14);
    v16 = ap_ld_be32((char *)G + (((v1 & 7) * 8) + 0));
    ;
  }
  v15 = ap_and_i4(v1, v20);
  v12 = ap_add_u4(v8, v0);
  for (int i12 = 0; i12 < 16; i12++) {
    v4 = ap_xnor_i8(v14, v14);
    v7 = ap_xor_u32(v16, v12);
    v2 = ap_dot_acc_vi4(v8, v19, v11);
    v7 = ap_vreduce_min_vu16(v17);
    v7 = ap_vsub_vi8(v4, v9);
    v9 = ap_ld_i16((char *)G + ((v14 & 7) * 8 + 0));
    if ((v22 & 1) == 0) { v2 = ap_add_i64(v20, v1); } else { v5 = ap_xor_i64(v21, v17); }
    if ((v8 & 7) != 0) { v0 = ap_add_i64(v5, v6); } else { v5 = ap_xor_i64(v22, v12); }
    v15 = ap_vreduce_min_vu8(v12);
  }
  v16 = (ap_word)((unsigned long long)(v1) * (unsigned long long)(v11) + 127ULL);
  v0 = ap_add_u8(v15, v18);
  for (int i23 = 0; i23 < nlim; i23++) {
    v10 = ap_vadd_rep_vu16(v6, v21);
    v21 = ap_ld_i16((char *)G + ((v19 & 7) * 8 + 0));
    v11 = ap_dot_acc_vu8(v15, v10, v18);
    v1 = ap_cmov_gt_u4(v23, v22, v0);
  }
  v7 = ap_pack_64_32(v0, v10);
  v20 = ap_vadd_rep_vu16(v14, v4);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
