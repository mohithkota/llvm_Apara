#include <apara_c.h>
#define N 100
static const unsigned long long TI[16]={0x6fc64ccb95b5582aULL,0xaa88e0e7450bc56ULL,0xc4833858ba9289f3ULL,0xac6791fb839920acULL,0xabbd51c5da17b2dcULL,0x79009af2ed151405ULL,0xac381b26e8e4a976ULL,0xe1ea4a89ade87f30ULL,0xb12861f8d8d71ff8ULL,0x587c05bdd2530c75ULL,0xe5b6febb199c29f0ULL,0x51268b4db13a5860ULL,0x1572de77ed4a0224ULL,0x404d99dfc1e48db6ULL,0x7f1cee9a464ae110ULL,0xdc7daa03b85141e7ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=1;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 792, ixb = 24; ap_word s0=1,s1=3;
    for(int j=0;j<6;j++){
      ap_word x=ap_ldpi_u64(A,&ixa,-1); ap_word y=ap_ld_u8(B+((j*1)&63));
      s1=ap_mul_u16(y,s0);
      x=ap_or_u4(x,x);
      x=ap_or_u4(x,s1);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 24; ap_word s0=1,s1=0;
    for(int j=0;j<(ntrip < 99 ? ntrip : 99);j++){
      ap_word x=ap_ldpi_i16(A,&ixa,2); ap_word y=ap_ld_u64(B+((j*8)&63));
      s0=ap_shl_u32(s0,(s1)&7);
      s0=ap_xnor_u4(s1,x);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 799, ixb = 0; ap_word s0=1,s1=4;
    for(int j=0;j<95;j++){
      ap_word x=ap_ldpi_u8(A,&ixa,-1); ap_word y=ap_ld_u32(B+((j*4)&63));
      x=ap_shr_u8(s1,(s0)&7);
      s0=ap_vmul_vi32(x,s1);
      y=ap_vmul_vi8(x,s0);
      s0=ap_vsub_vi16(s0,y);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
