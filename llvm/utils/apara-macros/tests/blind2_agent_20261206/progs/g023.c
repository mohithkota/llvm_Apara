#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[20]; int nloop = 1, nlim = 4;
static const long long INIT[32] = {(long long)0x87b3d90e611244c0ULL,(long long)0x3126b9c3b9d8249eULL,(long long)0x389605fe039a7b88ULL,-275,(long long)0xb5c318e9fb34ccc5ULL,(long long)0x833bfa0305032a7eULL,141,(long long)0x34a3f4510ebbe4d0ULL,77,-79,71,(long long)0x5e620fe9dc3260fdULL,-12,21,(long long)0x795c6ad3d0745cc1ULL,(long long)0x973232687bab67bcULL,-133,(long long)0x8899230b2db4cb47ULL,(long long)0x85232575d0dd15d6ULL,(long long)0x151364291d42d810ULL,(long long)0x91691c4d09f78636ULL,(long long)0x47d4270192a474bbULL,38,(long long)0x49da1bd7e66e9991ULL,(long long)0xc70fa585e50086cdULL,(long long)0x4227b76e37e23242ULL,(long long)0xc8a7b6009ea187d7ULL,(long long)0xd41cdb62cb8a6e0eULL,(long long)0x8ba483745408fc8dULL,(long long)0x97bae876becce65aULL,(long long)0x2ad18910620e900cULL,(long long)0xe50c2a608a5c0beULL};
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v7 = ap_and_i4(v1, v14);
  v6 = ap_shr_u16(v1, (v2) & 7);
  v6 = ap_dot_acc_vu32(v2, v3, v5);
  v13 = ap_dot_vi32(v5, v0);
  v13 = ap_shr_i16(v2, (v7) & 7);
  v1 = ap_vsub_rep_vi32(v9, v3);
  for (int i6 = 0; i6 < nlim; i6++) {
    v7 = ap_vcast_vu16_from_vi16(v5);
    q0[1] = v3; v7 = ap_xor_i64(q3[1], v8);
    v4 = ap_nor_i4(v12, v6);
    v13 = ap_ld_i8((char *)G + ((v14 & 15) * 8 + 0));
    q3[1] = v15; v5 = ap_xor_i64(q2[1], v2);
    v15 = ap_addi_i4(v12, 305419896);
    ;
  }
  v13 = ap_vmul_vu32(v11, v9);
  q1 = ap_ld_u128((char *)G + (v12 & 3) * 16);
  for (int i14 = 0; i14 < nlim; i14++) {
    ap_st_u8((char *)G + ((v2 & 7) * 8 + 3), v8);
    { long long ix = 96; v3 = ap_xor_i64(v14, ap_ldpi_i16((char *)G, &ix, -2)); v3 = ap_add_i64(v8, ix); }
    v1 = ap_cmov_eq_u16(v8, v3, v7);
    v15 = (ap_word)((unsigned long long)(v1) * (unsigned long long)(v13) + 305419896ULL);
    v4 = ap_and_u4(v2, v5);
    v11 = ap_vcast_vu16_from_vi16(v9);
  }
  v5 = ap_pack_64_32(v1, v3);
  v4 = ap_add_i16(v9, v15);
  v1 = ap_div_i4(v3, ((v10) & 7) | 1);
  for (int i23 = 0; i23 < nloop; i23++) {
    ap_st_i64((char *)G + ((v13 & 7) * 8 + 0), v13);
    v7 = v9 ^ ap_set(7, 16933);
    v15 = ap_shr_i4(v12, (v11) & 7);
  }
  v13 = ap_dot_vi32(v1, v1);
  v13 = ap_vsub_rep_vi16(v11, v7);
  v5 = ap_or_u16(v12, v11);
  { ap_u256 w = ap_ld_u256((char *)G + (v13 & 1) * 32); w[1] = v14; ap_st_u256((char *)G + (v6 & 1) * 32, w); v13 = ap_pack_64_16(w); }
  v8 = ap_abs_vi4(v1);
  v8 = ap_vmul_rep_vi32(v5, v4);
  v3 = ap_xnor_u16(v2, v13);
  v0 = ap_or_i8(v6, v6);
  if ((v9 & 7) != 1) { v15 = ap_add_i64(v9, v10); } else { v0 = ap_xor_i64(v7, v4); }
  for (int i35 = 0; i35 < 2; i35++) {
    v9 = ap_pack_64_32(v8, v3);
    q0[0] = v1; v15 = ap_xor_i64(q0[1], v8);
  }
  v2 = ap_slice(v4, 0, 0);
  v8 = ap_add_i16(v0, v12);
  v0 = ap_cmov_eq_u8(v4, v4, v0);
  v13 = ap_cmov_le_u32(v0, v15, v2);
  v1 = ap_div_u64(v5, ((v6) & 7) | 1);
  v3 = ap_ld_i16((char *)G + ((v5 & 3) * 8 + 0));
  v5 = ap_vsub_vu16(v6, v2);
  v13 = ap_cmov_eq_i16(v11, v2, v6);
  v7 = ap_vadd_vi32(v4, v11);
  v7 = ap_vsub_vi16(v10, v1);
  { ap_u256 w = ap_ld_u256((char *)G + (v3 & 1) * 32); w[1] = v4; ap_st_u256((char *)G + (v2 & 1) * 32, w); v11 = ap_pack_64_16(w); }
  v14 = (ap_word)((unsigned long long)(v1) * (unsigned long long)(v5) + 100ULL);
  v2 = ap_xor_i64(v13, v15);
  v12 = ap_xnor_u8(v0, v5);
  v1 = ap_slice(v10, 8, 0);
  v4 = ap_xor_u8(v13, v9);
  v12 = ap_div_u32(v5, ((v8) & 7) | 1);
  v10 = ap_shl_i4(v9, (v2) & 7);
  v2 = ap_abs_vi4(v8);
  v13 = ap_and_u4(v7, v2);
  v6 = ap_dot_vu4(v6, v5);
  { long long ix = 96; v13 = ap_xor_i64(v10, ap_ldpi_i16((char *)G, &ix, -1)); v11 = ap_add_i64(v7, ix); }
  v2 = ap_ld_i8((char *)G + ((v10 & 15) * 8 + 1));
  for (int i60 = 0; i60 < nloop; i60++) {
    ap_st_u8((char *)G + ((v4 & 7) * 8 + 2), v3);
    v11 = ap_ld_be64((char *)G + (((v9 & 7) * 8) + 0));
  }
  v9 = ap_abs_vi32(v1);
  if ((v1 & 15) != 0) { v4 = ap_add_i64(v15, v0); } else { v11 = ap_xor_i64(v14, v7); }
  v8 = ap_and_i4(v6, v3);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15;
  OUT[16] = q0[0] ^ q1[1]; OUT[17] = q2[0] ^ (q3[1] >> 3); return 0; }
