#include <apara_c.h>
#define N 64
static const unsigned long long TI[16]={0x8b529b4a97b75092ULL,0x5eb561a421636369ULL,0x9a9a80fdea7b5bf5ULL,0xa02f34a6795b929eULL,0x10c67fd994b2b8fdULL,0x35efa259b08923dULL,0xd6645fa9e8a8529fULL,0x42650644781f9c58ULL,0x3bfd1d338d0038ecULL,0xfee2947631162427ULL,0x78633074b7970386ULL,0xd62256758a7d43b5ULL,0x79f248b08cb4a0d7ULL,0xa399f82a65aa9c82ULL,0x268ecc45dc6bf1e1ULL,0xa2863a7f3b5f3d86ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=61;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=0;
    for(int j=0;j<(ntrip < 60 ? ntrip : 60);j++){
      ap_word x=ap_ldpi_u32(A,&ixa,1); ap_word y=ap_ld_i8(B+((j*1)&63));
      s1=ap_vmul_vu16(s1,s1);
      x=ap_vadd_vi16(y,s0);
      s0=ap_vsub_vu16(s0,s1);
      y=ap_addi_u4(s0,37);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 511, ixb = 16; ap_word s0=1,s1=8;
    for(int j=0;j<47;j++){
      ap_word x=ap_ldpi_i8(A,&ixa,-2); ap_word y=ap_ld_u8(B+((j*1)&63));
      s0=ap_vreduce_add_vi8(y);
      s0=ap_vadd_vu8(s1,x);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 511, ixb = 0; ap_word s0=1,s1=9;
    for(int j=0;j<54;j++){
      ap_word x=ap_ldpi_i8(A,&ixa,-1); ap_word y=ap_ld_u8(B+((j*1)&63));
      y=ap_vadd_vi32(s0,s0);
      y=ap_nor_i64(x,x);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 24; ap_word s0=1,s1=6;
    for(int j=0;j<(ntrip < 60 ? ntrip : 60);j++){
      ap_word x=ap_ldpi_i32(A,&ixa,2); ap_word y=ap_ld_i8(B+((j*1)&63));
      if((s1&1)==0) s0=ap_add_i64(s0,x); else s0=ap_xor_i64(s0,x);
      s1=ap_vsub_vu16(y,s0);
      s1=ap_xor_i4(s0,x);
      s0=ap_vsub_vi32(y,x);
      s1=ap_cmov_eq_i4(s0,s0,s1);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[3]=s0; ACC[7]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
