#include <apara_c.h>
#define N 100
static const unsigned long long TI[16]={0x3b106980550caef9ULL,0x2a8161e5fe1b1434ULL,0xe9f0fcf8e6e9d6a1ULL,0x93f3cfc762b8a158ULL,0xb0ac88b8e57b47b9ULL,0x8d954e504890afe0ULL,0x622ff19b46db7607ULL,0xbb4bb95cda1a4658ULL,0x9390c87cc36492adULL,0xc7fd59a002635545ULL,0xa95d5ec73fc31a98ULL,0xd6dc3c3bff72b36bULL,0x707c289904b184cfULL,0x27b1519df2e4d9afULL,0x265b9716fc96170aULL,0xb921a5c0fadf6031ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=50;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=3;
    for(int j=0;j<9;j++){
      ap_word x=ap_ldpi_u8(A,&ixa,1); ap_word y=ap_ld_i8(B+((j*1)&63));
      x=ap_vreduce_add_vi8(s1);
      s0=ap_shr_i32(y,(x)&7);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 24; ap_word s0=1,s1=0;
    for(int j=0;j<(ntrip < 99 ? ntrip : 99);j++){
      ap_word x=ap_ldpi_i32(A,&ixa,1); ap_word y=ap_ld_u32(B+((j*4)&63));
      if((y&1)==0) x=ap_add_i64(x,x); else x=ap_xor_i64(x,x);
      s1=ap_xnor_i64(s1,s1);
      s0=ap_dot_acc_vi16(s0,x,s1);
      x=ap_mul_u8(x,x);
      x=ap_cmov_gt_i32(x,s1,x);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
