#include <apara_c.h>
#define N 96
static const unsigned long long TI[16]={0x5bc8fbbcbde5c099ULL,0xb0c11fdecb91ce37ULL,0xd76d4330f1446beaULL,0xa6eb8c9ebd69fe29ULL,0x87b0b125ec1d7da0ULL,0xd7210dff076ce2efULL,0xc6a5387777330bdbULL,0x3fc1ea36f17fd374ULL,0xd464138a6233255ULL,0x2827688de6a16a3bULL,0x5f2dd97f1cfb10f6ULL,0xde5271007814e8a2ULL,0x617959ce3f1f65a8ULL,0x1a1afe878b33e968ULL,0x3fd4235992edcf45ULL,0xbb2edb20035b7399ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=93;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 767, ixb = 0; ap_word s0=1,s1=9;
    for(int j=0;j<15;j++){
      ap_word x=ap_ldpi_u8(A,&ixa,-1); ap_word y=ap_ld_i32(B+((j*4)&63));
      y=ap_and_i16(x,x);
      if((s0&1)==0) y=ap_add_i64(y,s0); else y=ap_xor_i64(y,s0);
      y=ap_dot_acc_vu16(y,y,y);
      y=ap_mul_i64(s0,s1);
      s0=ap_sub_i64(s0,x);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=4;
    for(int j=0;j<(ntrip < 60 ? ntrip : 60);j++){
      ap_word x=ap_ldpi_u8(A,&ixa,2); ap_word y=ap_ld_u64(B+((j*8)&63));
      x=ap_shr_u4(s0,(s1)&7);
      x=ap_vmul_vi16(x,s1);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=8;
    for(int j=0;j<34;j++){
      ap_word x=ap_ldpi_i64(A,&ixa,1); ap_word y=ap_ld_i16(B+((j*2)&63));
      s0=ap_vreduce_add_vu16(x);
      s0=ap_shr_i16(x,(y)&7);
      s0=ap_or_i16(x,s0);
      s1=ap_addi_i16(y,42);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
