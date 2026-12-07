#include <apara_c.h>
#define N 64
static const unsigned long long TI[16]={0x7d69e938c4f718fdULL,0x814e3e5dfbc1af89ULL,0xf8067ba44ac8ea44ULL,0xcfde65a9d316bd42ULL,0xca486abc2dfa36f4ULL,0xae1769902abf6c2aULL,0x281618a142b95460ULL,0xe9c28aa3c357882cULL,0x6ef8bf64088b0d61ULL,0x952f7d2778b84193ULL,0x1977388fd6e80614ULL,0x4ea2f48b32a1f88cULL,0xd77ebe9c8f758fa2ULL,0x1fd0829522935efbULL,0x15d7c1c77b545ceeULL,0x535d5752a0bc73feULL};
unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip=32;
int main(void){
  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=8;
    for(int j=0;j<20;j++){
      ap_word x=ap_ldpi_i16(A,&ixa,1); ap_word y=ap_ld_u64(B+((j*8)&63));
      s1=ap_dot_acc_vu4(s1,s1,s1);
      s0=ap_cmov_lt_i8(s0,x,s0);
      x=ap_shl_i4(y,(s0)&7);
      x=ap_vsub_vu32(x,s0);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[0]=s0; ACC[4]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 0, ixb = 0; ap_word s0=1,s1=7;
    for(int j=0;j<56;j++){
      ap_word x=ap_ldpi_i8(A,&ixa,2); ap_word y=ap_ld_u8(B+((j*1)&63));
      s0=ap_shr_i8(x,(s1)&7);
      s1=ap_addi_u8(x,-2);
      s0=ap_vadd_vu32(x,s1);
      s1=ap_dot_acc_vu8(s1,x,s1);
      y=ap_xor_i64(s1,s1);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[1]=s0; ACC[5]=ap_xor_i64(s1,ixa^ixb); }
  { long long ixa = 504, ixb = 24; ap_word s0=1,s1=2;
    for(int j=0;j<27;j++){
      ap_word x=ap_ldpi_i64(A,&ixa,-1); ap_word y=ap_ld_u8(B+((j*1)&63));
      s1=ap_or_i16(x,s0);
      s1=ap_dot_acc_vu16(s1,s0,y);
      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);
    }
    ACC[2]=s0; ACC[6]=ap_xor_i64(s1,ixa^ixb); }
  return 0; }
