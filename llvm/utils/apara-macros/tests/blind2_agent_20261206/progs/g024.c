#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[28]; int nloop = 2, nlim = 1;
static const long long INIT[40] = {-102,(long long)0x177f53c2ae80b07aULL,-146,-10,-287,(long long)0xb895579cdda3426bULL,-182,(long long)0xf54a07562b2cbd4cULL,(long long)0x71b791cdd860055bULL,211,-213,-40,-139,12,(long long)0x5df38a37a623b918ULL,-266,23,(long long)0x11d1fd36be35f399ULL,(long long)0xaa45fad93ef88840ULL,(long long)0xd1b3d79c272689a5ULL,201,-28,(long long)0xecb61cb7461c7d08ULL,(long long)0x7e92c07c938d017aULL,-154,(long long)0xab9e194232ab412dULL,-166,(long long)0xff53552742666677ULL,(long long)0x8837825539c96231ULL,-214,-33,(long long)0xa610b6be8ac89a22ULL,(long long)0xcb762dbf34e07c13ULL,(long long)0x7808de4e11086159ULL,(long long)0x4022756f53645c31ULL,288,49,-46,-266,(long long)0xb3f743a0736c4c80ULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_nand_u16(v0, v0);
  v1 = ap_nor_u8(v3, v3);
  v2 = ap_or_i64(v2, v2);
  v3 = ap_sub_u64(v0, v2);
  return ap_add_i64(v2, v3); }
__attribute__((noinline)) ap_word h1(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v2 = ap_nor_i64(v2, v3);
  v3 = ap_xor_i4(v3, v0);
  v3 = ap_sub_i16(v1, v1);
  v0 = ap_mul_i16(v0, v0);
  v2 = ap_and_i4(v3, v0);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  if (v5 > -3) {
    v19 = (ap_word)((unsigned long long)(v16) * (unsigned long long)(v15) + 255ULL);
    v21 = ap_vcast_vi16_from_vu16(v20);
    v14 = ap_ld_be64((char *)G + (((v13 & 7) * 8) + 0));
  } else {
    v5 = ap_ld_i32((char *)G + ((v2 & 3) * 8 + 0));
    v7 = ap_xor_i64(v20, v19);
    v23 = ap_sub_i64(v20, v19);
  }
  ap_st_u8((char *)G + ((v14 & 3) * 8 + 3), v6);
  v10 = ap_slice(v14, 60, 37);
  v5 = ap_add_i16(v6, v23);
  v15 = ap_or_i64(v21, v19);
  v8 = ap_addi_u4(v7, 100);
  v20 = ap_dot_vi4(v19, v18);
  v12 = ap_and_u32(v10, v2);
  if (v14 != 0) {
    v5 = ap_vreduce_max_vu16(v16);
    v2 = ap_or_u32(v18, v21);
  } else {
    v22 = h0(v11, v4);
    ap_st_u128((char *)G + (v20 & 3) * 16, q1);
  }
  v8 = ap_cmov_gt_u4(v16, v14, v9);
  v19 = ap_mul_u8(v0, v2);
  v7 = ap_ld_be64((char *)G + (((v15 & 7) * 8) + 0));
  v11 = ap_dot_acc_vi32(v3, v19, v20);
  v7 = ap_shl_u64(v18, (v6) & 7);
  v15 = ap_cmov_lt_i32(v12, v17, v1);
  v23 = ap_vadd_rep_vi16(v21, v23);
  v21 = ap_slice(v4, 0, 0);
  v14 = ap_dot_acc_vi32(v20, v10, v18);
  v1 = ap_nand_u64(v4, v21);
  v20 = ap_slice(v3, 54, 12);
  q2 = ap_ld_u128((char *)G + (v22 & 3) * 16);
  v13 = ap_addi_i64(v4, 255);
  if ((v7 & 1) != 0) { v23 = ap_add_i64(v0, v4); } else { v11 = ap_xor_i64(v23, v18); }
  v20 = ap_add_u4(v5, v13);
  v8 = ap_div_i16(v2, ((v6) & 7) | 1);
  v9 = (ap_word)((unsigned long long)(v4) * (unsigned long long)(v19) + 100ULL);
  ap_st_i64((char *)G + ((v12 & 3) * 8 + 0), v19);
  ap_st_i8((char *)G + ((v3 & 15) * 8 + 4), v13);
  v19 = ap_vreduce_min_vi8(v19);
  v9 = ap_vsub_vi16(v3, v15);
  for (int i38 = 0; i38 < nloop; i38++) {
    if ((v20 & 15) == 1) { v2 = ap_add_i64(v21, v5); } else { v19 = ap_xor_i64(v9, v12); }
    v18 = ap_sub_u64(v8, v3);
    v21 = ap_slice(v20, 41, 16);
    v21 = ap_cmov_lt_u32(v10, v4, v21);
    v7 = h0(v4, v23);
    v12 = ap_addi_u8(v13, -305419896);
  }
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23;
  OUT[24] = q0[0] ^ q1[1]; OUT[25] = q2[0] ^ (q3[1] >> 3); return 0; }
