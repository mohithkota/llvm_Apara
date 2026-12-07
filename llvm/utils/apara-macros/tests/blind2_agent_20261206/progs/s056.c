#include <apara_c.h>
#define N 48
static const unsigned long long TI[16]={0xa731bb3679428f98ULL,0x4d17951e85f5a4d1ULL,0x8af01f82c4855eb5ULL,0xee53ebb7fd1548d3ULL,0xb513f6156baa2f31ULL,0x1831b3953b1ea24dULL,0x9e4369dd5feb85b8ULL,0x565d0d6b11549f10ULL,0x41648338a4aa0f71ULL,0x92e46caafe1ad57bULL,0x5bbc887350c2974ULL,0x929e2e50c250dfaaULL,0xdef197b35fe3633ULL,0x94fe0638edfe1b1cULL,0x2306d0648e9699bfULL,0xae0e7f8c62788495ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=48;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=2;
    for(int j=0;j<(ntrip < 47 ? ntrip : 47);j++){
      ap_word x=ap_ldpi_u32(A,&ixa,1); ap_word y=ap_ld_i64(B+((j*8)&63));
      y=ap_and_i16(x,y);
      x=ap_add_u64(s1,s0);
      s1=ap_vsub_vu32(x,x);
      s1=ap_vmul_vu8(s0,y);
      s0=ap_cmov_ne_u16(y,y,s0);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=9;
    for(int j=0;j<34;j++){
      ap_word x=ap_ldpi_i64(A,&ixa,1); ap_word y=ap_ld_u8(B+((j*1)&63));
      if((y&1)==0) x=ap_add_i64(x,x); else x=ap_xor_i64(x,x);
      y=ap_shl_u32(s0,(s1)&7);
      x=ap_vmul_vu32(s0,y);
      y=ap_cmov_le_i4(y,y,y);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
