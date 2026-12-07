#include <apara_c.h>
#define N 64
static const unsigned long long TI[16]={0x7e75117bf26c4573ULL,0x23b64d9b07580005ULL,0x34b17bace504e21ULL,0x15b6022399e41110ULL,0x46d1e59da17dc948ULL,0x319cfa5eceab7b26ULL,0x91691c6e0b7a69ffULL,0x8777978ab8dd4786ULL,0x31dd942b9bcf5f5cULL,0xa60bf02fa1112882ULL,0x5c29375b1bffbf07ULL,0xbe5ff56147c5d2adULL,0x6313f5a1cbb1129aULL,0x276c722b5fbc81f5ULL,0x2f4291bd2dc7bd2bULL,0xf4739a31644080d6ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=32;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 508, ixb = 0; ap_word s0=1,s1=1;
    for(int j=0;j<21;j++){
      ap_word x=ap_ldpi_i32(A,&ixa,-2); ap_word y=ap_ld_u32(B+((j*4)&63));
      if((s1&1)==0) x=ap_add_i64(x,s0); else x=ap_xor_i64(x,s0);
      s0=ap_and_u8(s0,s0);
      y=ap_cmov_eq_i4(s1,x,y);
      y=ap_xnor_u16(y,s1);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 508, ixb = 24; ap_word s0=1,s1=7;
    for(int j=0;j<14;j++){
      ap_word x=ap_ldpi_i32(A,&ixa,-1); ap_word y=ap_ld_u32(B+((j*4)&63));
      y=ap_dot_acc_vu4(y,s0,s1);
      y=ap_sub_i4(x,y);
      s0=ap_or_i16(s1,x);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 8; ap_word s0=1,s1=0;
    for(int j=0;j<43;j++){
      ap_word x=ap_ldpi_u32(A,&ixa,1); ap_word y=ap_ld_i64(B+((j*8)&63));
      x=ap_vmul_vu8(s1,s1);
      s0=ap_vreduce_add_vu4(s1);
      y=ap_xor_i8(y,s1);
      y=ap_sub_i4(y,s0);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=8;
    for(int j=0;j<25;j++){
      ap_word x=ap_ldpi_u32(A,&ixa,1); ap_word y=ap_ld_u64(B+((j*8)&63));
      y=ap_sub_u32(s0,s1);
      s1=ap_shr_u32(x,(x)&7);
      s0=ap_vmul_vu16(s0,s0);
      x=ap_sub_u16(s0,s1);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[3]=s0; ACC[7]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
