#include <apara_c.h>
#define N 100
static const unsigned long long TI[16]={0xb08969eef0d885e3ULL,0xd3437517bf55d42eULL,0x80332fd4e87c07f1ULL,0x9b511c041c6901d1ULL,0x3e4d3f65946c03e0ULL,0x781f94b96e8edb3aULL,0xb853d68343f7525aULL,0xacd7ed49dc43c674ULL,0x702904aa5453a80dULL,0x8da0adf8f94279c4ULL,0x2aa3cb425c7b1a46ULL,0xa61562928dba598bULL,0xc7894a2ac633ae12ULL,0x1fb6b815c820a4b3ULL,0x8bb570c60ab272ebULL,0x7b637245bbc95da6ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=100;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 799, ixb = 0; ap_word s0=1,s1=8;
    for(int j=0;j<27;j++){
      ap_word x=ap_ldpi_i8(A,&ixa,-2); ap_word y=ap_ld_i16(B+((j*2)&63));
      x=ap_vmul_vu32(s1,y);
      x=ap_add_u16(s0,y);
      y=ap_vsub_vu8(s0,x);
      s1=ap_vadd_vu32(x,s0);
      s1=ap_addi_i16(x,47);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=7;
    for(int j=0;j<78;j++){
      ap_word x=ap_ldpi_u16(A,&ixa,2); ap_word y=ap_ld_u16(B+((j*2)&63));
      x=ap_vmul_vu16(s0,x);
      s0=ap_vreduce_min_vi32(s1);
      if((s1&1)==0) x=ap_add_i64(x,s0); else x=ap_xor_i64(x,s0);
      y=ap_addi_u4(x,-47);
      s0=ap_xor_i8(s1,s1);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 16; ap_word s0=1,s1=3;
    for(int j=0;j<26;j++){
      ap_word x=ap_ldpi_u32(A,&ixa,1); ap_word y=ap_ld_u16(B+((j*2)&63));
      if((s0&1)==0) x=ap_add_i64(x,s1); else x=ap_xor_i64(x,s1);
      x=ap_shl_i8(s0,(s1)&7);
      x=ap_and_i4(s0,s0);
      y=ap_dot_acc_vu4(y,s1,y);
      if((s0&1)==0) x=ap_add_i64(x,s1); else x=ap_xor_i64(x,s1);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
