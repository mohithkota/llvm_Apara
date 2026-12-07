#include <apara_c.h>
#define N 64
static const unsigned long long TI[16]={0xa95383221f70d5dcULL,0x55a5b46572e63ac7ULL,0x32ac2b623d4fa084ULL,0x7d50e092f3b08f69ULL,0x7e790e8ba0d0e9b4ULL,0x7ad25f922ed764b2ULL,0x755530004ba41700ULL,0x43b84218e3089c7aULL,0x40f919043234c93cULL,0xb11f0de6e6342c1cULL,0x530e60cb1e353f29ULL,0xacc10a6c85a8bb9bULL,0xc9843faac32f9525ULL,0xddae9b602ca106edULL,0xf1abd893f796ef6eULL,0x3c0bfc13cfa2f9f4ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=61;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 504, ixb = 24; ap_word s0=1,s1=3;
    for(int j=0;j<21;j++){
      ap_word x=ap_ldpi_i64(A,&ixa,-2); ap_word y=ap_ld_u16(B+((j*2)&63));
      y=ap_nor_u32(s0,s1);
      s0=ap_xnor_i8(s0,s0);
      y=ap_and_i32(y,s1);
      s1=ap_cmov_le_u16(s1,y,s1);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 504, ixb = 24; ap_word s0=1,s1=1;
    for(int j=0;j<15;j++){
      ap_word x=ap_ldpi_i64(A,&ixa,-2); ap_word y=ap_ld_u8(B+((j*1)&63));
      x=ap_and_i8(y,s1);
      x=ap_dot_acc_vi16(x,y,s1);
      s1=ap_vreduce_max_vi16(x);
      s1=ap_vmul_vu32(y,s0);
      s0=ap_vadd_vu8(s0,s0);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
