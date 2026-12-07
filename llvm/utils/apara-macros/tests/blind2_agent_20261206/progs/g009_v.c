#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[28]; int nloop = 3, nlim = 2;
static volatile const long long INIT[40] = {(long long)0xad38835eddd6ff55ULL,(long long)0x76b6745180b65386ULL,-218,(long long)0x9ddcc6f8efb6fbfeULL,88,(long long)0x73b7a490f23b2cc4ULL,132,(long long)0xd243a163cee5e2cULL,(long long)0xdf2965b3819ad93bULL,-236,92,-196,-91,131,-27,106,(long long)0xb0ecf26cf3c17e5ULL,(long long)0x1597ac1e2eb17c8ULL,-244,203,(long long)0x6cbaccf13c9a8df5ULL,-186,-297,(long long)0x329a86139425b3e2ULL,-93,(long long)0x15607df9e4794195ULL,(long long)0x4789365eaeb999bULL,(long long)0x7f2a75ec92aeb20cULL,(long long)0x6b8c290d32bba064ULL,(long long)0xa382fe103131b13dULL,293,(long long)0x9be01b4ff0913158ULL,-258,(long long)0xaee7d5168e187590ULL,-148,289,-176,112,-58,(long long)0xb0410008141df31ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_xnor_u64(v0, v2);
  v3 = ap_nand_i32(v3, v1);
  v1 = ap_xor_i4(v3, v0);
  v2 = ap_nand_i64(v2, v0);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v3 = ap_xnor_i4(v0, v3);
  v0 = ap_xor_i32(v0, v3);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  q2[0] = v21; v9 = ap_xor_i64(q1[1], v0);
  for (int i1 = 0; i1 < nlim; i1++) {
    { long long ix = 0; v1 = ap_xor_i64(v1, ap_ldpi_u16((char *)G, &ix, 2)); v14 = ap_add_i64(v6, ix); }
    if ((v9 & 1) != 1) { v4 = ap_add_i64(v15, v17); } else { v8 = ap_xor_i64(v4, v2); }
    v9 = (ap_word)((unsigned long long)(v22) * (unsigned long long)(v3) + 1ULL);
    ;
  }
  v5 = ap_cmov_le_u8(v21, v22, v8);
  ap_st_u64((char *)G + ((v11 & 3) * 8 + 0), v8);
  v7 = ap_sub_i16(v0, v6);
  v15 = ap_vreduce_add_vu16(v18);
  v18 = ap_dot_acc_vi4(v13, v17, v9);
  v18 = ap_dot_acc_vi8(v17, v9, v2);
  v3 = ap_vcast_vi8_from_vu8(v22);
  v0 = ap_add_u64(v11, v7);
  v19 = ap_addi_u64(v15, 5);
  for (int i13 = 0; i13 < nloop; i13++) {
    v18 = ap_nor_u8(v2, v2);
    v2 = ap_mul_i8(v0, v11);
    v22 = ap_slice(v2, 60, 1);
    v14 = ap_shr_i4(v14, (v18) & 7);
    v4 = ap_nor_u16(v3, v11);
    v14 = v4 ^ ap_set(3, 28987);
    ;
  }
  for (int i19 = 0; i19 < 1; i19++) {
    v14 = ap_vadd_vu32(v20, v16);
    v0 = ap_sub_i32(v8, v16);
  }
  for (int i21 = 0; i21 < 3; i21++) {
    q3[0] = v8; v15 = ap_xor_i64(q2[0], v20);
    v9 = ap_or_i16(v1, v5);
  }
  v0 = ap_ld_be64((char *)G + (((v3 & 7) * 8) + 0));
  for (int i24 = 0; i24 < nloop; i24++) {
    v11 = ap_cmov_le_u16(v12, v13, v6);
    v14 = ap_or_u16(v19, v18);
    v1 = ap_vreduce_max_vu16(v10);
    v0 = ap_xor_u32(v6, v6);
    v4 = ap_vcast_vu32_from_vi32(v20);
    ;
  }
  q3[0] = v22; v17 = ap_xor_i64(q2[0], v0);
  v10 = ap_vmul_rep_vi16(v16, v16);
  if (v22 > -1) {
    v10 = ap_and_i4(v1, v2);
    v16 = ap_mul_i8(v12, v20);
    v11 = ap_ld_u32((char *)G + ((v16 & 15) * 8 + 0));
  } else {
    ap_st_u128((char *)G + (v6 & 3) * 16, q2);
    v18 = ap_ld_be32((char *)G + (((v19 & 7) * 8) + 0));
  }
  v9 = ap_mul_i4(v21, v0);
  v2 = ap_dot_acc_vu16(v8, v9, v4);
  v23 = ap_vreduce_max_vi32(v21);
  v11 = ap_cmov_lt_u32(v0, v18, v5);
  q0[1] = v4; v10 = ap_xor_i64(q1[0], v13);
  v17 = ap_nor_i4(v1, v22);
  v14 = ap_vadd_rep_vi32(v13, v20);
  v18 = ap_sub_i16(v2, v11);
  v16 = ap_addi_u16(v5, 305419896);
  q2 = ap_ld_u128((char *)G + (v21 & 3) * 16);
  v0 = ap_nor_i64(v1, v22);
  v10 = ap_cmov_ne_i32(v9, v22, v4);
  v7 = ap_vadd_rep_vi8(v14, v14);
  v18 = ap_mul_i16(v22, v6);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
