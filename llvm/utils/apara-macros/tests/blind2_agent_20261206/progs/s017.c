#include <apara_c.h>
#define N 100
static const unsigned long long TI[16]={0x4dad2986ce834960ULL,0x5d998017f5e2fc57ULL,0x2cb85f3f4a24e39aULL,0xb48438b5c41f9dfdULL,0x8a4996efb447c0ceULL,0x473d212ba950666dULL,0xeae0d2c11c339464ULL,0x3fb81d2706e55426ULL,0xd0b0090d62590992ULL,0x6b68b48ebf13c171ULL,0xdc159e6a409c38f2ULL,0xcd68615c80690847ULL,0xa3f96f0e51436d1fULL,0xaf371d87d8a8f065ULL,0xb969ec07f1f83a79ULL,0x2335e9e266cea9faULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=0;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 8; ap_word s0=1,s1=5;
    for(int j=0;j<39;j++){
      ap_word x=ap_ldpi_i32(A,&ixa,1); ap_word y=ap_ld_i64(B+((j*8)&63));
      if((x&1)==0) s1=ap_add_i64(s1,s0); else s1=ap_xor_i64(s1,s0);
      s1=ap_xnor_u4(s1,y);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=6;
    for(int j=0;j<(ntrip < 60 ? ntrip : 60);j++){
      ap_word x=ap_ldpi_u16(A,&ixa,2); ap_word y=ap_ld_i8(B+((j*1)&63));
      s0=ap_add_i64(y,y);
      y=ap_or_i64(s0,y);
      s0=ap_shl_u64(s0,(y)&7);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
