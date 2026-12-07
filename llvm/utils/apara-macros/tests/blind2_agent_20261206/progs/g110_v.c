#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[28]; int nloop = 24, nlim = 26;
static volatile const long long INIT[40] = {(long long)0xa3597161460c3c3dULL,(long long)0x8b5896ec1332a650ULL,(long long)0xbed1248c50e8b701ULL,(long long)0x83becab2d0cc063dULL,-146,(long long)0x8755edd5035400c3ULL,-64,(long long)0x5d066c7d5cdb011dULL,(long long)0x68369272fe5976d9ULL,168,(long long)0xfa98816ae72e03b2ULL,-170,(long long)0x78ccfeb369257028ULL,(long long)0x39b3a05273939728ULL,206,(long long)0x2a2b10523fdd40ddULL,(long long)0xd2a5783033dcbce3ULL,-21,-297,(long long)0x240425d1be251287ULL,(long long)0x339fd02266cb0a7cULL,(long long)0x737f4b2881c0f516ULL,(long long)0x83bab1d2ba4bac53ULL,77,(long long)0x6406dfecf14f520cULL,(long long)0x8bb759ddebd2177ULL,(long long)0x14f5698d172f1935ULL,204,(long long)0xf69f4137f28f20ffULL,(long long)0x1c4bfa828a5bd219ULL,(long long)0x218c2d5804860c76ULL,-148,-181,269,1,229,(long long)0x810a47493cae1de9ULL,(long long)0x303947412c9135dULL,(long long)0xb88007c23388d906ULL,(long long)0x5166f6250e705fcdULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_xnor_i8(v0, v2);
  v3 = ap_add_u16(v0, v2);
  v2 = ap_nand_u8(v2, v3);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_xnor_i32(v3, v3);
  v0 = ap_and_u8(v1, v3);
  v1 = ap_add_i16(v1, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v5 = ap_or_i32(v12, v15);
  for (int i1 = 0; i1 < 12; i1++) {
    v5 = ap_add_i8(v2, v4);
    v3 = ap_vadd_vi8(v21, v10);
    v7 = ap_ld_be64((char *)G + (((v16 & 7) * 8) + 0));
    v21 = ap_cmov_ge_i32(v6, v20, v16);
    v17 = ap_pack_64_32(v4, v12);
    q3 = ap_ld_u128((char *)G + (v22 & 3) * 16);
    v18 = ap_ld_i32((char *)G + ((v10 & 3) * 8 + 0));
    ;
  }
  v17 = ap_cmov_ne_i64(v8, v0, v14);
  v10 = ap_dot_acc_vu4(v12, v1, v14);
  v8 = ap_and_u8(v8, v15);
  v10 = ap_vadd_vi8(v12, v4);
  for (int i12 = 0; i12 < nlim; i12++) {
    v5 = ap_add_u64(v23, v18);
    v14 = ap_vcast_vu8_from_vi8(v6);
    v23 = ap_nand_i32(v3, v4);
    v3 = ap_ld_u32((char *)G + ((v14 & 7) * 8 + 4));
    v18 = ap_addi_u16(v18, 128);
    v11 = ap_ld_i16((char *)G + ((v20 & 3) * 8 + 0));
    v16 = ap_pack_64_32(v1, v1);
    v6 = ap_div_i4(v16, ((v10) & 7) | 1);
    v12 = ap_ld_be32((char *)G + (((v9 & 7) * 8) + 0));
    ;
  }
  v18 = ap_vsub_rep_vu16(v14, v22);
  v22 = ap_addi_u32(v3, 5);
  v1 = ap_nor_u16(v23, v6);
  v14 = ap_add_i32(v1, v4);
  q3[0] = v12; v0 = ap_xor_i64(q3[1], v22);
  for (int i26 = 0; i26 < nloop; i26++) {
    v21 = ap_sub_i8(v15, v4);
    v10 = ap_cmov_eq_i64(v2, v2, v19);
    v0 = ap_vreduce_add_vi4(v14);
    v18 = ap_sub_i32(v0, v19);
    v14 = ap_vadd_vu32(v19, v8);
    v22 = ap_dot_acc_vu8(v10, v4, v15);
    v18 = ap_vsub_rep_vu32(v5, v2);
    v20 = ap_div_i8(v0, ((v23) & 7) | 1);
  }
  v16 = ap_sub_i8(v20, v15);
  v0 = ap_ld_i32((char *)G + ((v7 & 3) * 8 + 0));
  q1 = ap_ld_u128((char *)G + (v5 & 3) * 16);
  v2 = ap_vmul_vi16(v3, v13);
  v8 = ap_addi_i8(v0, 0);
  v20 = ap_vreduce_max_vi8(v1);
  for (int i40 = 0; i40 < nlim; i40++) {
    if ((v15 & 3) != 0) { v15 = ap_add_i64(v7, v7); } else { v23 = ap_xor_i64(v16, v2); }
    v14 = ap_nor_i64(v23, v17);
    v21 = ap_vreduce_min_vi16(v18);
    v2 = ap_vmul_rep_vi16(v15, v17);
    v8 = ap_vsub_vu8(v14, v2);
  }
  v12 = ap_shl_i16(v12, (v7) & 7);
  v19 = ap_and_u32(v17, v7);
  v2 = ap_vmul_vu16(v17, v21);
  ap_st_u32((char *)G + ((v6 & 15) * 8 + 4), v0);
  v22 = ap_sub_i16(v8, v15);
  v22 = ap_shl_u16(v15, (v18) & 7);
  v18 = ap_cmov_ne_i8(v21, v23, v12);
  for (int i52 = 0; i52 < 33; i52++) {
    v15 = ap_vreduce_max_vu4(v15);
    v18 = ap_sub_i8(v22, v22);
    v1 = ap_vmul_vu8(v0, v4);
    v14 = h0(v17, v19);
    q1 = ap_ld_u128((char *)G + (v7 & 3) * 16);
    v4 = ap_dot_acc_vi32(v10, v9, v23);
    v20 = ap_cmov_ge_u32(v4, v1, v20);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
