#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[28]; int nloop = 16, nlim = 14;
static const long long INIT[40] = {(long long)0x1ccba74d6935d5e3ULL,(long long)0xf144d09b9be1528eULL,-91,(long long)0x386cf317d48acda2ULL,-200,221,(long long)0x318b9c480b5c6e11ULL,-126,(long long)0x4427e45a14de9765ULL,281,104,(long long)0x250c1bd594d9bd30ULL,-110,(long long)0x5944b467f636a8d9ULL,(long long)0x72fbf6653c3cecfeULL,(long long)0x3c6306f82d2bb4d4ULL,(long long)0x128c6c4cb005f8c0ULL,-205,(long long)0xd689099468d6a10ULL,273,(long long)0x405c2e86651391f6ULL,(long long)0x60fce4b27fe3a10fULL,(long long)0x342d2e35efe0ec8dULL,-158,(long long)0x2574fc6a91217d04ULL,(long long)0xa371a646a09b20b4ULL,44,149,(long long)0x43a81d54d8473a03ULL,-113,(long long)0x671ae834feefe6cULL,(long long)0x604b9ab50dfa1412ULL,(long long)0x569efe90a3b5f1e1ULL,146,(long long)0xef66d8f1df55e8bfULL,(long long)0x5bab21bf46c27e6cULL,(long long)0x69868df6cca62acbULL,(long long)0x8491cac346fdfcdULL,(long long)0xf36978722446f61cULL,299};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_and_i32(v0, v2);
  v3 = ap_mul_i8(v3, v0);
  v3 = ap_xnor_u32(v2, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v16 = ap_nor_i64(v1, v18);
  if ((v8 & 7) != 0) { v23 = ap_add_i64(v20, v21); } else { v17 = ap_xor_i64(v3, v19); }
  v1 = ap_or_i8(v21, v1);
  v0 = ap_abs_vi4(v1);
  v16 = ap_vadd_vu32(v4, v9);
  for (int i5 = 0; i5 < nloop; i5++) {
    v12 = ap_ld_i32((char *)G + ((v10 & 3) * 8 + 0));
    v15 = ap_add_u16(v9, v0);
    v3 = ap_addi_i64(v22, -305419896);
    v9 = ap_or_i64(v5, v4);
    v2 = ap_or_u64(v2, v18);
    v14 = ap_dot_acc_vi4(v22, v11, v3);
    v3 = ap_vadd_rep_vi8(v1, v15);
    v16 = ap_vsub_vi8(v4, v11);
  }
  { long long ix = 0; for (int j = 0; j < 5; j++) { v1 = ap_add_i64(v10, ap_ldpi_i64((char *)G, &ix, 3)); v7 = ap_add_i32(v20, j); } }
  v17 = ap_cmov_ne_u8(v20, v11, v11);
  for (int i15 = 0; i15 < nlim; i15++) {
    v12 = ap_addi_u16(v21, -1);
    v1 = ap_and_u16(v16, v0);
    v20 = (ap_word)((unsigned long long)(v15) * (unsigned long long)(v23) + 128ULL);
    v2 = ap_slice(v2, 28, 23);
    v3 = ap_ld_be64((char *)G + (((v12 & 7) * 8) + 0));
    v21 = ap_ld_be32(H + ((v5 & 7) * 4));
    ;
  }
  v8 = ap_mul_i16(v11, v21);
  v1 = ap_sub_i64(v15, v19);
  { long long ix = 0; for (int j = 0; j < 13; j++) { v8 = ap_mul_i64(v20, ap_ldpi_i16((char *)G, &ix, 1)); v22 = ap_xor_i64(v14, j); } }
  v19 = ap_nor_i64(v11, v17);
  v10 = ap_shr_i16(v23, (v10) & 7);
  for (int i26 = 0; i26 < nloop; i26++) {
    v13 = ap_cmov_ne_i8(v5, v0, v4);
    v7 = ap_vmul_rep_vu8(v3, v9);
    v23 = ap_nor_u16(v18, v2);
    v5 = ap_nor_i4(v2, v19);
    v8 = ap_dot_acc_vi32(v20, v16, v17);
    v15 = ap_mul_i8(v22, v12);
    v12 = ap_shl_u16(v13, (v22) & 7);
    v11 = ap_shl_u64(v22, (v1) & 7);
  }
  v18 = v4 ^ ap_set(2, 11244);
  v15 = ap_vmul_rep_vi32(v4, v1);
  v4 = ap_nand_u32(v19, v9);
  v23 = ap_vcast_vi8_from_vu8(v22);
  v3 = ap_ld_u16((char *)G + ((v14 & 15) * 8 + 0));
  v9 = ap_vsub_vi16(v22, v20);
  for (int i40 = 0; i40 < 12; i40++) {
    if ((v22 & 1) != 0) { v10 = ap_add_i64(v7, v14); } else { v21 = ap_xor_i64(v22, v14); }
    v6 = ap_shr_u16(v16, (v10) & 7);
    v7 = ap_shl_i4(v8, (v6) & 7);
    v13 = ap_and_u32(v3, v3);
    ;
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
