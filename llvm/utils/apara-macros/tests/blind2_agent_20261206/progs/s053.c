#include <apara_c.h>
#define N 64
static const unsigned long long TI[16]={0x80873fe674dc58b0ULL,0x7b91f419b61e9f56ULL,0xb7c8a1baefde01b6ULL,0x5c5735ea854368b8ULL,0x74636c4fbbdcf311ULL,0x7fdc0beba605569ULL,0xedd888c9dbb21e39ULL,0xe94c2590096b3a8eULL,0xfa4066b02b56bb8bULL,0x5800ca8fff39cf90ULL,0x21e2abbebf2e6b3fULL,0xe181038b42d0c445ULL,0xe5b1f5ebe10bc56ULL,0xc0066482b531ee0ULL,0x3aa6f6865c388004ULL,0x32bda1e570dfe477ULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=61;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 508, ixb = 0; ap_word s0=1,s1=6;
    for(int j=0;j<53;j++){
      ap_word x=ap_ldpi_i32(A,&ixa,-2); ap_word y=ap_ld_u16(B+((j*2)&63));
      s1=ap_nor_u16(y,x);
      s1=ap_shr_i32(y,(x)&7);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=7;
    for(int j=0;j<(ntrip < 63 ? ntrip : 63);j++){
      ap_word x=ap_ldpi_i64(A,&ixa,1); ap_word y=ap_ld_i32(B+((j*4)&63));
      x=ap_dot_acc_vu16(x,s0,y);
      s0=ap_vmul_vi32(y,y);
      s1=ap_cmov_lt_i16(s1,y,s1);
      s1=ap_vadd_vu8(s0,x);
      s1=ap_vadd_vu8(s0,y);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
