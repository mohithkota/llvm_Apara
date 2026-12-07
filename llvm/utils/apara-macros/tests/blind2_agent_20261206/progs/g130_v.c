#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[34]; int nloop = 26, nlim = 28;
static volatile const long long INIT[46] = {-278,(long long)0x56a0f53794c68137ULL,(long long)0xa886a72056f367cdULL,-192,(long long)0xa742a22af370e247ULL,67,(long long)0xf4c63dae07119a90ULL,-151,(long long)0x7fd23cbbd068beb8ULL,48,(long long)0xfac8aa286014b54aULL,-218,260,236,(long long)0x222bc598d8252f26ULL,-168,4,(long long)0xd7ee65f827a78775ULL,(long long)0xcfea98411619202aULL,(long long)0x481c04191a7d4609ULL,(long long)0xdff6ddd3e3c619f0ULL,(long long)0x5d8b98271468a12dULL,235,-142,(long long)0x6f3381f441a40e97ULL,(long long)0x672b41b0ec265e7eULL,(long long)0xfc9af8236fe82d98ULL,(long long)0xc5d20b7da1980662ULL,-78,(long long)0x579effb080aaa495ULL,160,-65,-153,9,(long long)0x8073ea5b5ab5b3dfULL,(long long)0x9ea453f6fd38c005ULL,(long long)0x76c5b44e7a443200ULL,(long long)0xaab842559534dbbeULL,(long long)0xd0fb864e6260eabULL,(long long)0x2ad47d704752daabULL,(long long)0x2de568afe5b64c17ULL,(long long)0x22a3bcc365bb5222ULL,63,-137,-229,(long long)0xf7ea5e642b8ca65cULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_or_i64(v2, v1);
  v3 = ap_and_u8(v2, v3);
  v0 = ap_xor_i64(v1, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  for (int i0 = 0; i0 < nlim; i0++) {
    ap_st_u32((char *)G + ((v25 & 7) * 8 + 0), v6);
    v25 = ap_and_u16(v11, v19);
    v28 = ap_ld_i64((char *)G + ((v19 & 15) * 8 + 0));
    v15 = ap_add_i32(v7, v24);
    v8 = ap_div_i64(v4, ((v19) & 7) | 1);
    v26 = ap_vreduce_min_vu4(v14);
    v10 = ap_vreduce_min_vi16(v0);
    v29 = ap_mul_u4(v15, v11);
    ;
  }
  v5 = ap_add_i16(v2, v23);
  v9 = ap_and_i8(v28, v16);
  for (int i10 = 0; i10 < nlim; i10++) {
    v27 = ap_div_u16(v17, ((v14) & 7) | 1);
    v21 = ap_div_u32(v19, ((v15) & 7) | 1);
    v12 = ap_dot_acc_vu16(v10, v1, v7);
    v2 = ap_shl_u16(v17, (v4) & 7);
  }
  v3 = ap_and_i64(v15, v6);
  for (int i15 = 0; i15 < nloop; i15++) {
    v3 = ap_cmov_le_u4(v15, v17, v6);
    v15 = ap_div_u16(v3, ((v14) & 7) | 1);
    v15 = ap_slice(v13, 3, 0);
    v1 = ap_shr_u32(v11, (v19) & 7);
    { ap_u256 w = ap_ld_u256((char *)G + (v28 & 1) * 32); w[3] = v0; ap_st_u256((char *)G + (v17 & 1) * 32, w); v5 = ap_pack_64_16(w); }
    ap_st_i32((char *)G + ((v22 & 7) * 8 + 4), v3);
  }
  v27 = (ap_word)((unsigned long long)(v18) * (unsigned long long)(v6) + 5ULL);
  for (int i22 = 0; i22 < nloop; i22++) {
    v15 = ap_cmov_lt_i4(v20, v4, v5);
    v28 = ap_nor_u32(v17, v13);
    v5 = ap_dot_vu4(v11, v9);
    v4 = ap_div_i32(v26, ((v14) & 7) | 1);
    v21 = ap_shr_u32(v27, (v7) & 7);
    v17 = ap_vreduce_mul_vi32(v21);
    v4 = ap_and_i8(v25, v27);
    v0 = ap_ld_u32((char *)G + ((v18 & 15) * 8 + 4));
    v18 = ap_nand_i16(v17, v5);
    v7 = ap_abs_vu4(v0);
  }
  v29 = ap_nand_u4(v26, v17);
  ap_st_i16((char *)G + ((v8 & 15) * 8 + 4), v9);
  for (int i34 = 0; i34 < nloop; i34++) {
    v17 = ap_abs_vu4(v22);
    v26 = ap_mul_u32(v19, v17);
    v28 = ap_vsub_vu8(v19, v10);
    q1[0] = v28; v20 = ap_xor_i64(q0[1], v21);
    v23 = ap_xor_i4(v4, v12);
    v14 = ap_shr_u16(v21, (v27) & 7);
    ap_st_u32((char *)G + ((v24 & 15) * 8 + 0), v2);
    ;
  }
  { long long ix = 126; for (int j = 0; j < 9; j++) { v27 = ap_xor_i64(v5, ap_ldpi_i16((char *)G, &ix, -3)); v23 = ap_xor_i64(v26, j); } }
  { long long ix = 127; for (int j = 0; j < 28; j++) { v6 = ap_sub_i64(v25, ap_ldpi_i8((char *)G, &ix, -3)); v22 = ap_add_i32(v24, j); } }
  v9 = ap_slice(v6, 30, 5);
  { long long ix = 0; for (int j = 0; j < 10; j++) { v6 = ap_xor_i64(v11, ap_ldpi_i8((char *)G, &ix, 1)); v28 = ap_xor_i64(v11, j); } }
  for (int i45 = 0; i45 < nloop; i45++) {
    ap_st_i8((char *)G + ((v21 & 3) * 8 + 1), v17);
    v23 = (ap_word)((unsigned long long)(v16) * (unsigned long long)(v28) + 1ULL);
    v4 = ap_vsub_vu32(v0, v4);
    v27 = ap_vreduce_min_vi16(v0);
    v26 = ap_vadd_rep_vu8(v23, v15);
    v26 = ap_add_i64(v26, v14);
    v8 = v20 ^ ap_set(6, 847);
    v1 = ap_or_i16(v11, v5);
    ;
  }
  for (int i53 = 0; i53 < 8; i53++) {
    v8 = ap_slice(v17, 43, 20);
    v22 = (ap_word)((unsigned long long)(v24) * (unsigned long long)(v9) + 305419896ULL);
    v22 = ap_nand_i64(v1, v25);
    v19 = ap_ld_i64((char *)G + ((v28 & 7) * 8 + 0));
    q0[0] = v8; v4 = ap_xor_i64(q2[0], v15);
    v13 = ap_shl_u16(v29, (v4) & 7);
    v23 = ap_shl_i64(v9, (v8) & 7);
    v13 = ap_cmov_lt_i64(v29, v9, v20);
    v26 = ap_xnor_u4(v21, v5);
    v1 = ap_abs_vu4(v16);
    ;
  }
  { long long ix = 126; for (int j = 0; j < 16; j++) { v22 = ap_add_i64(v19, ap_ldpi_u16((char *)G, &ix, -3)); v9 = ap_add_i32(v0, j); } }
  v22 = ap_sub_i4(v28, v3);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
