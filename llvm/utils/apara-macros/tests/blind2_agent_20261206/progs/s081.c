#include <apara_c.h>
#define N 100
static const unsigned long long TI[16]={0x8ed72d0d568cec2bULL,0x625c4cbc88126eb0ULL,0xd5a32d777a9abd2aULL,0x28cf032c047128afULL,0x7349547b261b0d40ULL,0xc34f77a7ac3f03deULL,0x9b28f0f8d7b56f8bULL,0xe7e74676005de8cdULL,0x49e6d34c5130c499ULL,0x5b9eafa0b8758ca7ULL,0x4e03769e38ba4b39ULL,0x21da5c3eaebb7fcdULL,0x134929269a6fbb39ULL,0x8390d8c836328e64ULL,0x4c43b249c016bda5ULL,0x9471dbafe00e8221ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=0;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 798, ixb = 0; ap_word s0=1,s1=7;
    for(int j=0;j<34;j++){
      ap_word x=ap_ldpi_u16(A,&ixa,-1); ap_word y=ap_ld_i32(B+((j*4)&63));
      s0=ap_dot_acc_vu8(s0,s1,s0);
      x=ap_vreduce_add_vi4(s0);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=1;
    for(int j=0;j<33;j++){
      ap_word x=ap_ldpi_u8(A,&ixa,1); ap_word y=ap_ld_u8(B+((j*1)&63));
      x=ap_cmov_eq_u8(s0,s1,x);
      s1=ap_dot_acc_vu16(s1,y,x);
      y=ap_xor_u16(s0,x);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
