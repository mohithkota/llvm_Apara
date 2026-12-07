#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[34]; int nloop = 34, nlim = 2;
static const long long INIT[46] = {-187,(long long)0x2b8d4e5905d2da96ULL,(long long)0x742da98d4ac41c24ULL,104,(long long)0x8d9099454ac994bdULL,(long long)0xc081cb56977483cfULL,75,(long long)0x4540bfb930fe0b88ULL,(long long)0xa96ea2ed89d799b2ULL,(long long)0xa3c46920eee48cc7ULL,205,(long long)0xf265cb28050e9e21ULL,(long long)0x417f3e002d50bd26ULL,172,(long long)0xa3511de62e7c5d4fULL,(long long)0x90cd1f8af9f6ee2eULL,-18,127,-6,-134,(long long)0xf9fa6d3df5fa077fULL,(long long)0x305621f74c488134ULL,(long long)0xeeba9d079b84dcaULL,(long long)0x6c4cddda78dc0e7dULL,89,(long long)0x18e6b239ec6b2eb3ULL,(long long)0x3a11b8a1e23e9622ULL,(long long)0x1a3d7c3953d6924aULL,(long long)0x37c66a9bc7601da3ULL,(long long)0x357335de7343b15bULL,(long long)0x35149f915241f9deULL,-54,(long long)0xa2be9b634be99ca5ULL,(long long)0xd5234f0426dce4b8ULL,(long long)0x9fc1e53402ba9eb5ULL,-14,-257,(long long)0x8d219271c6d141cbULL,(long long)0xb3cab7589049c5aULL,(long long)0x68f7996386ca47e2ULL,(long long)0xc8aa9e84fea31ec4ULL,-178,300,(long long)0x4144f7d0a42ed9b3ULL,(long long)0x865f18b1c59a239dULL,(long long)0xc7dbc43080859938ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_xnor_u32(v0, v2);
  v1 = ap_and_u64(v2, v0);
  v3 = ap_or_i4(v0, v3);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v25 = ap_vreduce_min_vi16(v12);
  v3 = ap_ld_be32((char *)G + (((v19 & 7) * 8) + 0));
  for (int i2 = 0; i2 < 8; i2++) {
    v8 = (ap_word)((unsigned long long)(v7) * (unsigned long long)(v1) + 128ULL);
    v17 = ap_pack_64_32(v21, v2);
    v25 = ap_xnor_u4(v8, v6);
    v18 = (ap_word)((unsigned long long)(v1) * (unsigned long long)(v24) + 100ULL);
    v6 = ap_shl_i4(v13, (v0) & 7);
    v20 = ap_vadd_rep_vu32(v15, v26);
    v4 = ap_and_u4(v7, v17);
    v17 = ap_vreduce_max_vi16(v12);
    v0 = ap_cmov_lt_u16(v16, v18, v9);
    ;
  }
  for (int i11 = 0; i11 < 8; i11++) {
    v22 = ap_addi_u8(v18, -305419896);
    v22 = ap_pack_64_32(v28, v28);
    v20 = ap_xor_u16(v27, v16);
    v9 = ap_add_u32(v21, v8);
    ap_st_u128((char *)G + (v22 & 3) * 16, q1);
    v7 = h0(v20, v10);
  }
  v25 = ap_vmul_rep_vu32(v20, v2);
  for (int i18 = 0; i18 < 33; i18++) {
    v9 = ap_ld_be64((char *)G + (((v13 & 7) * 8) + 0));
    v3 = ap_nor_u8(v27, v6);
    v19 = ap_vadd_rep_vi16(v13, v1);
    v7 = ap_cmov_le_i16(v28, v15, v21);
    v4 = ap_slice(v20, 40, 7);
    v12 = ap_add_i64(v28, v10);
    v13 = ap_vmul_vi8(v1, v22);
    v29 = ap_vreduce_min_vu32(v13);
    v29 = ap_addi_u32(v17, 5);
    ap_st_i8((char *)G + ((v20 & 3) * 8 + 7), v15);
    ;
  }
  v13 = ap_and_i64(v6, v6);
  for (int i29 = 0; i29 < nlim; i29++) {
    v4 = ap_ld_u8((char *)G + ((v23 & 3) * 8 + 0));
    v16 = ap_div_u32(v0, ((v21) & 7) | 1);
    v2 = (ap_word)((unsigned long long)(v2) * (unsigned long long)(v1) + 127ULL);
    v6 = ap_cmov_le_i8(v2, v22, v11);
    v21 = v18 ^ ap_set(3, 58164);
    v4 = ap_xnor_u32(v21, v12);
    v1 = ap_ld_u64((char *)G + ((v21 & 15) * 8 + 0));
  }
  ap_st_u64((char *)G + ((v4 & 3) * 8 + 0), v0);
  ap_st_u32((char *)G + ((v7 & 15) * 8 + 4), v5);
  v1 = ap_cmov_lt_i64(v27, v22, v11);
  v2 = ap_vcast_vu32_from_vi32(v13);
  v25 = ap_slice(v20, 1, 1);
  for (int i41 = 0; i41 < nlim; i41++) {
    q1[0] = v0; v21 = ap_xor_i64(q3[0], v10);
    v28 = ap_vcast_vu32_from_vi32(v28);
    v1 = ap_cmov_eq_i4(v26, v5, v11);
    v10 = ap_addi_u32(v12, -32768);
  }
  for (int i45 = 0; i45 < nloop; i45++) {
    v21 = ap_ld_be64((char *)G + (((v8 & 7) * 8) + 0));
    v10 = ap_shl_u8(v21, (v15) & 7);
    q3[0] = v24; v3 = ap_xor_i64(q1[0], v14);
    v18 = ap_vreduce_add_vu4(v5);
    v11 = ap_ld_u64((char *)G + ((v15 & 3) * 8 + 0));
    v11 = ap_cmov_ne_u32(v17, v24, v10);
    ap_st_i8((char *)G + ((v1 & 7) * 8 + 0), v1);
    v11 = ap_dot_acc_vu4(v23, v1, v24);
    ap_st_i64((char *)G + ((v0 & 7) * 8 + 0), v4);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
