#include <apara_c.h>
#define N 48
static const unsigned long long TI[16]={0xb23bc1d8493cd016ULL,0x24d8cea5c33f4584ULL,0x76688387f59ba799ULL,0xabf10ac25eb04521ULL,0xcafedacfb2ccdfa7ULL,0x7404359018a61865ULL,0x7f8ec4c2994b7a56ULL,0x4e77af59be6a8eaULL,0x6eb108e2839aa6b0ULL,0x5f53f26c939d61dcULL,0xda2f966e9fdfe168ULL,0x8c072307f275418cULL,0xc15c71bfe2f23430ULL,0x6f1f16f1f362b708ULL,0x2d1aa9ea64d8f363ULL,0xd9d2f5ed0ec69d37ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=48;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=6;
    for(int j=0;j<(ntrip < 47 ? ntrip : 47);j++){
      ap_word x=ap_ldpi_u32(A,&ixa,1); ap_word y=ap_ld_i32(B+((j*4)&63));
      x=ap_dot_acc_vi4(x,s1,x);
      s0=ap_or_i8(x,y);
      x=ap_dot_acc_vu32(x,x,x);
      s1=ap_addi_i16(s0,-34);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 382, ixb = 0; ap_word s0=1,s1=9;
    for(int j=0;j<22;j++){
      ap_word x=ap_ldpi_u16(A,&ixa,-2); ap_word y=ap_ld_i8(B+((j*1)&63));
      s1=ap_shr_u8(x,(s0)&7);
      s0=ap_mul_i8(s1,x);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
