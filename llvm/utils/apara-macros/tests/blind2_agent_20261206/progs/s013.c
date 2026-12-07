#include <apara_c.h>
#define N 96
static const unsigned long long TI[16]={0xaf6d114c4a6f188aULL,0xaf1ffe0de8d79f49ULL,0xd96e182dcd502d42ULL,0x2f8b9e9de3d6e4b9ULL,0x3b05e392a6ea1c0dULL,0x25ac45a0aa8b230fULL,0x39a44721de85eb90ULL,0xbbe8f88da415c4c8ULL,0x2155a41c2ff7c0fcULL,0x88043e5f1221b5a2ULL,0x36c2a4c7d885bbacULL,0x4b6ea010bea4256eULL,0x6e7c0c6a07ac5fedULL,0xd670a8382054fa81ULL,0x9bc03e20af2529caULL,0x3b1d74bff7d5ec0ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=48;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 766, ixb = 0; ap_word s0=1,s1=4;
    for(int j=0;j<52;j++){
      ap_word x=ap_ldpi_i16(A,&ixa,-1); ap_word y=ap_ld_u8(B+((j*1)&63));
      s0=ap_addi_u8(s1,31);
      s0=ap_nand_u32(x,s0);
      s1=ap_cmov_le_i16(y,s1,s1);
      s0=ap_xor_u16(y,s0);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=3;
    for(int j=0;j<40;j++){
      ap_word x=ap_ldpi_u8(A,&ixa,1); ap_word y=ap_ld_u32(B+((j*4)&63));
      s1=ap_add_u8(s1,s1);
      y=ap_shr_u16(x,(y)&7);
      s0=ap_cmov_lt_i32(y,s1,s0);
      y=ap_vreduce_min_vu32(s0);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
