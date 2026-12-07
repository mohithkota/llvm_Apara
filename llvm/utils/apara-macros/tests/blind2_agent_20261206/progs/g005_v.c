#include <apara_c.h>
long long G[16] __attribute__((aligned(32))); long long OUT[34]; int nloop = 3, nlim = 4;
static volatile const long long INIT[46] = {(long long)0xc6a5387777330bdbULL,-247,-185,(long long)0x3f1f65a8de527100ULL,(long long)0x92edcf451a1afe87ULL,(long long)0x377b9aa2bb2edb20ULL,(long long)0xea959c212e9c82b1ULL,98,(long long)0x126a1e48cc11d357ULL,(long long)0x71e0c07e9e115e4bULL,(long long)0xf8eb18b900745130ULL,-86,-131,-4,(long long)0x8a0a8c9632ea6928ULL,-91,(long long)0xb0cde917f7f35634ULL,(long long)0xe4cc4132f7108e96ULL,(long long)0x5c76f18a0585a01cULL,(long long)0x254cb864ef901b93ULL,(long long)0x4d25deb354f46a69ULL,300,(long long)0xb52a43abad8d194aULL,(long long)0x5af84e6b4f596727ULL,192,-111,(long long)0x2d1634b4b4653252ULL,(long long)0xf06313fff9a01fe8ULL,(long long)0x5b8e8fb2bff29101ULL,-282,(long long)0x5dbe44096b384309ULL,(long long)0x252f615d75b1e24ULL,(long long)0x2e50bd4eb52fa53cULL,-99,(long long)0xedfde4163eff8b3fULL,173,(long long)0xe488b6c85ad3ba32ULL,(long long)0x767d5274c68deb5dULL,(long long)0xc7eec61bbf9703c0ULL,2,(long long)0xfa749692f21ff5ebULL,(long long)0x834c1b69573ac59aULL,-149,(long long)0xb3de08f9ec983704ULL,(long long)0xaf9b74f84ffcbf42ULL,(long long)0xcc7c6d812d6f2efcULL};
__attribute__((noinline)) ap_word h0(ap_word v0, ap_word v1) { ap_word v2=v0, v3=v1;
  v0 = ap_mul_i64(v3, v1);
  v2 = ap_xnor_u8(v0, v1);
  return ap_add_i64(v2, v3); }
int main(void) {
  for (int i = 0; i < 16; i++) G[i] = INIT[i];
  ap_word v0 = INIT[0], v1 = INIT[1], v2 = INIT[2], v3 = INIT[3], v4 = INIT[4], v5 = INIT[5], v6 = INIT[6], v7 = INIT[7], v8 = INIT[8], v9 = INIT[9], v10 = INIT[10], v11 = INIT[11], v12 = INIT[12], v13 = INIT[13], v14 = INIT[14], v15 = INIT[15], v16 = INIT[16], v17 = INIT[17], v18 = INIT[18], v19 = INIT[19], v20 = INIT[20], v21 = INIT[21], v22 = INIT[22], v23 = INIT[23], v24 = INIT[24], v25 = INIT[25], v26 = INIT[26], v27 = INIT[27], v28 = INIT[28], v29 = INIT[29];
  ap_u128 q0 = ap_ld_u128(&G[0]), q1 = ap_ld_u128(&G[2]), q2 = ap_ld_u128(&G[4]), q3 = ap_ld_u128(&G[14]);
  v10 = ap_add_u16(v26, v6);
  v20 = ap_vcast_vu8_from_vi8(v28);
  v4 = ap_nor_u4(v1, v27);
  v14 = ap_mul_u32(v15, v22);
  v4 = ap_abs_vu4(v3);
  { long long ix = 112; v27 = ap_xor_i64(v10, ap_ldpi_i16((char *)G, &ix, -3)); v5 = ap_add_i64(v2, ix); }
  v25 = ap_dot_vu8(v24, v11);
  v24 = v9 ^ ap_set(5, 36811);
  v10 = ap_addi_i64(v20, -1);
  v10 = ap_xnor_i64(v21, v8);
  v23 = ap_ld_u16((char *)G + ((v8 & 15) * 8 + 4));
  v14 = ap_vmul_rep_vi16(v11, v10);
  v11 = ap_dot_vi16(v29, v27);
  v23 = ap_pack_64_32(v21, v23);
  v29 = ap_cmov_ne_u32(v13, v9, v19);
  ap_st_u8((char *)G + ((v23 & 3) * 8 + 3), v5);
  v24 = ap_slice(v21, 23, 7);
  v7 = ap_vcast_vu16_from_vi16(v5);
  for (int i18 = 0; i18 < nloop; i18++) {
    { ap_u256 w = ap_ld_u256((char *)G + (v15 & 1) * 32); w[1] = v17; ap_st_u256((char *)G + (v1 & 1) * 32, w); v13 = ap_pack_64_16(w); }
    v7 = ap_vreduce_add_vu16(v22);
    v0 = ap_ld_be64((char *)G + (((v12 & 7) * 8) + 0));
    q3[0] = v22; v26 = ap_xor_i64(q2[0], v17);
  }
  if (v17 == 4) {
    q1[1] = v13; v26 = ap_xor_i64(q2[1], v4);
    v15 = ap_nor_u64(v6, v4);
  } else {
    v3 = ap_add_u8(v10, v18);
    v17 = ap_ld_be32((char *)G + (((v10 & 7) * 8) + 0));
    v13 = ap_slice(v7, 48, 27);
  }
  v29 = ap_abs_vu16(v5);
  v15 = ap_addi_i64(v8, 127);
  for (int i29 = 0; i29 < nlim; i29++) {
    v21 = ap_add_i8(v19, v14);
    v25 = ap_addi_i4(v4, -305419896);
    v17 = ap_vsub_rep_vu8(v8, v7);
    q0 = ap_ld_u128((char *)G + (v7 & 3) * 16);
    ;
  }
  v9 = ap_vcast_vi16_from_vu16(v15);
  v9 = ap_vreduce_add_vi8(v9);
  v0 = ap_shr_u32(v14, (v11) & 7);
  v18 = (ap_word)((unsigned long long)(v4) * (unsigned long long)(v1) + 0ULL);
  v24 = ap_vreduce_max_vi8(v25);
  v15 = ap_cmov_ge_u16(v12, v21, v27);
  ap_st_u64((char *)G + ((v26 & 3) * 8 + 0), v26);
  for (int i40 = 0; i40 < 4; i40++) {
    v9 = ap_slice(v4, 60, 58);
    v10 = ap_xnor_u16(v17, v4);
    v2 = ap_vadd_vu16(v23, v7);
    v25 = ap_addi_i8(v2, -32768);
  }
  v22 = ap_vadd_rep_vi8(v15, v1);
  v9 = ap_sub_i16(v22, v29);
  v25 = ap_mul_u8(v5, v2);
  v23 = ap_sub_u8(v2, v8);
  for (int i48 = 0; i48 < nloop; i48++) {
    ap_st_i32((char *)G + ((v0 & 7) * 8 + 0), v10);
    v15 = ap_pack_64_32(v15, v11);
    q2 = ap_ld_u128((char *)G + (v29 & 3) * 16);
    v18 = ap_or_i16(v20, v21);
    v17 = ap_dot_vi32(v7, v8);
  }
  v25 = h0(v27, v11);
  OUT[0] = v0; OUT[1] = v1; OUT[2] = v2; OUT[3] = v3; OUT[4] = v4; OUT[5] = v5; OUT[6] = v6; OUT[7] = v7; OUT[8] = v8; OUT[9] = v9; OUT[10] = v10; OUT[11] = v11; OUT[12] = v12; OUT[13] = v13; OUT[14] = v14; OUT[15] = v15; OUT[16] = v16; OUT[17] = v17; OUT[18] = v18; OUT[19] = v19; OUT[20] = v20; OUT[21] = v21; OUT[22] = v22; OUT[23] = v23; OUT[24] = v24; OUT[25] = v25; OUT[26] = v26; OUT[27] = v27; OUT[28] = v28; OUT[29] = v29;
  OUT[30] = q0[0] ^ q1[1]; OUT[31] = q2[0] ^ (q3[1] >> 3); return 0; }
