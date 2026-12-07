#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); unsigned char H[64] __attribute__((aligned(8))); long long OUT[28]; int nloop = 39, nlim = 12;
static const long long INIT[40] = {-194,(long long)0x94ee1193d91cea7bULL,204,(long long)0x9cbc860c6bd14c06ULL,(long long)0xa6eabea046d45bbdULL,211,(long long)0x7d22888ef986a3a7ULL,-49,(long long)0x93e2297372e1dc53ULL,(long long)0x8d37cd3f42688feeULL,-134,(long long)0xe5d0a49c756a851aULL,(long long)0x31ea13f68db755aULL,(long long)0x301f947d7bb6fcb5ULL,(long long)0xa60cd01aeb1a77e5ULL,(long long)0xa7696f2748f7fa20ULL,(long long)0x8f10f6a0a13040f8ULL,-13,(long long)0x3a60c22e32927bcaULL,(long long)0x6c08682029fc6bdeULL,(long long)0xd8b3b01508334026ULL,(long long)0xe737488deb294d3fULL,56,-215,(long long)0xe5376f69718833baULL,(long long)0x6e10f22cbfb9f335ULL,-204,(long long)0x90100a5703820dedULL,-96,(long long)0x6b07ce226b6c2800ULL,(long long)0x775392f4e2d2bf64ULL,(long long)0x1831e83f663cde27ULL,(long long)0xed48a0348eb31ca2ULL,(long long)0xb1bc5f42dec03212ULL,52,245,(long long)0x4bf949f7d48e59f8ULL,-184,(long long)0xb4987d82f8b8d8dbULL,(long long)0x1c34eb6c5ad776b8ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v1 = ap_xor_u16(v1, v3);
  v2 = ap_xor_i4(v0, v0);
  v3 = ap_xor_u4(v3, v3);
  v0 = ap_add_u64(v0, v3);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_xor_i16(v2, v2);
  v1 = ap_or_u32(v2, v3);
  v0 = ap_xor_i16(v0, v0);
  v3 = ap_xnor_u32(v1, v0);
  v3 = ap_xor_i32(v2, v3);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i]; for (int i = 0; i < 64; i++) H[i] = (unsigned char)(INIT[i%16] >> (i%7));
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v0 = ap_pack_64_32(v6, v7);
  { long long ix = 126; for (int j = 0; j < 30; j++) { v0 = ap_sub_i64(v15, ap_ldpi_u16((char *)G, &ix, -1)); v18 = ap_xor_i64(v15, j); } }
  v19 = ap_vsub_vu16(v20, v13);
  v20 = ap_vmul_vu8(v0, v12);
  v10 = ap_addi_u4(v20, 0);
  for (int i5 = 0; i5 < 12; i5++) {
    v8 = (ap_word)((unsigned long long)(v11) * (unsigned long long)(v8) + 5ULL);
    v10 = ap_vmul_vu16(v9, v14);
    v12 = (ap_word)((unsigned long long)(v2) * (unsigned long long)(v5) + 32767ULL);
    v17 = ap_addi_i8(v10, 32767);
    v8 = ap_ld_u8((char *)G + ((v14 & 3) * 8 + 0));
    v15 = ap_vreduce_max_vi32(v16);
    v4 = ap_abs_vu32(v22);
    v11 = ap_abs_vu8(v18);
    v18 = ap_ld_be32((char *)G + (((v0 & 7) * 8) + 0));
  }
  for (int i14 = 0; i14 < nlim; i14++) {
    v3 = ap_xnor_i8(v3, v17);
    q3 = ap_ld_u128((char *)G + (v22 & 3) * 16);
    v22 = ap_slice(v14, 30, 4);
    v10 = ap_ld_be32((char *)G + (((v10 & 7) * 8) + 0));
    ap_st_u16((char *)G + ((v4 & 7) * 8 + 2), v22);
    v7 = ap_ld_u64((char *)G + ((v10 & 15) * 8 + 0));
  }
  v19 = ap_nand_i4(v13, v4);
  { long long ix = 120; for (int j = 0; j < 15; j++) { v15 = ap_mul_i64(v8, ap_ldpi_i64((char *)G, &ix, -1)); v13 = ap_add_i32(v13, j); } }
  v6 = ap_sub_u64(v14, v10);
  for (int i23 = 0; i23 < nloop; i23++) {
    v14 = ap_ld_i64((char *)G + ((v4 & 7) * 8 + 0));
    v13 = ap_vadd_rep_vu8(v11, v9);
    v12 = ap_vcast_vi16_from_vu16(v4);
    v18 = ap_add_i4(v17, v15);
    ;
  }
  v7 = ap_slice(v10, 1, 0);
  v15 = ap_xnor_i16(v19, v3);
  ap_st_u128((char *)G + (v3 & 3) * 16, q3);
  q0[0] = v2; v19 = ap_xor_i64(q2[0], v21);
  v9 = ap_slice(v2, 61, 53);
  v3 = ap_and_u64(v15, v3);
  v22 = ap_div_u64(v7, ((v18) & 7) | 1);
  v11 = (ap_word)((unsigned long long)(v10) * (unsigned long long)(v22) + 100ULL);
  ap_st_i32((char *)G + ((v22 & 15) * 8 + 0), v6);
  for (int i36 = 0; i36 < nlim; i36++) {
    v3 = ap_vreduce_add_vu4(v16);
    v7 = ap_vsub_vu8(v7, v7);
    v5 = ap_pack_64_32(v22, v16);
    v10 = ap_cmov_ne_i8(v18, v18, v0);
    ap_st_i8((char *)G + ((v16 & 7) * 8 + 3), v9);
    v7 = ap_shl_i64(v11, (v19) & 7);
    v21 = ap_dot_acc_vi4(v3, v15, v0);
  }
  for (int i43 = 0; i43 < nloop; i43++) {
    v6 = v17 ^ ap_set(2, 64389);
    v2 = (ap_word)((unsigned long long)(v16) * (unsigned long long)(v11) + 127ULL);
    v16 = ap_ld_i32(H + ((v10 & 7) * 4 / 4) * 4);
    v12 = ap_shl_u64(v8, (v0) & 7);
    v22 = (ap_word)((unsigned long long)(v13) * (unsigned long long)(v3) + 100ULL);
    v13 = ap_addi_u64(v7, 65535);
    v22 = ap_addi_u4(v12, 0);
    v9 = ap_vcast_vu8_from_vi8(v22);
    v12 = (ap_word)((unsigned long long)(v2) * (unsigned long long)(v16) + 32767ULL);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
