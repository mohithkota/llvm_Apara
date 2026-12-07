#include <apara_c.h>
#define N 64
static const unsigned long long TI[16]={0x9d741646b388d258ULL,0x1b6b9500d1f36a09ULL,0xe7b9bcee5224ba81ULL,0x312bf0ccf20e59d3ULL,0x761296a738f727a6ULL,0xc56fc969c700e7a1ULL,0xe86c269ed8bf5b4dULL,0x950c4193589dff82ULL,0xae6491e038f4ddd2ULL,0x895044416066229dULL,0xd8a6a4ddd9728117ULL,0x397e46528980a92bULL,0xaf1f0f3bc6eb436dULL,0x99ee7e6a9604cdf9ULL,0x7747af49924170e3ULL,0x6e42250b9ba37098ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=64;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 510, ixb = 24; ap_word s0=1,s1=3;
    for(int j=0;j<44;j++){
      ap_word x=ap_ldpi_i16(A,&ixa,-1); ap_word y=ap_ld_u32(B+((j*4)&63));
      y=ap_add_u8(x,s0);
      s1=ap_dot_acc_vu8(s1,y,x);
      s0=ap_shl_u8(y,(x)&7);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 508, ixb = 8; ap_word s0=1,s1=5;
    for(int j=0;j<40;j++){
      ap_word x=ap_ldpi_i32(A,&ixa,-1); ap_word y=ap_ld_u16(B+((j*2)&63));
      s1=ap_vreduce_add_vi16(y);
      y=ap_mul_i4(s0,s0);
      y=ap_mul_u64(y,y);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
