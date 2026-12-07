#include <apara_c.h>
#define N 64
static const unsigned long long TI[16]={0xf87b231710adf348ULL,0x3cf4b25ed0954701ULL,0x76f9fdbbe477caecULL,0xe5d3b4324f541e8bULL,0x5b13fc63abbc0048ULL,0x820fa5f22bcca04dULL,0x2959c1042fe442e9ULL,0xf60e1e2501fd672bULL,0xfc3b7c1642b7dac0ULL,0x2bf3f8eaa314bc0fULL,0x1f6d0bebdd6e5825ULL,0x78f92a4a07be30daULL,0x84cb47e0789947beULL,0xc679f8a604d78025ULL,0x57be3fd7de557f4eULL,0x9710f68af3a05431ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=1;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=4;
    for(int j=0;j<23;j++){
      ap_word x=ap_ldpi_i64(A,&ixa,2); ap_word y=ap_ld_i16(B+((j*2)&63));
      s0=ap_vmul_vu8(x,s0);
      y=ap_add_u64(s0,y);
      y=ap_dot_acc_vi32(y,y,x);
      s1=ap_or_i32(s0,s1);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=7;
    for(int j=0;j<(ntrip < 63 ? ntrip : 63);j++){
      ap_word x=ap_ldpi_i32(A,&ixa,1); ap_word y=ap_ld_u16(B+((j*2)&63));
      x=ap_vmul_vu32(x,x);
      s0=ap_vmul_vu32(y,s0);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
