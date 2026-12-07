#include <apara_c.h>
#define N 48
static const unsigned long long TI[16]={0xa3aee4966660879ULL,0x963f389496afcff5ULL,0xe338e970dc1afab8ULL,0xa27056f73a818b9fULL,0x26e7581a84060c46ULL,0x89bc15a5956f5c71ULL,0xcd6a4292f27baaf9ULL,0x7c7ac10083d0a2fULL,0xc87ced6d11a64ad2ULL,0xa1d551dc51f10900ULL,0xdf0fadcd3393b0fULL,0x7e70715d7d8a6c3ULL,0x8c75603722a8ff1cULL,0x4b9a3682eb66f988ULL,0x54644417871be443ULL,0xb6989668f7c8122aULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=48;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=8;
    for(int j=0;j<(ntrip < 47 ? ntrip : 47);j++){
      ap_word x=ap_ldpi_u64(A,&ixa,1); ap_word y=ap_ld_u16(B+((j*2)&63));
      s0=ap_vadd_vi8(s0,s1);
      s1=ap_dot_acc_vu16(s1,x,s0);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 16; ap_word s0=1,s1=1;
    for(int j=0;j<42;j++){
      ap_word x=ap_ldpi_u8(A,&ixa,1); ap_word y=ap_ld_u16(B+((j*2)&63));
      s0=ap_addi_u32(s0,46);
      x=ap_cmov_ge_i8(y,y,x);
      x=ap_vreduce_min_vi16(s0);
      if((s1&1)==0) x=ap_add_i64(x,x); else x=ap_xor_i64(x,x);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=6;
    for(int j=0;j<(ntrip < 47 ? ntrip : 47);j++){
      ap_word x=ap_ldpi_i64(A,&ixa,1); ap_word y=ap_ld_u16(B+((j*2)&63));
      y=ap_vreduce_max_vu4(s1);
      x=ap_vadd_vi16(s1,x);
      s0=ap_shr_i4(s1,(s0)&7);
      s1=ap_vsub_vi32(s0,s1);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
