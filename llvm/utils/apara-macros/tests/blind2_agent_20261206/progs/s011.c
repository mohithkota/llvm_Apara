#include <apara_c.h>
#define N 100
static const unsigned long long TI[16]={0x8f4d3e27dda1494cULL,0xec99108ddb5b5fabULL,0x7734d7c1c7fde805ULL,0x8201e2bd73ab4876ULL,0x965eda32dae44550ULL,0x2f45e678309d6b79ULL,0x830c71c2cdcc6929ULL,0xa13ffe7979cb9e86ULL,0xcb0088539d2c67edULL,0x181879932fa91425ULL,0x4dabb4817253edc6ULL,0x17362f25244caf9cULL,0xcf44dd3f89e7d15fULL,0xb1852f27e3eff9c0ULL,0xab8ab67a26b7f62ULL,0xfb710734986e86cbULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=37;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 796, ixb = 0; ap_word s0=1,s1=3;
    for(int j=0;j<9;j++){
      ap_word x=ap_ldpi_i32(A,&ixa,-2); ap_word y=ap_ld_i8(B+((j*1)&63));
      y=ap_vreduce_min_vi32(s0);
      x=ap_cmov_ge_i64(s1,x,x);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=1;
    for(int j=0;j<37;j++){
      ap_word x=ap_ldpi_i16(A,&ixa,2); ap_word y=ap_ld_u8(B+((j*1)&63));
      x=ap_add_i4(s0,s1);
      s1=ap_nor_u8(x,s1);
      s0=ap_sub_i64(y,s0);
      y=ap_and_i8(s1,x);
      y=ap_xnor_i32(s1,s1);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 792, ixb = 0; ap_word s0=1,s1=3;
    for(int j=0;j<46;j++){
      ap_word x=ap_ldpi_i64(A,&ixa,-1); ap_word y=ap_ld_i32(B+((j*4)&63));
      y=ap_mul_u8(s0,x);
      y=ap_shl_u16(x,(x)&7);
      O[j]=s0; P[j]=ap_add_i64(s1,x);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
