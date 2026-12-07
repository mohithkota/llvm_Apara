#include <apara_c.h>
#define N 64
static const unsigned long long TI[16]={0x60bb5253e1c26d3ULL,0xffa642399cf342caULL,0x2f2b3f2c72775666ULL,0x1edf1f1eb3b3406cULL,0xa6c38ad2bd55fcadULL,0x587c2e15e0ed9827ULL,0xe3b99c58cae64fa6ULL,0x3b53690a14646e57ULL,0xf5a0d02e44ee9bd7ULL,0x51c7987e0cb69ab7ULL,0x99e47610f9e20aa7ULL,0xee9d4b092ddbd208ULL,0xaf6d39398d4fc201ULL,0xec816103bbae4d5fULL,0xb54705e46e15336bULL,0xc6695ffe232a3daULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=0;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 511, ixb = 0; ap_word s0=1,s1=8;
    for(int j=0;j<17;j++){
      ap_word x=ap_ldpi_u8(A,&ixa,-1); ap_word y=ap_ld_u8(B+((j*1)&63));
      y=ap_cmov_ge_i64(s0,s0,y);
      s0=ap_shl_u8(y,(s0)&7);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=2;
    for(int j=0;j<38;j++){
      ap_word x=ap_ldpi_i8(A,&ixa,2); ap_word y=ap_ld_u32(B+((j*4)&63));
      s0=ap_dot_acc_vu16(s0,s1,x);
      x=ap_vreduce_max_vu8(s1);
      y=ap_xnor_i32(s1,x);
      y=ap_vadd_vi8(x,s1);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
