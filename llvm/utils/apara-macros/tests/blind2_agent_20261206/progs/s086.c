#include <apara_c.h>
#define N 48
static const unsigned long long TI[16]={0xd67641ff8e63257fULL,0x51465aaffdde2a2bULL,0x3139f0bbe3f744fULL,0x11d68d6ac4c6f4b4ULL,0x80925cb7b52c46b1ULL,0xa1affcdfbd8c88f7ULL,0xd245d38d4dbf1a1eULL,0xd12d9b1fb8b69d36ULL,0x1a45679e60e0025dULL,0xdd20b269e21a194aULL,0x1886531e81664974ULL,0xd1d43a88fcdfff20ULL,0x75df291e68b6045aULL,0x94b4a463001486fcULL,0xc26dcc58c47db247ULL,0x355d2e8e366a06d1ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=24;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=7;
    for(int j=0;j<35;j++){
      ap_word x=ap_ldpi_i32(A,&ixa,2); ap_word y=ap_ld_u32(B+((j*4)&63));
      s1=ap_shr_u8(s1,(s0)&7);
      s1=ap_cmov_lt_u4(y,x,s1);
      s1=ap_dot_acc_vu16(s1,s0,s0);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 383, ixb = 24; ap_word s0=1,s1=6;
    for(int j=0;j<36;j++){
      ap_word x=ap_ldpi_u8(A,&ixa,-2); ap_word y=ap_ld_i32(B+((j*4)&63));
      x=ap_shr_u16(x,(y)&7);
      x=ap_addi_i4(y,-8);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
