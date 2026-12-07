#include <apara_c.h>
#define N 96
static const unsigned long long TI[16]={0xc6601970e9fff41dULL,0x7d37e306098e7486ULL,0x858e74df011fcd94ULL,0xa9513dbafe52bf9fULL,0xd546c5d9518a6b5cULL,0x75d70c1a3256822aULL,0xdaa9826c7fac6686ULL,0xc11910f68d2b6954ULL,0x5de42b93bd412cd6ULL,0x2678ab389bcd5e01ULL,0xf26e553e8b7eb6c7ULL,0xb79fe01dc18fc53eULL,0x868f59e042e630a2ULL,0x660ac3b077a62af1ULL,0xe5266648e418ab4bULL,0x5487fe3eb9c270b5ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=0;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=4;
    for(int j=0;j<10;j++){
      ap_word x=ap_ldpi_i32(A,&ixa,1); ap_word y=ap_ld_u64(B+((j*8)&63));
      y=ap_or_i8(y,s1);
      s1=ap_xnor_i4(x,x);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 760, ixb = 8; ap_word s0=1,s1=2;
    for(int j=0;j<45;j++){
      ap_word x=ap_ldpi_u64(A,&ixa,-2); ap_word y=ap_ld_i8(B+((j*1)&63));
      y=ap_nand_u8(s0,s0);
      x=ap_nand_i32(x,x);
      s1=ap_dot_acc_vu16(s1,x,y);
      s0=ap_vsub_vi8(s0,s0);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
